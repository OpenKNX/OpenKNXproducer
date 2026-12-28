using System.Collections;
using System.ComponentModel.DataAnnotations;
using System.Diagnostics;
using System.Globalization;
using System.Text;
using System.Text.Encodings.Web;
using System.Xml;
using OpenKNXproducer;

static class ExtendedEtsSupport
{
    static readonly Dictionary<DefineContent, Dictionary<string, string>> sParameterInfo = new();

    public static readonly StringBuilder GeneratedHeaderAddon = new();

    
    public static string ParameterInfo
    {
        get
        {
            string lResult = "\nvar uctChannelParams = {";
            foreach (var lEntry in sParameterInfo)
            {
                Dictionary<string, string> lModuleParams = lEntry.Value;
                lResult += $"\n\"{lEntry.Key.prefix}\": {{";
                foreach (var lModuleParam in lModuleParams)
                {
                    lResult += $"\n  {lModuleParam.Value},";
                }
                lResult = lResult[..^1] + "},";
            }
            lResult = lResult[..^1] + "\n};";
            return lResult;
        }
    }

    static string mScriptModuleIdPrefix = "\nvar baseModuleIdPrefix = [";
    static bool mModulesListGenerated = false;

    public static bool ModulesListGenerated { get { return mModulesListGenerated; } }

    // generate all parameters in common before heder file generation starts
    public static void GenerateModuleListPreprocess(ProcessInclude iInclude, XmlDocument iDocument)
    {
        int moduleCount = -1;
        // each module needs a parameter, we search for the insertion point
        XmlNode lParameterInsert = iInclude.SelectSingleNode("//ApplicationProgram/Static/Parameters//Parameter[contains(@Id,'%ProducerModuleId%')]");
        if (lParameterInsert != null)
        {
            // at this point we are in the parameter include of Common, we can generate addisional 
            Console.Write("Preprocess module list... ");
            moduleCount = 0;
            Dictionary<int, string> lUsedModuleTypes = [];
            foreach (DefineContent lDefine in DefineContent.Defines().Values)
            {
                if (lDefine.prefix != "LOG")
                {                       
                    if (lUsedModuleTypes.TryGetValue(lDefine.ModuleType, out string lUsedPrefix))
                    {
                        if (lDefine.prefixSubmodule == lDefine.prefix)
                        {
                            lUsedModuleTypes.Remove(lDefine.ModuleType);                             
                        }
                        // it is ok, if both belong to the same module, check in both directions
                        else if (lUsedPrefix != lDefine.prefixSubmodule)
                        {
                            Program.Message("3.13.0", "ModuleType has to be unique, you use the same Module type in {0} and {1}", lDefine.prefix, lUsedPrefix);
                            continue; // module types cannot be reused
                        } else 
                            continue; // module types can be reused for submodules
                    } 
                    lUsedModuleTypes.Add(lDefine.ModuleType, lDefine.prefix);
                }
                else
                {
                    var lEntry = lUsedModuleTypes.FirstOrDefault(x => x.Value == "BASE");
                    if (lEntry.Key != lDefine.ModuleType)
                    {
                        Program.Message("3.13.0", "ModuleType for LOG ({0}) ist not the same as BASE ({1})", lDefine.ModuleType, lEntry.Key);
                    }
                }
                if (lDefine.NoConfigTransfer && lDefine.prefix != "UCT")
                    continue; // skip old modules
                if (lDefine.prefixSubmodule != lDefine.prefix)
                    continue; // skip modules which are only submodules of another module, they will be handled together with their main module
                    
                moduleCount++;
                GeneratedHeaderAddon.AppendLine($"#define ETS_ModuleId_{lDefine.prefix} {moduleCount}");
                // add script extension
                mScriptModuleIdPrefix += $"\"{lDefine.prefix}\",";
                if (lDefine.prefix == "BASE")
                    continue; // skip Common

                // parameter id
                string lId = lParameterInsert.NodeAttr("Id").Replace("%ProducerModuleId%", lDefine.ModuleType.ToString("D2"));
                // we create a new parameter for each channel  
                XmlNode lParameter = lParameterInsert.CloneNode(true);
                lParameter.Attributes["Id"].Value = lId;
                XmlAttribute lAttr = lParameter.Attributes["Offset"];
                if (lAttr != null) lAttr.Value = ((byte)((moduleCount - 1) / 8)).ToString();
                lAttr = lParameter.Attributes["BitOffset"];
                if (lAttr != null) lAttr.Value = ((byte)((moduleCount - 1) % 8)).ToString();
                lParameter.Attributes["Name"].Value = lParameter.Attributes["Name"].Value.Replace("%ProducerModuleName%", "ModuleEnabled_" + lDefine.prefix);
                lParameter.Attributes["Text"].Value = lParameter.Attributes["Text"].Value.Replace("%ProducerModuleText%", lDefine.prefix);
                lParameterInsert.ParentNode.AppendChild(lParameter);
            }
            lParameterInsert.ParentNode.RemoveChild(lParameterInsert);
            if (moduleCount <= 0)
                Console.WriteLine("OK (skipped, Common too old)");
            else
            {
                Console.WriteLine("OK");
                GeneratedHeaderAddon.Insert(0, $"#define ETS_ModuleId_NONE 0\n");
                mScriptModuleIdPrefix = mScriptModuleIdPrefix[..^1] + "];\n";
                mModulesListGenerated = true;
            }
        }
    }

