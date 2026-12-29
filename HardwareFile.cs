using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;
using System.Xml;

namespace OpenKNXproducer
{
    /// <summary>One entry of <OAM>.build.json, this is one firmware for one device</summary>
    class HardwareEntry
    {
        public JsonObject Json;               // unchanged original, the proposal is based on it
        public string Id = "", Name = "", Info = "", Image = "", Text = "", Url = "", PioEnv = "";
        public int Number;                    // DEVICE_NO
        public string[] OnlyFor = [];         // empty: all build kinds
        public JsonObject HwConfig = new();
        public string DeviceName = "";        // how the JSON names the device: id, else no
        public readonly List<(uint Id, Regex Regex)> NoWarn = [];

        /// <summary>Name of the entry in messages, unique for each firmware</summary>
        public string Label => Info == "" ? DeviceName : $"{DeviceName} ({Info})";

        public string Title => Info == "" ? Name : $"{Name} ({Info})";

        public int Key => Number | InfoCheck << 16;

        private int InfoCheck
        {
            get
            {
                if (Info == "") return 0;
                int lCheck = (int)(HardwareFile.Fnv1a(Info) & 0x7FFF);
                return lCheck == 0 ? 1 : lCheck;
            }
        }

        public bool IsSuppressed(uint iWarnId, string iMessage)
        {
            return NoWarn.Any(lNoWarn => lNoWarn.Id == iWarnId && (lNoWarn.Regex == null || lNoWarn.Regex.IsMatch(iMessage)));
        }
    }

    /// <summary>A device of the device registry OGM-HardwareConfig</summary>
    record HardwareDevice(string Id, string Name, int Number);

    /// <summary>
    /// Reads <OAM>.build.json and the device registry. Errors of the structure are reported with
    /// HardwareConfig.Fail, just a file which is not valid JSON stops processing.
    /// </summary>
    static class HardwareFile
    {
        private const string cContentType = "OpenKNX/ApplicationBuild";
        /// <summary>Folder of the device registry, it is searched in all directories from the main XML upwards</summary>
        public const string cRegistryDir = "lib/OGM-HardwareConfig/devices";
        // Fields, patterns, lengths and feature sets are the same as in OGM-Common/scripts/setup/build.schema.json, always change both files
        private const string cNamePattern = @"^[A-Za-z0-9-]+\z";
        private const string cVersionPattern = @"^v[1-9][0-9]*\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\z";
        private const string cUrlPattern = @"^https?://\S+\z";
        private const int cMaxUrlLength = 255;
        private const int cMaxNameLength = 100;
        private static readonly string[] sFileFields = ["$schema", "OpenKnxContentType", "OpenKnxFormatVersion", "devices"];
        private static readonly string[] sDeviceFields = ["id", "no", "name", "info", "image", "text", "url", "build", "hwConfig", "removed", "nowarn"];
        private static readonly string[] sBuildFields = ["pioEnv", "featureSet", "firmwareName", "productName", "fixedName", "onlyFor", "debugFor"];
        private static readonly string[] sNoWarnFields = ["id", "regex"];
        private static readonly string[] sFeatureSets =
        [
            "esp32-ip", "esp32-tp", "esp32-tpip", "esp32-iptp",
            "rp2040-ip", "rp2040-tp", "rp2040-tpip", "rp2040-iptp",
            "rp2350-ip", "rp2350-tp", "rp2350-tpip", "rp2350-iptp",
            "esp8266-ip",
            "bin", "uf2", "esp32"
        ];

        /// <summary>
        /// Name of the OAM and build kind, both are part of the name of the main XML, like Shelly-Release
        /// </summary>
        public static string FindOamName(string iXmlFileName, out string oBuildKind)
        {
            string lDir = Path.GetDirectoryName(Path.GetFullPath(iXmlFileName));
            string[] lParts = Path.GetFileNameWithoutExtension(iXmlFileName).Split('-');
            string Prefix(int iLength) => string.Join('-', lParts.Take(iLength));
            bool Exists(int iLength, string iExtension) => File.Exists(Path.Combine(lDir, Prefix(iLength) + iExtension));

            // the longest name with a build JSON
            int lLength = lParts.Length;
            while (lLength > 0 && !Exists(lLength, ".build.json")) lLength--;
            if (lLength == 0)
            {
                // without build JSON the shortest name with an XML, the XML itself does not count
                lLength = 1;
                while (lLength < lParts.Length && !Exists(lLength, ".xml")) lLength++;
                if (lLength == lParts.Length && lLength > 1 && lParts[^1] is "Dev" or "Release" or "Beta") lLength--;
            }
            oBuildKind = lLength < lParts.Length ? string.Join('-', lParts.Skip(lLength)) : "Beta";
            return Prefix(lLength);
        }

