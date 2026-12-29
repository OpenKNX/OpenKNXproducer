using System.Globalization;
using System.Numerics;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;
using System.Xml;

namespace OpenKNXproducer
{
    /// <param name="Text">Same text for the same value, independent of its notation in JSON</param>
    /// <param name="Script">JavaScript literal</param>
    record struct HardwareValue(string Text, string Script);

    /// <summary>
    /// A parameter which might depend on the hardware, this is one ParameterRef of a Parameter
    /// </summary>
    class HardwareParameter
    {
        private readonly XmlNode mType;

        public string Name { get; }                 // :n is part of the name, if there is more than one ParameterRef
        public HardwareValue Default { get; }       // ParameterRef default has priority
        public bool IsMarked { get; }
        public bool IsBoolean { get; }
        public string RefId { get; }                // Id of the ParameterRef, empty if there is none or more than one

        private string TypeName => mType?.Name ?? "";
        private bool IsInteger => TypeName is "TypeNumber" or "TypeTime" or "TypeRestriction";

        /// <param name="iParameterRef">null, if there is none or more than one</param>
        /// <param name="iType">Definition of the ParameterType, null if it is unknown</param>
        public HardwareParameter(string iName, XmlNode iParameter, XmlNode iParameterRef, XmlNode iType, bool iIsMarked)
        {
            mType = iType;
            Name = iName;
            IsMarked = iIsMarked;
            RefId = iParameterRef?.NodeAttr("Id") ?? "";
            IsBoolean = IsInteger && iType.NodeAttr("SizeInBit") == "1";
            string lDefault = iParameter.NodeAttr("Value");
            if (iParameterRef != null) lDefault = iParameterRef.NodeAttr("Value", lDefault);
            // the sanity checks add a missing # later on
            if (TypeName == "TypeColor" && !lDefault.StartsWith('#')) lDefault = '#' + lDefault;
            Default = CreateValue(lDefault);
        }

        /// <summary>
        /// Default in the notation of the build JSON. This is always a new node, so it can be added to any document
        /// </summary>
        public JsonNode DefaultJson
        {
            get
            {
                if (IsBoolean) return JsonValue.Create(Default.Text != "0");
                if (IsInteger) return JsonValue.Create(long.Parse(Default.Text, CultureInfo.InvariantCulture));
                if (TypeName != "TypeFloat") return JsonValue.Create(Default.Text);
                double lDefault = double.Parse(Default.Text, CultureInfo.InvariantCulture);
                return JsonValue.Create(double.IsFinite(lDefault) ? lDefault : 0);
            }
        }

        /// <summary>
        /// Why this parameter cannot be used as hardware value, null if it can be used
        /// </summary>
        public string TypeError => TypeName switch
        {
            "TypeNumber" or "TypeTime" or "TypeRestriction" or "TypeFloat" or "TypeText" or "TypeColor" or "TypeIPAddress" or "TypeDate" => null,
            "TypePicture" => $"{Name} is a picture, it cannot be used as hardware value",
            "" => $"{Name} has no valid ParameterType, it cannot be used as hardware value",
            _ => $"{Name} is a parameter with {TypeName}, it cannot be used as hardware value"
        };

        /// <param name="iValue">Any JSON value, null is the JSON literal null</param>
        public bool TryGetValue(JsonNode iValue, out HardwareValue oValue, out string oError)
        {
            string lText = null;
            oError = TypeError ?? TypeName switch
            {
                "TypeFloat" => ReadFloat(iValue, out lText),
                "TypeText" => ReadText(iValue, out lText),
                "TypeColor" => ReadColor(iValue, out lText),
                "TypeIPAddress" => ReadIpAddress(iValue, out lText),
                "TypeDate" => ReadString(iValue, out lText),
                _ => ReadInteger(iValue, out lText)
            };
            oValue = oError == null ? CreateValue(lText) : default;
            return oError == null;
        }

        private HardwareValue CreateValue(string iText)
        {
            // ETS uses a number for TypeTime, ConfigTransfer handles it as text
            string lScript = ExtendedEtsSupport.GetScriptValue(iText, TypeName == "TypeTime" ? "TypeNumber" : TypeName);
            if (lScript == "-0") lScript = "0"; // -0.0 is the same value as 0
            if (IsInteger || TypeName == "TypeFloat") return new(lScript, lScript);
            return new(TypeName == "TypeColor" ? iText.ToUpperInvariant() : iText, lScript);
        }