    /// <summary>
    /// Nodes in Common which are the templates for the module list. They are copied for each module and removed afterwards
    /// </summary>
    private class ModuleListTemplate
    {
        public XmlNode ParameterRef { get; }
        public XmlNode Row { get; }
        public XmlNode Switch { get; }
        public XmlNode ModuleName { get; }
        public XmlNode ModuleVersion { get; }

        /// <returns>null, if Common does not support the module list</returns>
        public static ModuleListTemplate Find(ProcessInclude iInclude, XmlNode iModuleParameter)
        {
            string lIdPrefix = iModuleParameter.NodeAttr("Id")[..^2];
            XmlNode lParameterRef = iInclude.SelectSingleNode($"//ApplicationProgram/Static/ParameterRefs/ParameterRef[@RefId='{lIdPrefix}%ProducerModuleId%']");
            XmlNode lPage = iInclude.SelectSingleNode("//ParameterBlock[@Name='BASE_OpenKNXproducerModules']");
            return lParameterRef == null || lPage == null ? null : new ModuleListTemplate(lParameterRef, lPage, lIdPrefix);
        }

        private ModuleListTemplate(XmlNode iParameterRef, XmlNode iPage, string iIdPrefix)
        {
            ParameterRef = iParameterRef;
            Row = FindNode(iPage, "//Row[starts-with(@Name,'BASE_Row%ModuleCount')]");
            Switch = FindNode(iPage, $"//ParameterRefRef[@RefId='{iIdPrefix}%ProducerModuleRefId%']");
            ModuleName = FindNode(iPage, "//ParameterSeparator[@Text='%ProducerModuleName%']");
            ModuleVersion = FindNode(iPage, "//ParameterSeparator[@Text='%ProducerModuleVersion%']");
        }

        private static XmlNode FindNode(XmlNode iPage, string iXPath)
        {
            return iPage.SelectSingleNode(iXPath)
                ?? throw new DocumentException($"The module list in {iPage.NodeAttr("Name")} is incomplete, the template {iXPath} is missing");
        }

        /// <summary>
        /// Inserts a copy in front of the template, so all copies have the same order as the modules
        /// </summary>
        public static XmlNode InsertCopy(XmlNode iTemplate)
        {
            return iTemplate.ParentNode.InsertBefore(iTemplate.CloneNode(true), iTemplate);
        }

        public void Remove()
        {
            foreach (XmlNode lNode in new[] { ParameterRef, Row, Switch, ModuleName, ModuleVersion })
                lNode.ParentNode.RemoveChild(lNode);
        }
    }