        /// <summary>FNV-1a with 32 bit over UTF-8</summary>
        public static uint Fnv1a(string iText) => Fnv1a(Encoding.UTF8.GetBytes(iText));

        /// <summary>FNV-1a with 32 bit</summary>
        public static uint Fnv1a(byte[] iData)
        {
            uint lHash = 2166136261;
            foreach (byte lByte in iData)
                lHash = unchecked((lHash ^ lByte) * 16777619);
            return lHash;
        }

        /// <returns>first character which cannot be part of an XML document like U+0001, null if there is none</returns>
        public static string FindInvalidCharacter(string iText)
        {
            // an incomplete surrogate pair is not valid JSON, so it cannot appear here
            foreach (char lChar in iText)
                if (!XmlConvert.IsXmlChar(lChar) && !char.IsSurrogate(lChar)) return $"U+{(int)lChar:X4}";
            return null;
        }

        private static JsonNode Parse(string iFileName)
        {
            try
            {
                // ReadAllText removes a BOM
                JsonNode lResult = JsonNode.Parse(File.ReadAllText(iFileName), documentOptions: new JsonDocumentOptions { AllowDuplicateProperties = false });
                // texts are decoded when they are read, so an incomplete character like \ud800 is found now and not anywhere later on
                lResult?.ToJsonString();
                return lResult;
            }
            catch (InvalidOperationException e)
            {
                throw new DocumentException($"File {iFileName} is not valid JSON: {e.Message}", e);
            }
            catch (JsonException e)
            {
                // the line number of the exception starts with 0, so we replace its position information
                string lMessage = e.Message.Split(" LineNumber:")[0];
                string lLine = e.LineNumber.HasValue ? $", line {e.LineNumber + 1}" : "";
                throw new DocumentException($"File {iFileName} is not valid JSON{lLine}: {lMessage}", e);
            }
            catch (Exception e) when (e is IOException or UnauthorizedAccessException)
            {
                throw new DocumentException(e.Message, e);
            }
        }

        /// <summary>
        /// Devices of the first device registry from iDir upwards, null if there is none
        /// </summary>
        public static List<HardwareDevice> ReadRegistry(string iDir)
        {
            for (DirectoryInfo lDir = new(iDir); lDir != null; lDir = lDir.Parent)
            {
                string lDevices = Path.Combine(lDir.FullName, cRegistryDir);
                if (!Directory.Exists(lDevices)) continue;
                List<HardwareDevice> lResult = [];
                foreach (string lFileName in Directory.GetFiles(lDevices, "*.json").Order(StringComparer.Ordinal))
                {
                    if (Path.GetFileName(lFileName) == "schema.json") continue;
                    if (Parse(lFileName) is not JsonObject lDevice) continue;
                    string lId = GetString(lDevice["id"]);
                    int lNumber = ParseNumber(GetString(lDevice["no"]));
                    if (lId != null && lNumber > 0)
                        lResult.Add(new HardwareDevice(lId, GetString(lDevice["name"]) ?? "", lNumber));
                }
                return lResult;
            }
            return null;
        }

        /// <summary>
        /// Entries of the build JSON as they are written there, without any information of the registry
        /// </summary>
        public static List<HardwareEntry> ReadEntries(string iFileName, out JsonNode oDocument)
        {
            List<HardwareEntry> lResult = [];
            string lFile = Path.GetFileName(iFileName);
            oDocument = Parse(iFileName);
            if (oDocument is not JsonObject lRoot)
            {
                HardwareConfig.Fail($"{lFile}: the content has to be an object");
                return lResult;
            }
            CheckFields(lRoot, sFileFields, lFile, "");
            ReadString(lRoot, "$schema", lFile);
            if (ReadString(lRoot, "OpenKnxContentType", lFile, iRequired: true) is string lType && lType != cContentType)
                HardwareConfig.Fail($"{lFile}: OpenKnxContentType has to be '{cContentType}', but is '{lType}'");
            if (ReadString(lRoot, "OpenKnxFormatVersion", lFile, iRequired: true) is string lVersion)
            {
                if (!Regex.IsMatch(lVersion, cVersionPattern))
                    HardwareConfig.Fail($"{lFile}: OpenKnxFormatVersion has to be like v1.0.0, but is '{lVersion}'");
                else if (!lVersion.StartsWith("v1."))
                    HardwareConfig.Fail($"{lFile}: OpenKnxFormatVersion '{lVersion}' is not supported, this producer supports just v1");
            }
            if (lRoot["devices"] is not JsonArray lDevices || lDevices.Count == 0)
            {
                HardwareConfig.Fail($"{lFile}: devices has to be an array with at least one device");
                return lResult;
            }
            for (int lIndex = 0; lIndex < lDevices.Count; lIndex++)
            {
                if (lDevices[lIndex] is not JsonObject lDevice)
                {
                    HardwareConfig.Fail($"{lFile}: devices[{lIndex}] has to be an object");
                    continue;
                }
                lResult.Add(ReadEntry(lDevice, lIndex));
            }
            return lResult;
        }