        // all methods return an error message or null

        private string ReadInteger(JsonNode iValue, out string oText)
        {
            oText = null;
            JsonValueKind lKind = GetKind(iValue);
            BigInteger lNumber;
            if (lKind is JsonValueKind.True or JsonValueKind.False)
            {
                if (!IsBoolean) return $"{Describe(iValue)} is only allowed for parameters with 1 bit";
                lNumber = lKind == JsonValueKind.True ? 1 : 0;
            }
            else
            {
                if (lKind != JsonValueKind.Number) return $"{Describe(iValue)} has to be a number";
                string lText = iValue.ToJsonString();
                if (!Regex.IsMatch(lText, @"^-?[0-9]+\z")) return $"{Describe(iValue)} has to be a number without decimals and exponent";
                lNumber = BigInteger.Parse(lText, CultureInfo.InvariantCulture);
            }
            oText = lNumber.ToString(CultureInfo.InvariantCulture);
            if (TypeName == "TypeRestriction")
            {
                bool lFound = mType.ChildNodes.Cast<XmlNode>().Any(lNode => lNode.Name == "Enumeration" && TryParse(lNode.NodeAttr("Value"), out long lEnum) && lEnum == lNumber);
                return lFound ? null : $"{Describe(iValue)} is not contained in the enumeration";
            }
            // wrong limits are reported by the sanity checks
            if (!TryParse(mType.NodeAttr("minInclusive"), out long lMin)) lMin = long.MinValue;
            if (!TryParse(mType.NodeAttr("maxInclusive"), out long lMax)) lMax = long.MaxValue;
            return lNumber >= lMin && lNumber <= lMax ? null : $"{Describe(iValue)} has to be between {lMin} and {lMax}";
        }

        private static bool TryParse(string iValue, out long oNumber)
        {
            return long.TryParse(iValue, NumberStyles.Integer, CultureInfo.InvariantCulture, out oNumber);
        }

        private string ReadFloat(JsonNode iValue, out string oText)
        {
            oText = null;
            if (GetKind(iValue) != JsonValueKind.Number) return $"{Describe(iValue)} has to be a number";
            oText = iValue.ToJsonString();
            // a number which is too large for a double is infinite
            double lNumber = double.Parse(oText, NumberStyles.Float, CultureInfo.InvariantCulture);
            double lMin = GetFloatLimit("minInclusive", double.MinValue);
            double lMax = GetFloatLimit("maxInclusive", double.MaxValue);
            return lNumber >= lMin && lNumber <= lMax ? null : string.Create(CultureInfo.InvariantCulture, $"{Describe(iValue)} has to be between {lMin} and {lMax}");
        }

        private double GetFloatLimit(string iAttribute, double iDefault)
        {
            return double.TryParse(mType.NodeAttr(iAttribute), NumberStyles.Float, CultureInfo.InvariantCulture, out double lResult) ? lResult : iDefault;
        }

        private string ReadText(JsonNode iValue, out string oText)
        {
            string lError = ReadString(iValue, out oText);
            if (lError != null) return lError;
            // a wrong SizeInBit is reported by the sanity checks
            if (!int.TryParse(mType.NodeAttr("SizeInBit"), out int lSizeInBit) || oText.Length <= lSizeInBit / 8) return null;
            return $"{Describe(iValue)} is longer than {lSizeInBit / 8} characters";
        }

        private string ReadColor(JsonNode iValue, out string oText)
        {
            string lError = ReadString(iValue, out oText);
            return lError == null && Regex.IsMatch(oText, @"^#[0-9A-Fa-f]{6}\z") ? null : $"{Describe(iValue)} is not a color, use #RRGGBB";
        }

        private string ReadIpAddress(JsonNode iValue, out string oText)
        {
            string lError = ReadString(iValue, out oText);
            return lError == null && FastRegex.IpAddress().IsMatch(oText) ? null : $"{Describe(iValue)} is not an IP address, use xxx.xxx.xxx.xxx";
        }

        private string ReadString(JsonNode iValue, out string oText)
        {
            oText = GetKind(iValue) == JsonValueKind.String ? iValue.GetValue<string>() : null;
            if (oText == null) return $"{Describe(iValue)} has to be a text";
            return HardwareFile.FindInvalidCharacter(oText) is string lCharacter ? $"value of {Name} contains the character {lCharacter}, which is not allowed in XML" : null;
        }