    // finish generation of module list after all modules are processed
    private static void GenerateModuleListPostprocess(ProcessInclude iInclude)
    {
        // we generate a list of modules, which is used in ETS to enable/disable module visibility
        Console.Write("Generating module list... ");
        // each module has a parameter, they were generated by GenerateModuleListPreprocess
        XmlNode lModuleParameter = iInclude.SelectSingleNode("//ApplicationProgram/Static/Parameters//Parameter[contains(@Name, 'BASE_ModuleEnabled_')]");
        ModuleListTemplate lTemplate = lModuleParameter == null ? null : ModuleListTemplate.Find(iInclude, lModuleParameter);
        int lModuleCount = 0;
        if (lTemplate != null)
        {
            // here we also reuse part parameter parsing code
            ParamEntry lRowNumber = new("%ModuleCount%");
            // we search all Channels, which are used to generate the module list
            foreach (XmlNode lChannel in iInclude.SelectNodes("//ApplicationProgram/Dynamic/Channel"))
            {
                string lModulePrefix = lChannel.NodeAttr("Number");
                if (lModulePrefix == "BASE") continue; // skip Common
                lModuleCount++;
                // Verify that module prefix exists
                DefineContent lDefine = DefineContent.GetDefineContent(lModulePrefix);
                if (lDefine.header == null) continue; // skip unknown modules
                // get the right parameter for this module, the prefix might be part of another prefix
                XmlNode lParameter = lModuleParameter.ParentNode.SelectSingleNode($"Parameter[@Name='BASE_ModuleEnabled_{lModulePrefix}']");
                if (lParameter == null) continue;
                lRowNumber.Next();
                string lRefId = AddModuleToList(lTemplate, lParameter, lRowNumber, lModulePrefix, lChannel.NodeAttr("Text"), lDefine.VerifyVersionString);
                AddModuleSwitch(iInclude, lChannel, lRefId);
            }
            lTemplate.Remove();
        }
        if (lModuleCount == 0)
        {
            Console.WriteLine("OK (skipped, Common too old)");
            return;
        }
        Console.WriteLine("OK");
        XmlNode lScript = iInclude.SelectSingleNode("//ApplicationProgram/Static/Script");
        if (lScript != null)
            lScript.InnerText = mScriptModuleIdPrefix + lScript.InnerText;
    }

    /// <summary>
    /// Adds a new row with switch, name and version of a module to the module list
    /// </summary>
    /// <returns>Id of the ParameterRef, which is used to switch the module on and off</returns>
    private static string AddModuleToList(ModuleListTemplate iTemplate, XmlNode iParameter, ParamEntry iRowNumber, string iPrefix, string iName, string iVersion)
    {
        string lId = iParameter.NodeAttr("Id");
        iParameter.Attributes["Text"].Value = iParameter.Attributes["Text"].Value.Replace(iPrefix, iName);
        // the parameter needs a ParameterRef
        string lRefId = lId + "_R-" + lId.Split('-')[1] + "01";
        XmlNode lParameterRef = ModuleListTemplate.InsertCopy(iTemplate.ParameterRef);
        lParameterRef.Attributes["Id"].Value = lRefId;
        lParameterRef.Attributes["RefId"].Value = lId;

        XmlNode lRow = ModuleListTemplate.InsertCopy(iTemplate.Row);
        ProcessPart.ReplaceAttribute(lRow.Attributes["Id"], iRowNumber);
        ProcessPart.ReplaceAttribute(lRow.Attributes["Name"], iRowNumber);

        XmlNode lSwitch = ModuleListTemplate.InsertCopy(iTemplate.Switch);
        lSwitch.Attributes["RefId"].Value = lRefId;
        ProcessPart.ReplaceAttribute(lSwitch.Attributes["Cell"], iRowNumber);

        XmlNode lName = ModuleListTemplate.InsertCopy(iTemplate.ModuleName);
        lName.Attributes["Text"].Value = iName;
        ProcessPart.ReplaceAttribute(lName.Attributes["Cell"], iRowNumber);

        XmlNode lVersion = ModuleListTemplate.InsertCopy(iTemplate.ModuleVersion);
        lVersion.Attributes["Text"].Value = iVersion;
        ProcessPart.ReplaceAttribute(lVersion.Attributes["Cell"], iRowNumber);
        return lRefId;
    }

    /// <summary>
    /// The page of a module is just visible if the module is switched on
    /// </summary>
    private static void AddModuleSwitch(ProcessInclude iInclude, XmlNode iChannel, string iRefId)
    {
        XmlNode lChoose = iInclude.CreateElement("choose", "ParamRefId", iRefId);
        XmlNode lWhen = iInclude.CreateElement("when", "test", "1");
        lChoose.AppendChild(lWhen);
        iChannel.ParentNode.ReplaceChild(lChoose, iChannel);
        lWhen.AppendChild(iChannel);
    }