        private static HardwareEntry ReadEntry(JsonObject iDevice, int iIndex)
        {
            HardwareEntry lEntry = new() { Json = iDevice };
            // all messages use the label, so we need its parts first
            string lId = GetString(iDevice["id"]);
            lEntry.DeviceName = !string.IsNullOrEmpty(lId) ? lId : GetString(iDevice["no"]) ?? $"devices[{iIndex}]";
            if (GetString(iDevice["info"]) is string lValidInfo && Regex.IsMatch(lValidInfo, cNamePattern))
                lEntry.Info = lValidInfo;
            string lContext = $"Device '{lEntry.Label}'";
            CheckFields(iDevice, sDeviceFields, lContext, "");
            // an invalid id is kept, otherwise there would be misleading messages about a missing one
            lEntry.Id = ReadString(iDevice, "id", lContext) ?? "";
            if (lId != null && !Regex.IsMatch(lId, cNamePattern))
                HardwareConfig.Fail($"{lContext}: id may just contain A-Z, a-z, 0-9 and -, but is '{lId}'");
            lEntry.Name = ReadString(iDevice, "name", lContext) ?? "";
            CheckNotEmpty(iDevice, "name", lContext);
            if (lEntry.Name.Length > cMaxNameLength)
                HardwareConfig.Fail($"{lContext}: name may have at most {cMaxNameLength} characters, but it has {lEntry.Name.Length}");
            lEntry.Image = ReadString(iDevice, "image", lContext) ?? "";
            lEntry.Text = ReadString(iDevice, "text", lContext) ?? "";
            lEntry.Url = ReadString(iDevice, "url", lContext) ?? "";
            CheckCharacters("name", lEntry.Name, lContext);
            CheckCharacters("text", lEntry.Text, lContext);
            CheckCharacters("url", lEntry.Url, lContext);
            CheckNotEmpty(iDevice, "image", lContext);
            CheckNotEmpty(iDevice, "text", lContext);
            if (GetString(iDevice["url"]) is string lUrl && (lUrl.Length > cMaxUrlLength || !Regex.IsMatch(lUrl, cUrlPattern)))
                HardwareConfig.Fail($"{lContext}: url has to start with http:// or https://, without blanks and with at most {cMaxUrlLength} characters, but is '{lUrl}'");
            if (!iDevice.ContainsKey("id") && !iDevice.ContainsKey("no"))
                HardwareConfig.Fail($"{lContext}: id or no is required");
            if (ReadString(iDevice, "no", lContext) is string lNumber)
            {
                lEntry.Number = ParseNumber(lNumber);
                if (lEntry.Number == 0)
                    HardwareConfig.Fail($"{lContext}: no has to be like 0x0400 (4 hex digits with capital letters, not 0x0000 or 0xFFFF), but is '{lNumber}'");
            }
            if (ReadString(iDevice, "info", lContext) is string lInfo && !Regex.IsMatch(lInfo, cNamePattern))
                HardwareConfig.Fail($"{lContext}: info may just contain A-Z, a-z, 0-9 and -, but is '{lInfo}'");
            if (ReadObject(iDevice, "build", lContext, iRequired: true) is JsonObject lBuild)
                ReadBuild(lEntry, lBuild, lContext);
            lEntry.HwConfig = ReadObject(iDevice, "hwConfig", lContext) ?? new JsonObject();
            ReadObject(iDevice, "removed", lContext);
            ReadNoWarn(lEntry, iDevice, lContext);
            return lEntry;
        }

        private static void ReadBuild(HardwareEntry iEntry, JsonObject iBuild, string iContext)
        {
            const string cPath = "build.";
            CheckFields(iBuild, sBuildFields, iContext, cPath);
            iEntry.PioEnv = ReadString(iBuild, "pioEnv", iContext, cPath, true) ?? "";
            CheckNotEmpty(iBuild, "pioEnv", iContext, cPath);
            if (ReadString(iBuild, "featureSet", iContext, cPath, true) is string lFeatureSet && !sFeatureSets.Contains(lFeatureSet))
                HardwareConfig.Fail($"{iContext}: {cPath}featureSet '{lFeatureSet}' is unknown, use one of {string.Join(", ", sFeatureSets)}");
            ReadString(iBuild, "firmwareName", iContext, cPath);
            ReadString(iBuild, "productName", iContext, cPath);
            if (iBuild.TryGetPropertyValue("fixedName", out JsonNode lFixedName) && lFixedName?.GetValueKind() is not (JsonValueKind.True or JsonValueKind.False))
                HardwareConfig.Fail($"{iContext}: {cPath}fixedName has to be true or false");
            iEntry.OnlyFor = ReadBuildKinds(iBuild, "onlyFor", iContext);
            ReadBuildKinds(iBuild, "debugFor", iContext);
        }