        private static JsonValueKind GetKind(JsonNode iValue)
        {
            return iValue?.GetValueKind() ?? JsonValueKind.Null;
        }

        // start of all messages
        private string Describe(JsonNode iValue)
        {
            string lValue = GetKind(iValue) switch
            {
                JsonValueKind.Null => "null",
                JsonValueKind.Array => "[...]",
                JsonValueKind.Object => "{...}",
                JsonValueKind.String => $"'{iValue.GetValue<string>()}'",
                _ => iValue.ToJsonString()
            };
            return $"value {lValue} of {Name}";
        }
    }

    /// <summary>
    /// Finds all hardware parameters in the resolved document and checks the values of all devices for the current build kind.
    /// Hardware parameters are marked with op:hardwareDefault or used in the hwConfig of any device.
    /// </summary>
    static class HardwareParameters
    {
        private const string cModuleSwitch = "BASE_ModuleEnabled_";

        // Ids are changed after Collect, so the ParameterRefs are assigned to their Parameter at once
        private record DocumentParameter(XmlNode Node, List<XmlNode> Refs);

        // the document: Parameters by Name and the types by the part of the Id after _PT-
        private static readonly Dictionary<string, DocumentParameter> sParameters = new(StringComparer.Ordinal);
        private static readonly Dictionary<string, XmlNode> sTypes = new(StringComparer.Ordinal);
        private static readonly HashSet<XmlNode> sMarkedParameters = [];
        // names of module switches, they are marked at the Channel of the module
        private static readonly HashSet<string> sMarkedSwitches = new(StringComparer.Ordinal);
        private static readonly Dictionary<string, HardwareParameter> sFound = new(StringComparer.Ordinal);

        /// <summary>
        /// All marked parameters and all which are used in a hwConfig, in the order of the document. Module switches are at the end.
        /// Devices for other build kinds just add parameters which a script can set here
        /// </summary>
        public static List<HardwareParameter> All { get; } = [];

        /// <summary>
        /// Removes op:hardwareDefault from the document and checks the hwConfig of all devices for the current build kind
        /// </summary>
        public static void Collect(ProcessInclude iInclude)
        {
            sParameters.Clear();
            sTypes.Clear();
            sMarkedParameters.Clear();
            sMarkedSwitches.Clear();
            sFound.Clear();
            All.Clear();
            RemoveMarks(iInclude);
            if (sMarkedParameters.Count == 0 && sMarkedSwitches.Count == 0 && !HardwareConfig.HasDevices) return;

            ReadDocument(iInclude);
            HashSet<string> lUsedNames = new(StringComparer.Ordinal);
            foreach (HardwareEntry lEntry in HardwareConfig.ActiveEntries)
                foreach (var lValue in lEntry.HwConfig)
                    if (CheckValue(lEntry, lValue.Key, lValue.Value)) lUsedNames.Add(lValue.Key);
            HashSet<string> lDynamicRefs = HardwareConfig.HasDevices ? GetDynamicRefs(iInclude) : [];
            foreach (HardwareEntry lEntry in HardwareConfig.Entries.Where(lEntry => !HardwareConfig.IsActive(lEntry)))
                lUsedNames.UnionWith(Values(lEntry).Keys.Where(lName => lDynamicRefs.Contains(Find(lName).RefId)));
            CollectParameters(lUsedNames);
            if (HardwareConfig.HasDevices) CheckDynamic(lDynamicRefs);
        }

        // the attribute is not part of the ETS xsd
        private static void RemoveMarks(ProcessInclude iInclude)
        {
            // the document is changed, so we need all nodes first
            foreach (XmlNode lNode in iInclude.SelectNodes("//*[@oknxp:hardwareDefault]").Cast<XmlNode>().ToList())
            {
                XmlNode lMark = lNode.Attributes.GetNamedItem("hardwareDefault", ProcessInclude.cOwnNamespace);
                if (lMark.Value == "true")
                {
                    if (lNode.Name == "Parameter") sMarkedParameters.Add(lNode);
                    else if (lNode.Name == "Channel") sMarkedSwitches.Add(cModuleSwitch + lNode.NodeAttr("Number"));
                }
                lNode.Attributes.RemoveNamedItem(lMark.Name);
            }
        }

