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
    /// Generate an array of field names for ETS extensions like channel copy
    /// </summary>
    public static void GenerateScriptContent(ProcessInclude iInclude, DefineContent iDefine)
    {
        if (iDefine.NoConfigTransfer)
            return;
        if (string.IsNullOrEmpty(iDefine.template) && string.IsNullOrEmpty(iDefine.share))
            return; // pre-v1 
        Dictionary<string, string> lDict;
        XmlNodeList lParameters = iInclude.SelectNodes("//ApplicationProgram/Static/Parameters//Parameter");
        string lSuffix = "share";
        string lDelimiter = "";
        StringBuilder lParameterNames = new();
        StringBuilder lParameterDefaults = new();

        if (sParameterInfo.ContainsKey(iDefine))
            lDict = sParameterInfo[iDefine];
        else
        {
            lDict = new();
            sParameterInfo.Add(iDefine, lDict);
            // add version information, if available
            if (iDefine.NumChannels > 0)
                lDict.Add("channels", $"\"channels\": {iDefine.NumChannels}");
            if (iDefine.VerifyVersion > 0)
                lDict.Add("version", $"\"version\": 0x{iDefine.VerifyVersion:X}");

        }
        if (iDefine.template.EndsWith(Path.GetFileName(iInclude.XmlFileName)))
            lSuffix = "templ";
        lParameterNames.Append('[');
        lParameterDefaults.Append('[');
        foreach (XmlNode lNode in lParameters)
        {
            string lAccess = lNode.NodeAttr("Access");
            // we evaluate config transfer specific attributes
            string lConfigTransfer = lNode.NodeAttr("op:configTransfer");
            if (lConfigTransfer != "")
                lNode.Attributes.RemoveNamedItem("op:configTransfer");
            // following cases transfer/suppress parameters
            // 1. implicit suppress for parameters with access None or Read
            // 2. explicit suppress for parameters with configTransfer="never"
            // 3. explicit transfer for parameters with configTransfer="transfer" (overrides access None or Read)
            // 4. explicit transfer for parameters with configTransfer="always" (even if the parameter has default value)
            if (lConfigTransfer == "transfer" || lConfigTransfer == "always" || (lAccess != "None" && lAccess != "Read" && lConfigTransfer != "never"))
            {
                XmlNode lType = ProcessInclude.ParameterType(lNode.NodeAttr("ParameterType"), false);
                string lTypeName = "";
                if (lType != null) lTypeName = lType.Name;
                // determine name
                XmlNodeList lParameterRefs = iInclude.SelectNodes($"//ApplicationProgram/Static/ParameterRefs/ParameterRef[@RefId='{lNode.NodeAttr("Id")}']");
                foreach (XmlNode lParameterRef in lParameterRefs)
                {
                    string lName = lNode.NodeAttr("Name");
                    if (lName.Contains("%CC%") || lName.Contains("%CCC%"))
                    {
                        Program.Message(true, "Name {0} has wrong format, just %C% allowed", lName);
                        lName = "";
                    }
                    if (lName.Contains('~'))
                    {
                        Program.Message(true, "Name {0} contains not allowed character '~'", lName);
                        lName = "";
                    }
                    if (lName.Contains("%C%") && !iDefine.IsTemplate)
                    {
                        Program.Message("3.13.6", "Name {0} with %C% not allowed in share", lName);
                        lName = "";
                    }
                    if (lName == "") continue;
                    lName = lName.Replace("%C%", "~");
                    string lDefault = lNode.NodeAttr("Value");
                    lDefault = lParameterRef.NodeAttr("Value", lDefault); // ParameterRef default has priority
                    _ = int.TryParse(lParameterRef.NodeAttr("Id")[^2..], out int lRefSuffix);
                    if (lParameterRefs.Count > 1 || (lParameterRefs.Count == 1 && lRefSuffix != 1))
                        lName = $"{lName}:{lRefSuffix}";
                    // determine default
                    if ((lDefault.StartsWith('%') && lDefault.EndsWith('%')) || lConfigTransfer == "always")
                        lDefault = "null"; // an empty entry at the end of an array is not counted by JavaScript
                    else if ("TypeNumber,TypeRestriction".Contains(lTypeName))
                    {
                        _ = Int64.TryParse(lDefault, out long lDefaultInt);
                        lDefault = lDefaultInt.ToString();
                    }
                    else if (lTypeName == "TypeFloat")
                    {
                        _ = double.TryParse(lDefault, NumberStyles.Float, CultureInfo.InvariantCulture, out double lDefaultFloat);
                        lDefault = lDefaultFloat.ToString(CultureInfo.InvariantCulture);
                    }
                    else if (lTypeName == "TypeColor")
                    {
                        if (lDefault.Length == 7 && lDefault.StartsWith('#')) lDefault = lDefault[1..];
                        if (lDefault.Length == 6) lDefault = "FF" + lDefault;
                        _ = int.TryParse(lDefault, NumberStyles.HexNumber, CultureInfo.InvariantCulture, out int lDefaultHex);
                        lDefault = lDefaultHex.ToString();
                    }
                    else if (lTypeName == "TypePicture")
                        lDefault = "";
                    else
                        lDefault = $"\"{JavaScriptEncoder.UnsafeRelaxedJsonEscaping.Encode(lDefault)}\"";
                    if (lDefault != "")
                    {
                        lParameterNames.Append($"{lDelimiter}\"{lName}\"");
                        lParameterDefaults.Append($"{lDelimiter}{lDefault}");
                        lDelimiter = ",";
                    }
                }
            }
        }
        lParameterNames.Append(']');
        lParameterDefaults.Append(']');
        string lOutput = $"\"{lSuffix}\": {{\n    \"names\": {lParameterNames.ToString()},\n    \"defaults\": {lParameterDefaults.ToString()}\n    }}";
        if (lDict.ContainsKey(lSuffix))
            Program.Message(true, "Duplicate suffix {0} for module {1}, usually this means you included module {1} twice (copy/paste without changing prefix?)", lSuffix, iDefine.prefix);
        else
            lDict.Add(lSuffix, lOutput);
    }

}