        // one build kind or an array of build kinds
        private static string[] ReadBuildKinds(JsonObject iBuild, string iName, string iContext)
        {
            if (!iBuild.TryGetPropertyValue(iName, out JsonNode lNode)) return [];
            string[] lResult = lNode is JsonArray lArray ? lArray.Select(GetString).ToArray() : [GetString(lNode)];
            if (lResult.Length == 0)
                HardwareConfig.Fail($"{iContext}: build.{iName} must not be empty");
            if (lResult.Contains(null))
            {
                HardwareConfig.Fail($"{iContext}: build.{iName} has to be a string or an array of strings");
                return [];
            }
            foreach (string lKind in lResult.Where(lKind => !Regex.IsMatch(lKind, cNamePattern)))
                HardwareConfig.Fail($"{iContext}: build.{iName} may just contain A-Z, a-z, 0-9 and -, but is '{lKind}'");
            return lResult;
        }

        private static void ReadNoWarn(HardwareEntry iEntry, JsonObject iDevice, string iContext)
        {
            if (!iDevice.TryGetPropertyValue("nowarn", out JsonNode lNode)) return;
            if (lNode is not JsonArray lArray)
            {
                HardwareConfig.Fail($"{iContext}: nowarn has to be an array");
                return;
            }
            foreach (JsonNode lItem in lArray)
            {
                if (lItem is not JsonObject lNoWarn)
                {
                    HardwareConfig.Fail($"{iContext}: each nowarn has to be an object");
                    continue;
                }
                CheckFields(lNoWarn, sNoWarnFields, iContext, "nowarn.");
                string lPattern = ReadString(lNoWarn, "regex", iContext, "nowarn.");
                if (lNoWarn["id"] is not JsonValue lValue || lValue.GetValueKind() != JsonValueKind.Number || !uint.TryParse(lValue.ToJsonString(), out uint lId))
                {
                    HardwareConfig.Fail($"{iContext}: nowarn.id has to be the number of a warning");
                    continue;
                }
                try
                {
                    iEntry.NoWarn.Add((lId, lPattern == null ? null : new Regex(lPattern)));
                }
                catch (ArgumentException)
                {
                    HardwareConfig.Fail($"{iContext}: nowarn.regex '{lPattern}' is not a valid regular expression");
                }
            }
        }

        private static void CheckFields(JsonObject iObject, string[] iKnown, string iContext, string iPath)
        {
            foreach (var lProperty in iObject)
                if (!iKnown.Contains(lProperty.Key))
                    HardwareConfig.Fail($"{iContext}: unknown field '{iPath}{lProperty.Key}'");
        }

        private static void CheckNotEmpty(JsonObject iObject, string iName, string iContext, string iPath = "")
        {
            if (GetString(iObject[iName]) == "")
                HardwareConfig.Fail($"{iContext}: {iPath}{iName} must not be empty");
        }

        private static void CheckCharacters(string iName, string iText, string iContext)
        {
            if (FindInvalidCharacter(iText) is string lCharacter)
                HardwareConfig.Fail($"{iContext}: {iName} contains the character {lCharacter}, which is not allowed in XML");
        }

        // null, if the field is missing or has the wrong type
        private static string ReadString(JsonObject iObject, string iName, string iContext, string iPath = "", bool iRequired = false)
        {
            if (!iObject.TryGetPropertyValue(iName, out JsonNode lNode))
            {
                if (iRequired) HardwareConfig.Fail($"{iContext}: {iPath}{iName} is missing");
                return null;
            }
            string lResult = GetString(lNode);
            if (lResult == null) HardwareConfig.Fail($"{iContext}: {iPath}{iName} has to be a string");
            return lResult;
        }

        private static JsonObject ReadObject(JsonObject iObject, string iName, string iContext, bool iRequired = false)
        {
            if (!iObject.TryGetPropertyValue(iName, out JsonNode lNode))
            {
                if (iRequired) HardwareConfig.Fail($"{iContext}: {iName} is missing");
                return null;
            }
            if (lNode is not JsonObject lResult)
            {
                HardwareConfig.Fail($"{iContext}: {iName} has to be an object");
                return null;
            }
            return lResult;
        }

        private static string GetString(JsonNode iNode)
        {
            return iNode is JsonValue lValue && lValue.TryGetValue(out string lResult) ? lResult : null;
        }

        // 0 for an invalid number
        private static int ParseNumber(string iNumber)
        {
            if (iNumber == null || !Regex.IsMatch(iNumber, @"^0x[0-9A-F]{4}\z")) return 0;
            int lResult = Convert.ToInt32(iNumber, 16);
            return lResult == 0xFFFF ? 0 : lResult;
        }
    }
}