        // duplicates are reported by the sanity checks
        private static void ReadDocument(ProcessInclude iInclude)
        {
            var lParameterRefs = iInclude.SelectNodes("//ApplicationProgram/Static/ParameterRefs/ParameterRef").Cast<XmlNode>().ToLookup(lNode => lNode.NodeAttr("RefId"));
            foreach (XmlNode lNode in iInclude.SelectNodes("//ApplicationProgram/Static/Parameters//Parameter[@Name]"))
                sParameters.TryAdd(lNode.NodeAttr("Name"), new(lNode, lParameterRefs[lNode.NodeAttr("Id")].ToList()));
            foreach (XmlNode lNode in iInclude.SelectNodes("//ApplicationProgram/Static/ParameterTypes/ParameterType"))
                sTypes.TryAdd(lNode.SubId("Id", "_PT-"), lNode.ChildNodes.OfType<XmlElement>().FirstOrDefault());
        }

        /// <summary>
        /// Finds a parameter by its final name. Parameters with more than one ParameterRef need the suffix :n like in ConfigTransfer.
        /// Without this suffix the parameter is also found, but it is an error to use it in a hwConfig.
        /// </summary>
        /// <returns>null, if there is no such parameter</returns>
        public static HardwareParameter Find(string iName)
        {
            if (sFound.TryGetValue(iName, out HardwareParameter lResult)) return lResult;
            string lBaseName = iName.Split(':')[0];
            if (!sParameters.TryGetValue(lBaseName, out DocumentParameter lParameter)) return null;
            XmlNode lRef = lParameter.Refs.Count == 1 ? lParameter.Refs[0] : null;
            if (lBaseName != iName)
            {
                lRef = lParameter.Refs.Count > 1 ? lParameter.Refs.Find(lNode => GetRefName(lBaseName, lNode) == iName) : null;
                if (lRef == null) return null;
            }
            sTypes.TryGetValue(lParameter.Node.SubId("ParameterType", "_PT-"), out XmlNode lType);
            lResult = new(iName, lParameter.Node, lRef, lType, sMarkedParameters.Contains(lParameter.Node) || sMarkedSwitches.Contains(iName));
            sFound.Add(iName, lResult);
            return lResult;
        }

        private static string GetRefName(string iName, XmlNode iParameterRef)
        {
            return $"{iName}:{ExtendedEtsSupport.GetRefSuffix(iParameterRef.NodeAttr("Id"))}";
        }

        // names of all ParameterRefs, empty if the name of the parameter is sufficient
        private static List<string> GetRefNames(string iName)
        {
            if (!sParameters.TryGetValue(iName, out DocumentParameter lParameter)) return [];
            return lParameter.Refs.Count > 1 ? lParameter.Refs.ConvertAll(lRef => GetRefName(iName, lRef)) : [];
        }

        /// <summary>
        /// The whole module of the parameter is not part of this application
        /// </summary>
        public static bool IsModuleMissing(string iName)
        {
            return Find(iName) == null && FindMissingModule(iName) != "";
        }

        // prefix of the missing module, empty if the module exists or if there is no prefix
        private static string FindMissingModule(string iName)
        {
            var lDefines = DefineContent.Defines();
            string lName = iName.Split(':')[0];
            if (lName.StartsWith(cModuleSwitch, StringComparison.Ordinal))
            {
                string lModule = lName[cModuleSwitch.Length..];
                if (!lDefines.ContainsKey(lModule)) return lModule;
            }
            if (lDefines.Keys.Any(lPrefix => lName.StartsWith(lPrefix + '_', StringComparison.Ordinal))) return "";
            // the prefix of an unknown module ends with the first _
            return lName[..Math.Max(lName.IndexOf('_'), 0)];
        }

        /// <summary>
        /// Valid values of a device by parameter name. Values of missing modules are skipped
        /// </summary>
        public static SortedDictionary<string, HardwareValue> Values(HardwareEntry iEntry)
        {
            SortedDictionary<string, HardwareValue> lResult = new(StringComparer.Ordinal);
            foreach (var lValue in iEntry.HwConfig)
                if (GetRefNames(lValue.Key).Count == 0 && Find(lValue.Key) is HardwareParameter lParameter && lParameter.TryGetValue(lValue.Value, out HardwareValue lResultValue, out _))
                    lResult[lValue.Key] = lResultValue;
            return lResult;
        }