    private static bool GenerateModuleSelector(ProcessInclude iInclude, int iApplicationVersion, int iApplicationNumber)
    {
        Console.Write("Generating ConfigTransfer extensions... ");
        XmlNode lModuleSelector = iInclude.CreateElement("ParameterType", "Id", "%AID%_PT-ModuleSelector", "Name", "ModuleSelector");
        XmlNode lTypeRestriction = iInclude.CreateElement("TypeRestriction", "Base", "Value", "SizeInBit", "8", "UIHint", "DropDown");
        lTypeRestriction.AppendChild(iInclude.CreateElement("Enumeration", "Text", "Bitte wählen...", "Value", "255", "Id", "%ENID%"));
        XmlNode lModuleSelectorCopy = iInclude.CreateElement("ParameterType", "Id", "%AID%_PT-ModuleSelectorWithChannels", "Name", "ModuleSelectorWithChannels");
        lModuleSelector.AppendChild(lTypeRestriction);
        XmlNode lTypeRestrictionCopy = iInclude.CreateElement("TypeRestriction", "Base", "Value", "SizeInBit", "8", "UIHint", "DropDown");
        lTypeRestrictionCopy.AppendChild(iInclude.CreateElement("Enumeration", "Text", "Bitte wählen...", "Value", "255", "Id", "%ENID%"));
        lModuleSelectorCopy.AppendChild(lTypeRestrictionCopy);
        int lCount = 0;
        string lVersionInformation = $"\nvar uctVersionInformation = [0x{iApplicationNumber:X}, 0x{iApplicationVersion:X}];";
        string lModuleOrder = "\nvar uctModuleOrder = [";
        XmlNodeList lChannels = iInclude.SelectNodes("//ApplicationProgram/Dynamic/Channel");
        IEnumerator lIterator = lChannels.GetEnumerator();
        lIterator.Reset();
        var lModuleSelectorCopyCounter = 0;
        var lModuleSelectorCopyValue = 255;
        foreach (var lEntry in sParameterInfo)
        {
            string lText = lEntry.Key.prefix;
            if (lEntry.Key.ConfigTransferName != "")
                lText = lEntry.Key.ConfigTransferName;
            for (int lIndex = 0; lIndex < lChannels.Count; lIndex++)
            {
                if (!lIterator.MoveNext())
                {
                    lIterator.Reset();
                    lIterator.MoveNext();
                }
                XmlNode lChannel = (XmlNode)lIterator.Current;
                if (lChannel.NodeAttr("Name").Contains(lText))
                {
                    lText = lChannel.NodeAttr("Text");
                    break;
                }
            }
            if (lEntry.Key.NumChannels > 0)
            {
                lTypeRestrictionCopy.AppendChild(iInclude.CreateElement("Enumeration", "Text", lText, "Value", lCount.ToString(), "Id", "%ENID%"));
                lModuleSelectorCopyCounter++;
                lModuleSelectorCopyValue = lCount;
            }
            lTypeRestriction.AppendChild(iInclude.CreateElement("Enumeration", "Text", lText, "Value", lCount++.ToString(), "Id", "%ENID%"));
            lModuleOrder += "\"" + lEntry.Key.prefix + "\",";
        }
        // special handling if there is just on entry in ModuleSelectorCopy dropdown
        if (lModuleSelectorCopyCounter == 1)
        {
            // we remove the "please choose" entry from dropdown
            lTypeRestrictionCopy.RemoveChild(lTypeRestrictionCopy.FirstChild);
            // and we replace the default values of according parameters to the new entry
            XmlNodeList lParameters = iInclude.SelectNodes("//ApplicationProgram/Static/Parameters//Parameter[@ParameterType='%AID%_PT-ModuleSelectorWithChannels']");
            foreach (XmlNode lParameter in lParameters)
            {
                if (lParameter.NodeAttr("Value") == "255")
                {
                    lParameter.Attributes["Value"].Value = lModuleSelectorCopyValue.ToString();
                }
            }
        }
        lModuleOrder = lModuleOrder[..^1] + "];\n";
        XmlNode lNode = iInclude.SelectSingleNode("//ApplicationProgram/Static/ParameterTypes");
        lNode?.InsertAfter(lModuleSelector, null);
        lNode?.InsertAfter(lModuleSelectorCopy, lModuleSelector);
        if (lNode != null)
        {
            lNode = iInclude.SelectSingleNode("//ApplicationProgram/Static/Script");
            if (lNode != null)
                lNode.InnerText = lVersionInformation + lModuleOrder + lNode.InnerText;
        }
        if (lNode == null)
            Console.WriteLine("Not possible, ConfigTrasfer not supported");
        else
            Console.WriteLine("OK");
        return lNode != null;
    }

