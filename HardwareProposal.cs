using System.Text;
using System.Text.Encodings.Web;
using System.Text.Json;
using System.Text.Json.Nodes;

namespace OpenKNXproducer
{
    /// <summary>
    /// Writes <OAM>.build.proposal.json: the build JSON, completed by all marked parameters and with parameters which do not
    /// exist any more moved to "removed". Devices for other build kinds stay unchanged, this application does not know their
    /// parameters. The developer takes it over by hand, the build JSON itself is never changed.
    /// Without build JSON it contains a sample entry, but just for documents which require a producer knowing this file.
    /// </summary>
    static class HardwareProposal
    {
        private const string cHardwareConfig = "hwConfig";
        private const string cRemoved = "removed";
        private const string cSample = """
            {
              "$schema": "../lib/OGM-Common/scripts/setup/build.schema.json",
              "OpenKnxContentType": "OpenKNX/ApplicationBuild",
              "OpenKnxFormatVersion": "v1.0.0",
              "devices": [
                { "id": "MY-DEVICE", "name": "My device", "no": "0xF001", "build": { "pioEnv": "release_MY_DEVICE", "featureSet": "rp2040-tp" } }
              ]
            }
            """;
        private static readonly Version sFirstVersion = new(4, 6, 0);

        public static void Write()
        {
            JsonNode lDocument;
            string lNewLine = Environment.NewLine;
            if (HardwareConfig.FileName != "")
            {
                if (HardwareConfig.Document is not JsonObject) return;
                lDocument = HardwareConfig.Document.DeepClone();
                lNewLine = File.ReadAllText(HardwareConfig.FileName).Contains("\r\n") ? "\r\n" : "\n";
            }
            else if (new CheckHelper().MinProducerVersion >= sFirstVersion)
                lDocument = JsonNode.Parse(cSample);
            else
                return;

            if (lDocument["devices"] is JsonArray lDevices)
            {
                // the sample has no entry
                bool[] lIsActive = HardwareConfig.Entries.Select(HardwareConfig.IsActive).DefaultIfEmpty(true).ToArray();
                foreach (var (lDevice, lUpdate) in lDevices.OfType<JsonObject>().Zip(lIsActive))
                    if (lUpdate) Update(lDevice);
            }

            StringBuilder lText = new();
            Format(lText, lDocument, "", false);
            lText.Append('\n');
            string lFileName = Path.Combine(HardwareConfig.CurrentDir, HardwareConfig.OamName + ".build.proposal.json");
            File.WriteAllText(lFileName, lText.ToString().Replace("\n", lNewLine), new UTF8Encoding(false));
        }

        // entries with structural errors are not changed
        private static void Update(JsonObject iDevice)
        {
            if (!TryGetObject(iDevice, cHardwareConfig, out JsonObject lConfig) || !TryGetObject(iDevice, cRemoved, out JsonObject lRemoved)) return;
            bool lIsNewConfig = lConfig == null;
            lConfig ??= new();

            // parameters which do not exist in this application, but not those of missing modules
            var lUnknown = lConfig.Where(lValue => HardwareParameters.Find(lValue.Key) == null && !HardwareParameters.IsModuleMissing(lValue.Key)).ToList();
            // removed parameters which exist again, a value in hwConfig is newer than the removed one
            foreach (var (lName, lValue) in lRemoved?.Where(lValue => HardwareParameters.Find(lValue.Key) != null).ToList() ?? [])
            {
                lRemoved.Remove(lName);
                if (!lConfig.ContainsKey(lName)) lConfig.Add(lName, lValue);
                if (lRemoved.Count == 0) iDevice.Remove(cRemoved);
            }

            foreach (var (lName, lValue) in lUnknown)
            {
                if (lRemoved?.Parent == null)
                {
                    // there is a hwConfig, because it contains the unknown parameter
                    lRemoved = new();
                    iDevice.Insert(iDevice.IndexOf(cHardwareConfig) + 1, cRemoved, lRemoved);
                }
                lConfig.Remove(lName);
                lRemoved[lName] = lValue;
            }

            foreach (HardwareParameter lParameter in HardwareParameters.All)
            {
                // a name without the suffix :n is an error the developer has to correct, so we add nothing
                if (lParameter.IsMarked && !lConfig.ContainsKey(lParameter.Name) && !lConfig.ContainsKey(lParameter.Name.Split(':')[0]))
                    lConfig.Add(lParameter.Name, lParameter.DefaultJson);
            }

            // yes/no is written as true/false, invalid values stay as they are
            foreach (var (lName, lValue) in lConfig.ToList())
                if (HardwareParameters.Find(lName) is { IsBoolean: true } lParameter && lParameter.TryGetValue(lValue, out HardwareValue lBoolean, out _))
                    lConfig[lName] = JsonValue.Create(lBoolean.Text != "0");

            if (lIsNewConfig && lConfig.Count > 0)
            {
                int lBuild = iDevice.IndexOf("build");
                iDevice.Insert(lBuild < 0 ? iDevice.Count : lBuild + 1, cHardwareConfig, lConfig);
            }
        }

        // false, if the field exists, but is not an object
        private static bool TryGetObject(JsonObject iDevice, string iName, out JsonObject oObject)
        {
            bool lExists = iDevice.TryGetPropertyValue(iName, out JsonNode lNode);
            oObject = lNode as JsonObject;
            return !lExists || oObject != null;
        }

        // indented with 2 spaces, but "build" and each entry of "nowarn" are written in one line
        private static void Format(StringBuilder iText, JsonNode iNode, string iIndent, bool iIsOneLine, string iName = "")
        {
            iIsOneLine |= iName == "build";
            JsonObject lObject = iNode as JsonObject;
            if (lObject == null && iNode is not JsonArray)
            {
                if (iNode == null) iText.Append("null");
                else if (iNode.GetValueKind() == JsonValueKind.String) AppendString(iText, iNode.GetValue<string>());
                else iText.Append(iNode.ToJsonString()); // numbers keep their notation
                return;
            }
            var lItems = lObject != null
                ? lObject.Select(lProperty => (Name: lProperty.Key, Node: lProperty.Value)).ToList()
                : ((JsonArray)iNode).Select(lItem => (Name: (string)null, Node: lItem)).ToList();
            iText.Append(lObject != null ? '{' : '[');
            string lIndent = iIndent + "  ";
            for (int lIndex = 0; lIndex < lItems.Count; lIndex++)
            {
                if (lIndex > 0) iText.Append(',');
                if (iIsOneLine) iText.Append(' ');
                else iText.Append('\n').Append(lIndent);
                var (lName, lItem) = lItems[lIndex];
                if (lName != null)
                {
                    AppendString(iText, lName);
                    iText.Append(": ");
                }
                Format(iText, lItem, lIndent, iIsOneLine || iName == "nowarn", lName);
            }
            if (lItems.Count > 0)
            {
                if (iIsOneLine) iText.Append(' ');
                else iText.Append('\n').Append(iIndent);
            }
            iText.Append(lObject != null ? '}' : ']');
        }

        // umlauts stay readable
        private static void AppendString(StringBuilder iText, string iValue)
        {
            iText.Append('"').Append(JavaScriptEncoder.UnsafeRelaxedJsonEscaping.Encode(iValue)).Append('"');
        }
    }
}