        /// <returns>true, if the name belongs to a parameter which can be used as hardware value</returns>
        private static bool CheckValue(HardwareEntry iEntry, string iName, JsonNode iValue)
        {
            HardwareParameter lParameter = Find(iName);
            if (lParameter == null)
            {
                string lModule = FindMissingModule(iName);
                if (lModule != "")
                    HardwareConfig.Warn(17, iEntry, "Module {0} is not part of this application or its prefix is misspelled, its hardware values are ignored", lModule);
                else
                    HardwareConfig.Fail("Device '{0}': unknown parameter {1}", iEntry.Label, iName);
                return false;
            }
            if (CheckRefNames(iName)) return false;
            if (!lParameter.TryGetValue(iValue, out _, out string lError))
                HardwareConfig.Fail("Device '{0}': {1}", iEntry.Label, lError);
            if (lParameter.TypeError != null) return false;
            // module switches are generated, so nobody can mark them
            if (!lParameter.IsMarked && !iName.StartsWith(cModuleSwitch, StringComparison.Ordinal))
                HardwareConfig.Warn(16, iEntry, "Parameter {0} is used as hardware value, but it is not marked with op:hardwareDefault (ask the module developer or suppress it with op:nowarn)", iName);
            return true;
        }

        /// <returns>true, if there is more than one ParameterRef, but the name does not contain which one is meant</returns>
        private static bool CheckRefNames(string iName)
        {
            List<string> lRefNames = GetRefNames(iName);
            if (lRefNames.Count == 0) return false;
            HardwareConfig.Fail("Parameter {0} has more than one ParameterRef, use {1} or {2}", iName, string.Join(", ", lRefNames.SkipLast(1)), lRefNames[^1]);
            return true;
        }

        private static void CollectParameters(HashSet<string> iUsedNames)
        {
            HashSet<string> lBaseNames = new(iUsedNames.Select(lName => lName.Split(':')[0]), StringComparer.Ordinal);
            List<HardwareParameter> lSwitches = [];
            foreach (var (lName, (lNode, lRefs)) in sParameters)
            {
                bool lIsUsed = lBaseNames.Contains(lName);
                if (lName.StartsWith(cModuleSwitch, StringComparison.Ordinal))
                {
                    // a switch without ParameterRef is not part of the module list, so there is nothing to switch
                    // Find is null for a name with ':', which is reserved for the suffix of a ParameterRef
                    if ((lIsUsed || (sMarkedSwitches.Contains(lName) && lRefs.Count > 0)) && Find(lName) is HardwareParameter lSwitch) lSwitches.Add(lSwitch);
                    continue;
                }
                if (!lIsUsed && !sMarkedParameters.Contains(lNode)) continue;
                if (lIsUsed && GetRefNames(lName) is { Count: > 0 } lRefNames)
                {
                    All.AddRange(lRefNames.Where(iUsedNames.Contains).Select(Find));
                    continue;
                }
                if (CheckRefNames(lName)) continue;
                HardwareParameter lParameter = Find(lName);
                if (lParameter == null) HardwareConfig.Fail("Parameter {0} cannot be used as hardware value, its name contains ':'", lName);
                else if (lParameter.TypeError == null) All.Add(lParameter);
                else HardwareConfig.Fail("Parameter {0}", lParameter.TypeError);
            }
            All.AddRange(lSwitches);
        }

        // Ids of all ParameterRefs which are used in Dynamic
        private static HashSet<string> GetDynamicRefs(ProcessInclude iInclude)
        {
            HashSet<string> lResult = new(StringComparer.Ordinal);
            XmlNode lDynamic = iInclude.SelectSingleNode("//ApplicationProgram/Dynamic");
            if (lDynamic != null)
                foreach (var (lAttribute, lNodes) in lDynamic.ElementsByAttribute("RefId", "ParamRefId", "TargetParamRefRef", "SourceParamRefRef"))
                    foreach (XmlNode lNode in lNodes)
                        if (lNode.Name is "ParameterRefRef" or "choose" or "Assign") lResult.Add(lNode.NodeAttr(lAttribute));
            return lResult;
        }

        // ETS does not know parameters which are not part of Dynamic, so a script cannot set them
        private static void CheckDynamic(HashSet<string> iDynamicRefs)
        {
            foreach (HardwareParameter lParameter in All)
                if (!iDynamicRefs.Contains(lParameter.RefId))
                    HardwareConfig.Fail("Parameter {0} is a hardware parameter, but it is not used in the dynamic part", lParameter.Name);
        }
    }
}