    public static bool AddEtsExtensions(ProcessInclude iInclude, int iApplicationVersion, int iApplicationNumber)
    {
        if (!DefineContent.WithConfigTransfer)
            return false;
        XmlNode lScript = iInclude.SelectSingleNode("//ApplicationProgram/Static/Script");
        if (lScript == null)
            return false;
        lScript.InnerText = ParameterInfo + "\n\n" + lScript.InnerText;
        GenerateModuleSelector(iInclude, iApplicationVersion, iApplicationNumber);
        GenerateModuleListPostprocess(iInclude);
        return true;
    }

    /// <summary>
    /// Generate an array of field names and an array of their default values for ETS extensions like channel copy
    /// </summary>
    public static void GenerateScriptContent(ProcessInclude iInclude, DefineContent iDefine)
    {
        if (iDefine.NoConfigTransfer)
            return;
        if (string.IsNullOrEmpty(iDefine.template) && string.IsNullOrEmpty(iDefine.share))
            return; // pre-v1 
        List<string> lNames = [];
        List<string> lDefaults = [];
        // a search for the ParameterRefs of each single parameter would be very slow
        ILookup<string, XmlNode> lAllParameterRefs = iInclude.SelectNodes("//ApplicationProgram/Static/ParameterRefs/ParameterRef").Cast<XmlNode>().ToLookup(lNode => lNode.NodeAttr("RefId"));
        foreach (XmlNode lNode in iInclude.SelectNodes("//ApplicationProgram/Static/Parameters//Parameter"))
        {
            // we evaluate config transfer specific attributes
            string lConfigTransfer = lNode.NodeAttr("op:configTransfer");
            if (lConfigTransfer != "")
                lNode.Attributes.RemoveNamedItem("op:configTransfer");
            if (!IsTransferred(lNode.NodeAttr("Access"), lConfigTransfer))
                continue;
            string lTypeName = ProcessInclude.ParameterType(lNode.NodeAttr("ParameterType"), false)?.Name ?? "";
            List<XmlNode> lParameterRefs = lAllParameterRefs[lNode.NodeAttr("Id")].ToList();
            foreach (XmlNode lParameterRef in lParameterRefs)
            {
                string lName = GetScriptName(lNode.NodeAttr("Name"), lParameterRef.NodeAttr("Id"), lParameterRefs.Count, iDefine.IsTemplate);
                string lValue = lParameterRef.NodeAttr("Value", lNode.NodeAttr("Value")); // ParameterRef default has priority
                string lDefault = lConfigTransfer == "always" ? cNoDefault : GetScriptDefault(lValue, lTypeName);
                if (lName != "" && lDefault != "")
                {
                    lNames.Add($"\"{lName}\"");
                    lDefaults.Add(lDefault);
                }
            }
        }
        string lSuffix = iDefine.template.EndsWith(Path.GetFileName(iInclude.XmlFileName)) ? "templ" : "share";
        string lOutput = $"\"{lSuffix}\": {{\n    \"names\": [{string.Join(',', lNames)}],\n    \"defaults\": [{string.Join(',', lDefaults)}]\n    }}";
        if (!GetModuleInfo(iDefine).TryAdd(lSuffix, lOutput))
            Program.Message(true, "Duplicate suffix {0} for module {1}, usually this means you included module {1} twice (copy/paste without changing prefix?)", lSuffix, iDefine.prefix);
    }

    // JavaScript value for a parameter without a default. It must not be empty, an empty entry at the end of an array is not counted
    const string cNoDefault = "null";

    private static Dictionary<string, string> GetModuleInfo(DefineContent iDefine)
    {
        if (!sParameterInfo.TryGetValue(iDefine, out Dictionary<string, string> lResult))
        {
            lResult = [];
            sParameterInfo.Add(iDefine, lResult);
            // add version information, if available
            if (iDefine.NumChannels > 0)
                lResult.Add("channels", $"\"channels\": {iDefine.NumChannels}");
            if (iDefine.VerifyVersion > 0)
                lResult.Add("version", $"\"version\": 0x{iDefine.VerifyVersion:X}");
        }
        return lResult;
    }

    // following cases transfer/suppress parameters
    // 1. implicit suppress for parameters with access None or Read
    // 2. explicit suppress for parameters with configTransfer="never"
    // 3. explicit transfer for parameters with configTransfer="transfer" (overrides access None or Read)
    // 4. explicit transfer for parameters with configTransfer="always" (even if the parameter has default value)
    private static bool IsTransferred(string iAccess, string iConfigTransfer)
    {
        if (iConfigTransfer == "transfer" || iConfigTransfer == "always") return true;
        return iAccess != "None" && iAccess != "Read" && iConfigTransfer != "never";
    }

    /// <returns>Name with ~ as placeholder for the channel and :n for the n-th ParameterRef, empty if the name is not allowed</returns>
    private static string GetScriptName(string iName, string iParameterRefId, int iParameterRefCount, bool iIsTemplate)
    {
        if (iName.Contains("%CC%") || iName.Contains("%CCC%"))
        {
            Program.Message(true, "Name {0} has wrong format, just %C% allowed", iName);
            return "";
        }
        if (iName.Contains('~'))
        {
            Program.Message(true, "Name {0} contains not allowed character '~'", iName);
            return "";
        }
        if (iName.Contains("%C%") && !iIsTemplate)
        {
            Program.Message("3.13.6", "Name {0} with %C% not allowed in share", iName);
            return "";
        }
        string lResult = iName.Replace("%C%", "~");
        int lRefSuffix = GetRefSuffix(iParameterRefId);
        if (iParameterRefCount > 1 || lRefSuffix != 1)
            lResult = $"{lResult}:{lRefSuffix}";
        return lResult;
    }

    /// <returns>Number of the ParameterRef, these are the last two digits of its Id</returns>
    public static int GetRefSuffix(string iParameterRefId)
    {
        _ = int.TryParse(iParameterRefId[Math.Max(iParameterRefId.Length - 2, 0)..], out int lRefSuffix);
        return lRefSuffix;
    }

    /// <returns>Default as JavaScript value, empty if the parameter has no value at all</returns>
    private static string GetScriptDefault(string iValue, string iTypeName)
    {
        if (iValue.StartsWith('%') && iValue.EndsWith('%'))
            return cNoDefault;
        return GetScriptValue(iValue, iTypeName);
    }

    /// <returns>JavaScript value, empty if the parameter has no value at all</returns>
    public static string GetScriptValue(string iValue, string iTypeName)
    {
        switch (iTypeName)
        {
            case "": // the type is not known
            case "TypeNumber":
            case "TypeRestriction":
                _ = long.TryParse(iValue, NumberStyles.Integer, CultureInfo.InvariantCulture, out long lInt);
                return lInt.ToString(CultureInfo.InvariantCulture);
            case "TypeFloat":
                _ = double.TryParse(iValue, NumberStyles.Float, CultureInfo.InvariantCulture, out double lFloat);
                return lFloat.ToString(CultureInfo.InvariantCulture);
            case "TypeColor":
                if (iValue.Length == 7 && iValue.StartsWith('#')) iValue = iValue[1..];
                if (iValue.Length == 6) iValue = "FF" + iValue;
                _ = int.TryParse(iValue, NumberStyles.HexNumber, CultureInfo.InvariantCulture, out int lColor);
                return lColor.ToString(CultureInfo.InvariantCulture);
            case "TypePicture":
                return "";
            default:
                // quotes, backslashes and line breaks would break the whole script
                return $"\"{JavaScriptEncoder.UnsafeRelaxedJsonEscaping.Encode(iValue)}\"";
        }
    }

}