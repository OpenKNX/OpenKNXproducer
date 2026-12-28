using System.Xml;
using System.Xml.XPath;
using System.Text.RegularExpressions;
using System.Text;
using System.Globalization;

namespace OpenKNXproducer
{
    /// <summary>
    /// A document cannot be processed due to an error of the user (i.e. missing file), the message is sufficient to fix it
    /// </summary>
    public class DocumentException(string iMessage, Exception iInner = null) : Exception(iMessage, iInner) { }

    public partial class ProcessInclude
    {

        public const string cOwnNamespace = "http://github.com/OpenKNX/OpenKNXproducer";
        public const string cApplicationProgramPath = "/KNX/ManufacturerData/Manufacturer/ApplicationPrograms/ApplicationProgram";
        public class ConfigEntry
        {
            public string ConfigValue;
            public bool WasReplaced;
        }
        public static readonly Dictionary<string, ConfigEntry> Config = [];
        // there is a config name which contains a further %, i.e. %A%B%
        private static bool sHasNestedConfigName = false;
        public static readonly List<XmlNode> MinVersionNodes = [];    
        public static XmlNamespaceManager nsmgr;
        private readonly XmlDocument mDocument = new();
        private bool mLoaded = false;
        readonly StringBuilder mHeaderGenerated = new();
        private static readonly Dictionary<string, XmlNode> sParameterTypes = new();
        private bool mParameterTypesFetched;
        private static readonly Dictionary<string, ProcessInclude> gIncludes = new();
        private static int sMaxKoNumber = 0;
        private readonly string mXmlFileName;
        public string XmlFileName { get { return mXmlFileName; } }
        private readonly string mHeaderPrefixName;
        private bool mHeaderParameterStartGenerated;
        private bool mHeaderParameterBlockGenerated;
        private bool mHeaderKoStartGenerated;
        private bool mHeaderKoBlockGenerated;
        private int mChannelCount = 1;
        public int OriginalChannelCount = -1;
        public int ParameterBlockOffset = 0;
        public int ParameterBlockSize = -1;
        public int KoOffset = 0;
        public int KoSingleOffset = 0;
        public int ModuleType = 1;
        public bool IsScript = false;
        public string[] ReplaceKeys = { };
        public string[] ReplaceValues = { };
        private int mKoBlockSize = 0;
        public static bool Renumber = false;
        public static bool AbsoluteSingleParameters = false;
        public bool IsInnerInclude = false;
        public bool IsPart = false;

        public int ChannelCount
        {
            get { return mChannelCount; }
            set
            {
                mChannelCount = value;
                OriginalChannelCount = value;
            }
        }

        private static bool MergeParameterTypes(XmlNode iMergeTarget, XmlNode iMergeSource)
        {
            // check merge preconditions
            if (iMergeTarget == null || iMergeSource == null) return false;
            XmlNode lSourceChild = iMergeSource.FirstChild;
            XmlNode lTargetChild = iMergeTarget;
            if (lSourceChild == null) return false;
            // we only merge restrictions, other PT are merged if they are identical
            if (lSourceChild.Name != "TypeRestriction")
                return lSourceChild.OuterXml == lTargetChild.OuterXml;
            // Precheck (speedup): if source && target are identical, there is no need to merge
            if (lSourceChild.OuterXml == lTargetChild.OuterXml) return true;
            // the remainig case are different TypeRestriction
            // Size has to be identical
            if (lSourceChild.Name != lTargetChild.Name || lSourceChild.NodeAttr("Base") != lTargetChild.NodeAttr("Base") || lSourceChild.NodeAttr("SizeInBit") != lTargetChild.NodeAttr("SizeInBit"))
            {
                // we have to check the parameter types, if they are compatible
                // if not, we cannot merge them
                Program.Message(true, "Merging ParameterType {0}: Source and Target are not compatible!", iMergeSource.NodeAttr("Name"));
                return false;
            }

            // first step: take all enumerations from source, which are not contained in target
            List<XmlNode> lEnums = [];
            // Loop in loop, might be performance critical with huge enumerations
            foreach (XmlNode lSourceNode in lSourceChild.ChildNodes)
            {
                bool lFound = false;
                if (lSourceNode.NodeType == XmlNodeType.Comment) continue;
                // speed: we check only if values are equal
                _ = int.TryParse(lSourceNode.NodeAttr("Value"), out int lSourceValue);
                foreach (XmlNode lTargetNode in lTargetChild.ChildNodes)
                {
                    if (lTargetNode.NodeType == XmlNodeType.Comment) continue;
                    _ = int.TryParse(lTargetNode.NodeAttr("Value"), out int lTargetValue);
                    if (lSourceValue == lTargetValue)
                    {
                        // the enumeration of the source is dropped, its text would get lost silently
                        if (lSourceNode.NodeAttr("Text") != lTargetNode.NodeAttr("Text"))
                            Program.Message(false, "Merging ParameterType {0}: Value {1} has different texts '{2}' and '{3}', just '{2}' is used", iMergeSource.NodeAttr("Name"), lSourceNode.NodeAttr("Value"), lTargetNode.NodeAttr("Text"), lSourceNode.NodeAttr("Text"));
                        lFound = true;
                        break;
                    }
                }
                if (!lFound) lEnums.Add(lSourceNode);
            }

            // now we know, which source enums are not part of the target,  we merge them into the target
            foreach (XmlNode lChild in lEnums)
            {
                XmlNode lImportNode = lTargetChild.OwnerDocument.ImportNode(lChild.Clone(), true);
                lTargetChild.AppendChild(lImportNode);
            }
            return true;
        }

        private void MergeParameterTypes()
        {
            List<XmlNode> lMergedList = new();
            Dictionary<string, XmlNode> lFoundParameterTypes = new();
            // before we start with template processing, we calculate all Parameter relevant info
            XmlNode lParameterTypes = mDocument.SelectSingleNode("//ApplicationProgram/Static/ParameterTypes");
            if (lParameterTypes != null)
            {
                foreach (XmlNode lChild in lParameterTypes.ChildNodes)
                    if (lChild.NodeType == XmlNodeType.Element)
                    {
                        string lParameterTypeId = lChild.SubId("Id", "_PT-");
                        if (lParameterTypeId == "") continue;
                        if (lFoundParameterTypes.ContainsKey(lParameterTypeId))
                        {
                            // we try to merge parameter types 
                            bool lMerged = MergeParameterTypes(lFoundParameterTypes[lParameterTypeId], lChild);
                            if (lMerged) lMergedList.Add(lChild);
                        }
                        else
                        {
                            // Speed: we don't add the full type node, just the type definition itself
                            XmlNode lTypeChild = lChild.FirstChild;
                            while (lTypeChild != null && lTypeChild.NodeType == XmlNodeType.Comment) lTypeChild = lTypeChild.NextSibling;
                            lFoundParameterTypes.Add(lParameterTypeId, lTypeChild);
                        }
                    }
                // we remove all merged parameter types from the document
                // this is necessary, because the parameter types are not allowed to be duplicated
                // has to be done after the loop, otherwise we get an exception
                if (lMergedList.Count > 0)
                    foreach (XmlNode lChild in lMergedList)
                        lChild.ParentNode.RemoveChild(lChild);
            }
            mParameterTypesFetched = true;
        }


        private void FetchParameterTypes()
        {
            if (!mParameterTypesFetched)
            {
                // before we start with template processing, we calculate all Parameter relevant info
                XmlNode lParameterTypes = mDocument.SelectSingleNode("//ApplicationProgram/Static/ParameterTypes");
                if (lParameterTypes != null)
                {
                    foreach (XmlNode lChild in lParameterTypes.ChildNodes)
                        if (lChild.NodeType == XmlNodeType.Element)
                        {
                            string lParameterTypeId = lChild.SubId("Id", "_PT-");
                            if (lParameterTypeId == "") continue;
                            if (!sParameterTypes.ContainsKey(lParameterTypeId))
                            {
                                // Speed: we don't add the full type node, just the type definition itself
                                XmlNode lTypeChild = lChild.FirstChild;
                                while (lTypeChild != null && lTypeChild.NodeType == XmlNodeType.Comment) lTypeChild = lTypeChild.NextSibling;
                                sParameterTypes.Add(lParameterTypeId, lTypeChild);
                            }
                        }
                }
                mParameterTypesFetched = true;
            }

        }

       
        public static XmlNode ParameterType(string iId, bool iError = true)
        {
            string lId = "_PT-";
            if (iId.Contains(lId)) lId = iId;
            lId = lId.Split("_PT-")[1];
            if (sParameterTypes.TryGetValue(lId, out XmlNode value))
                return value;
            else if (iError)
                Program.Message(true, "ParameterType {0} was not declared, before it was used. Usually the declaration is missing or the include order of your used modules is wrong!", iId);
            return null;
        }

        public static int GetIdOfProjectNamespace(XmlDocument iDocument)
        {
            string lProject = iDocument.DocumentElement.NodeAttr("oldxmlns");
            lProject = lProject.Replace("http://knx.org/xml/project/", "");
            int.TryParse(lProject, out int lResult);
            return lResult;
        }

        private bool mSingletonDefinesAdded = false;

        public string HeaderGenerated
        {
            get
            {
                if (!mSingletonDefinesAdded)
                {
                    mHeaderGenerated.Insert(0, ExtendedEtsSupport.GeneratedHeaderAddon);
                    mHeaderGenerated.Insert(0, @"
#define paramDelay(time) (uint32_t)( \
            (time & 0xC000) == 0xC000 ? (time & 0x3FFF) * 100 : \
            (time & 0xC000) == 0x0000 ? (time & 0x3FFF) * 1000 : \
            (time & 0xC000) == 0x4000 ? (time & 0x3FFF) * 60000 : \
            (time & 0xC000) == 0x8000 ? ((time & 0x3FFF) > 1000 ? 3600000000U : \
                                         (time & 0x3FFF) * 3600000U ) : 0 )
                                             
");
                    mHeaderGenerated.Insert(0, "#pragma once\n\n");
                    mSingletonDefinesAdded = true;
                }

                // add konstant suffix
                mHeaderGenerated.AppendLine("#ifdef MAIN_FirmwareRevision");              
                mHeaderGenerated.AppendLine("#ifndef FIRMWARE_REVISION");              
                mHeaderGenerated.AppendLine("#define FIRMWARE_REVISION MAIN_FirmwareRevision");              
                mHeaderGenerated.AppendLine("#endif");              
                mHeaderGenerated.AppendLine("#endif");              
                mHeaderGenerated.AppendLine("#ifdef MAIN_FirmwareName");              
                mHeaderGenerated.AppendLine("#ifndef FIRMWARE_NAME");              
                mHeaderGenerated.AppendLine("#define FIRMWARE_NAME MAIN_FirmwareName");              
                mHeaderGenerated.AppendLine("#endif");              
                mHeaderGenerated.AppendLine("#endif");              
                return mHeaderGenerated.ToString();
            }
        }

        private static void GetMinVersions(XmlNode iTargetNode, XmlNamespaceManager iNsmgr) {
            XmlNodeList lMinVersionNodes = iTargetNode.SelectNodes("//oknxp:minOpenKNXproducerVersion | //oknxp:minModuleVersion", iNsmgr);
            MinVersionNodes.AddRange(lMinVersionNodes.Cast<XmlNode>());
        }

        public static ProcessInclude Factory(string iXmlFileName, string iHeaderPrefixName)
        {
            ProcessInclude lInclude = null;
            string lXmlFileName = Path.GetFileName(iXmlFileName);
            if (gIncludes.ContainsKey(lXmlFileName))
            {
                lInclude = gIncludes[lXmlFileName];
            }
            else
            {
                Console.WriteLine("Processing include {0}", iXmlFileName);
                lInclude = new ProcessInclude(iXmlFileName, iHeaderPrefixName);
                gIncludes.Add(lXmlFileName, lInclude);
            }
            return lInclude;
        }

        private ProcessInclude(string iXmlFileName, string iHeaderPrefixName)
        {
            mXmlFileName = iXmlFileName;
            mBaggagesName = Path.GetFileName(iXmlFileName).Replace(".xml", ".baggages");
            if (iHeaderPrefixName != "" && !iHeaderPrefixName.EndsWith('_')) iHeaderPrefixName += "_";
            mHeaderPrefixName = iHeaderPrefixName;
        }

        public XmlNodeList SelectNodes(string iXPath)
        {
            return mDocument.SelectNodes(iXPath, nsmgr);
        }

        public XmlNode SelectSingleNode(string iXPath)
        {
            return mDocument.SelectSingleNode(iXPath, nsmgr);
        }


        static string CalculateId(int iApplicationNumber, int iApplicationVersion)
        {
            return string.Format("-{0:X4}-{1:X2}-0000", iApplicationNumber, iApplicationVersion);
        }

        public XmlDocument GetDocument()
        {
            return mDocument;
        }

        public void ResetXsd()
        {
            XmlNode lXmlModel = mDocument.FirstChild?.NextSibling;
            // the following if has to be very specific, because an assignment to InnerText of an XmlElement might delete all inner tags!!! 
            if (lXmlModel != null && lXmlModel.NodeType == XmlNodeType.ProcessingInstruction && lXmlModel.InnerText.Contains("-editor.xsd"))
                lXmlModel.InnerText = lXmlModel.InnerText.Replace("-editor.xsd", ".xsd");
        }

        public void DocumentDebugOutput()
        {
            mDocument.Save(Path.ChangeExtension(mXmlFileName, "out.xml"));
        }

        public void SetToolAndVersion()
        {
            mDocument.DocumentElement.RemoveAttribute("CreatedBy");
            mDocument.DocumentElement.SetAttribute("CreatedBy", typeof(Program).Assembly.GetName().Name);
            mDocument.DocumentElement.RemoveAttribute("ToolVersion");
            // alternative version in case ETS does not accept our tool versions anymore
            // System.Diagnostics.FileVersionInfo info = FileVersionInfo.GetVersionInfo(Path.Combine(iETSPath, "Knx.Ets.XmlSigning.dll"));
            // toolVersion = $"{info.FileVersion}.{info.FilePrivatePart}";
            mDocument.DocumentElement.SetAttribute("ToolVersion", typeof(Program).Assembly.GetName().Version.ToString());
        }

        public void SetNamespace()
        {
            // we restore the original namespace, if necessary
            if (mDocument.DocumentElement.GetAttribute("xmlns") == "")
            {
                string lXmlns = mDocument.DocumentElement.GetAttribute("oldxmlns");
                if (lXmlns != "")
                {
                    mDocument.DocumentElement.SetAttribute("xmlns", lXmlns);
                    mDocument.DocumentElement.RemoveAttribute("oldxmlns");
                }
            }
        }

        public bool Expand()
        {
            // here we recursively process all includes and all channel repetitions
            LoadAdvanced(mXmlFileName);
            // we use here an empty DefineContent, just for startup
            ExportHeader(DefineContent.Empty, mHeaderPrefixName, this);
            ProcessModule.ExportHeaderParameterAll(this, mHeaderGenerated);
            // add all type definitions 
            mHeaderGenerated.AppendLine("");
            mHeaderGenerated.AppendLine("// enumeration types");
            mHeaderGenerated.AppendLine(GenerateHeaderTypes.GetHeaderTypes(mDocument));
            mHeaderGenerated.AppendLine("");
            // finally we do all processing necessary for the whole (resolved) document
            // mDocument.Save("TemplateApplication.expanded.xml");
            bool lWithVersions = ProcessFinish(mDocument);
            // DocumentDebugOutput();
            return lWithVersions;
        }

        private static int ChannelCalculationHelper(int iChannel, string iExpression)
        {
            char lOperator = iExpression[0];
            if (int.TryParse(iExpression[1..], out int lOperand))
                switch (lOperator)
                {
                    case '*':
                        iChannel *= lOperand;
                        break;
                    case '-':
                        iChannel -= lOperand;
                        break;
                    default:
                        iChannel += lOperand;
                        break;
                }
            return iChannel;
        }
        static string ReplaceChannelTemplate(string iValue, int iChannel)
        {
            string lResult = iValue;
            bool lReplaced = false;
            Regex lChannelNumberRegex = FastRegex.ChannelNumberPattern();
            Regex lChannelLetterRegex = FastRegex.ChannelLetterPattern();
            Match lMatch;
            // support multiple occurrences 
            if (iValue.Contains('%'))
            {
                do
                {
                    lMatch = lChannelNumberRegex.Match(lResult);
                    lReplaced = false;
                    if (lMatch.Captures.Count > 0)
                    {
                        int lLen = lMatch.Groups[1].Value.Length;
                        string lFormat = string.Format("D{0}", lLen);
                        // each occurrence is calculated from the original channel number
                        int lChannel = iChannel;
                        for (int lGroup = 2; lGroup < lMatch.Groups.Count; lGroup++)
                            if (lMatch.Groups[lGroup].Success)
                                lChannel = ChannelCalculationHelper(lChannel, lMatch.Groups[lGroup].Value);
                        lResult = lResult.Replace(lMatch.Value, lChannel.ToString(lFormat));
                        lReplaced = true;
                    }
                } while (lReplaced);
                do
                {
                    lMatch = lChannelLetterRegex.Match(lResult);
                    lReplaced = false;
                    if (lMatch.Captures.Count > 0)
                    {
                        int lLen = lMatch.Groups[1].Value.Length;
                        string channelName = "";
                        int temp_Channel = iChannel - 1;
                        for (int i = 0; i < lLen; i++)
                        {
                            if (temp_Channel >= 0) channelName = Convert.ToChar((temp_Channel) % 26 + 65) + channelName;
                            temp_Channel /= 26;
                            temp_Channel--;
                        }
                        lResult = lResult.Replace(lMatch.Value, channelName);
                        lReplaced = true;
                    }
                } while (lReplaced);
            }
            return lResult;
        }

        static void ReplaceKoTemplateFinal(XmlNode iTargetNode)
        {
            Regex lRegex = FastRegex.KoTemplateFinal();
            foreach (XmlAttribute lNode in iTargetNode.AttributesWith("%!K"))
            {
                string lValue = lNode.Value;
                Match lMatch = lRegex.Match(lValue);
                if (lMatch.Captures.Count > 0)
                {
                    string lPrefix = lMatch.Groups[3].Value;
                    DefineContent lDefine = DefineContent.GetDefineContent(lPrefix);
                    if (lDefine != null)
                    {
                        int lBlockSize = lDefine.KoBlockSize;
                        int lOffset = lDefine.KoOffset;
                        _ = int.TryParse(lMatch.Groups[2].Value, out int lChannel);
                        if (int.TryParse(lMatch.Groups[1].Value, out int lShift))
                        {
                            int lKoNumber = (lChannel - 1) * lBlockSize + lOffset + lShift;
                            // we replace just in case it is numeric, otherwise an error message will appear during final document check                        
                            lNode.Value = lValue.Replace(lMatch.Value, lKoNumber.ToString());
                            // remember the max replaced number
                            sMaxKoNumber = (lKoNumber > sMaxKoNumber) ? lKoNumber : sMaxKoNumber;
                        }
                    }
                }

            }
        }

        static string ReplaceKoTemplate(DefineContent iDefine, string iValue, int iChannel, ProcessInclude iInclude, bool iIsName, XmlAttribute iAttr = null)
        {
            string lResult = iValue;
            int lBlockSize = 0;
            int lOffset = 0;
            if (iDefine.IsTemplate)
            {
                if (iValue.Contains("%K"))
                {
                    if (iInclude != null)
                    {
                        lBlockSize = iInclude.mKoBlockSize;
                        lOffset = iInclude.KoOffset;
                    }
                    // too slow!!!
                    // MatchCollection lMatches = Regex.Matches(iValue, @"%K(\d{1,3})%");
                    Regex lRegex = FastRegex.KoTemplate();
                    Match lMatch = lRegex.Match(iValue);
                    if (lMatch.Captures.Count > 0)
                    {
                        if (iInclude != null && !iInclude.mHeaderKoBlockGenerated)
                        {
                            lResult = iValue.Replace(lMatch.Value, string.Format("%!K{0}!C{1:D04}!{2}!%", lMatch.Groups[1].Value, iChannel, iDefine.prefix));
                        }
                        else if (int.TryParse(lMatch.Groups[1].Value, out int lShift))
                        {
                            int lKoNumber = (iChannel - 1) * lBlockSize + lOffset + lShift;
                            // we replace just in case it is numeric, otherwise an error message will appear during final document check                        
                            lResult = iValue.Replace(lMatch.Value, lKoNumber.ToString());
                            // remember the max replaced number
                            sMaxKoNumber = (lKoNumber > sMaxKoNumber) ? lKoNumber : sMaxKoNumber;
                            // we want to replace all occurrences, but a match collection is to slow, so we call recursively just if 
                            // a replacement happened 
                            lResult = ReplaceKoTemplate(iDefine, lResult, iChannel, iInclude, iIsName, iAttr);
                        }
                    }
                }
            }
            else if (iIsName)
            {
                // iChannel is in this case KoSingleOffset
                if (int.TryParse(iValue, out int lValue))
                {
                    // we replace just in case it is numeric, otherwise an error message will appear during final document check
                    lResult = (lValue + iDefine.KoSingleOffset).ToString();
                }
            }
            return lResult;
        }

        static void ProcessAttribute(DefineContent iDefine, int iChannel, XmlAttribute iAttr, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            // we have to mark ParameterBlock and ParameterSeparator for renumber processing
            string lValue = iAttr.Value;
            if ((lValue.Contains("%T%") || lValue.Contains("%TT%")))
            {
                string lModuleType = iInclude.ModuleType.ToString();
                if (lValue.Contains("%TT%"))
                {
                    if (lModuleType.Length == 2)
                        lValue = lValue.Replace("%TT%", lModuleType);
                    else if (lModuleType.Length == 1)
                        lValue = lValue.Replace("%TT%", lModuleType + "0");
                }
                else if (lModuleType.Length == 1)
                    lValue = lValue.Replace("%T%", lModuleType);
            }
            lValue = ReplaceChannelTemplate(lValue, iChannel);
            lValue = ReplaceKoTemplate(iDefine, lValue, iChannel, iInclude, iAttr.Name == "Number", iAttr);
            if (iAttr.Name == "Name" && iAttr.OwnerElement.Name != "ParameterType" && iTargetNode.Name != "Argument" && !iInclude.IsInnerInclude)
                if (!lValue.StartsWith(iInclude.mHeaderPrefixName, StringComparison.Ordinal))
                    lValue = iInclude.mHeaderPrefixName + lValue;
            iAttr.Value = lValue;
        }

        static void ProcessAttributes(DefineContent iDefine, int iChannel, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            foreach (XmlAttribute lAttr in iTargetNode.Attributes)
            {
                ProcessAttribute(iDefine, iChannel, lAttr, iTargetNode, iInclude);
            }
        }

        static void ProcessHelpContext(DefineContent iDefine, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            List<XmlAttribute> lHelpContexts = iTargetNode.AttributesWith("%DOC%").FindAll(lAttribute => lAttribute is { Name: "HelpContext", Value: "%DOC%", OwnerElement.Name: "ParameterRefRef" });
            if (lHelpContexts.Count == 0) return;
            XmlNodeList lParameters = iTargetNode.SelectNodes(@"//Parameter[@Id]");
            Dictionary<string, XmlNode> lParameterLookup = new();
            // create lookup first (performance optimization)
            foreach (XmlNode lNode in lParameters)
            {
                string lId = lNode.NodeAttr("Id");
                if (!lParameterLookup.ContainsKey(lId))
                    lParameterLookup.Add(lId, lNode);
            }
            foreach (XmlAttribute lHelpContext in lHelpContexts)
            {
                string lId = lHelpContext.OwnerElement.NodeAttr("RefId").Split("_R-")[0];
                if (lParameterLookup.TryGetValue(lId, out XmlNode lParameter))
                    lHelpContext.Value = ParseDocumentation.GetChapterId(lParameter.NodeAttr("Text"), iDefine.prefixDoc);
            }
        }

        static void ProcessParameter(DefineContent iDefine, int iChannel, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            // ensure property parameters are correctly replaced
            XmlNode lProperty = iTargetNode["Property"];
            if (lProperty != null)
            {
                ProcessAttributes(iDefine, iChannel, lProperty, iInclude);
            }
            //calculate new offset
            XmlNode lMemory = iTargetNode["Memory"];
            if (lMemory != null)
            {
                XmlNode lAttr = lMemory.Attributes.GetNamedItem("Offset");
                int lOffset = lMemory.NumberAttr("Offset"); // reports also a missing offset
                if (lAttr == null) return;
                if (iInclude.ChannelCount > (AbsoluteSingleParameters ? 1 : 0))
                    lOffset += iInclude.ParameterBlockOffset + (iChannel - 1) * iInclude.ParameterBlockSize;
                lAttr.Value = lOffset.ToString();
            }
        }

        static void ProcessUnion(DefineContent iDefine, int iChannel, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            //calculate new offset
            ProcessParameter(iDefine, iChannel, iTargetNode, iInclude);
            XmlNodeList lChildren = iTargetNode.ChildNodes;
            foreach (XmlNode lChild in lChildren)
            {
                if (lChild.Name == "Parameter")
                    ProcessAttributes(iDefine, iChannel, lChild, iInclude);
            }
        }

        static void ProcessChannel(DefineContent iDefine, int iChannel, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            //attributes of the node
            if (iTargetNode.Attributes != null)
            {
                ProcessAttributes(iDefine, iChannel, iTargetNode, iInclude);
            }

            if (iTargetNode.Name == "ModuleDef")
                ProcessModule.ProcessModuleFactory(iDefine, iChannel, iTargetNode, iInclude);

            if (iTargetNode.Name == "Module")
                ProcessModule.ProcessModuleInstance(iDefine, iChannel, iTargetNode, iInclude);

            //Print individual children of the node, gets only direct children of the node
            XmlNodeList lChildren = iTargetNode.ChildNodes;
            foreach (XmlNode lChild in lChildren)
            {
                ProcessChannel(iDefine, iChannel, lChild, iInclude);
            }
        }

        void ProcessBaggage(DefineContent iDefine, int iChannel, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            // Baggage-node
            XmlNode lBaggageIdAttr = iTargetNode.Attributes.GetNamedItem("Id");
            if (lBaggageIdAttr != null)
            {
                // we have a real Baggage definition, not just an extension reference
                // we copy all baggage files to our working dir
                string lBaggageId = lBaggageIdAttr.Value;
                XmlNode lFileNameAttr = iTargetNode.Attributes.GetNamedItem("Name");
                string lFileName = lFileNameAttr.Value;
                XmlNode lPathAttr = iTargetNode.Attributes.GetNamedItem("TargetPath");
                string lTargetPath = lPathAttr.Value;
                string lSourceDirName = "";
                if (lFileName.StartsWith("..\\", StringComparison.Ordinal))
                    lSourceDirName = iInclude.mCurrentDir;
                else
                    lSourceDirName = Path.Combine(iInclude.mCurrentDir, "Baggages", lTargetPath);
                string lTargetDirRoot = Path.Combine(mCurrentDir, mBaggagesName);
                lPathAttr.Value = Path.Combine(BaggagesBaseDir, lTargetPath);
                // on MacOS/Linux we have to replace the path separator
                lPathAttr.Value = lPathAttr.Value.Replace("/", "\\");
                if (lBaggageId.StartsWith("%FILE-HELP", StringComparison.Ordinal) || lBaggageId.StartsWith("%FILE-ICONS", StringComparison.Ordinal))
                {
                    // context sensitive help and icons have to be merged
                    // we expect a directory, even if the file notation says ".zip"
                    lFileName = lFileName.Replace(".zip", "");
                    // for ETS, we need a zip and ensure, that it is generated
                    lFileNameAttr.Value = lFileName + ".zip";
                    // the path has to go to the specific application folder of the root application
                    if (mCurrentDir == iInclude.mCurrentDir)
                    {
                        if (!mBaggageTargetZipDirName.ContainsKey(lBaggageId))
                        {
                            mBaggageTargetZipDirName.Add(lBaggageId, lFileName);
                        }
                    }
                    // now we copy all files to target
                    lSourceDirName = Path.Combine(lSourceDirName, lFileName);
                    if (Directory.Exists(lSourceDirName))
                    {
                        if (!mBaggageTargetZipDirName.ContainsKey(lBaggageId))
                        {
                            // this is the case where an include provides a .zip-File, but the application doesn't.
                            // i.e. logic has an Icons.zip, but vpm has not. We generate an according file name
                            mBaggageTargetZipDirName.Add(lBaggageId, lFileName);
                        }
                        var lSourceDir = new DirectoryInfo(lSourceDirName);
                        lSourceDir.DeepCopy(Path.Combine(lTargetDirRoot, BaggagesBaseDir, mBaggageTargetZipDirName[lBaggageId]));
                    }
                }
                else
                {
                    // we copy single files without any merge process
                    string lSourceFileName = Path.Combine(lSourceDirName, lFileName);
                    string lTargetDirName = Path.Combine(lTargetDirRoot, BaggagesBaseDir, lTargetPath);
                    string lTargetFileName = Path.Combine(lTargetDirName, Path.GetFileName(lFileName));
                    if (File.Exists(lSourceFileName))
                    {
                        Directory.CreateDirectory(lTargetDirName);
                        File.Copy(lSourceFileName, lTargetFileName, true);
                        File.SetLastWriteTimeUtc(lTargetFileName, DateTime.Now);
                        lFileNameAttr.Value = Path.GetFileName(lFileName);
                    }
                }
            }
        }

        void ProcessTemplate(DefineContent iDefine, int iChannel, XmlNode iTargetNode, ProcessInclude iInclude)
        {
            if (iTargetNode.Name == "Baggage")
            {
                ProcessBaggage(iDefine, iChannel, iTargetNode, iInclude);
            }
            else
            {
                ProcessAttributes(iDefine, iChannel, iTargetNode, iInclude);
                if (iTargetNode.Name == "Parameter")
                {
                    ProcessParameter(iDefine, iChannel, iTargetNode, iInclude);
                }
                else
                if (iTargetNode.Name == "Union")
                {
                    ProcessUnion(iDefine, iChannel, iTargetNode, iInclude);
                }
                else
                if ("ParameterType,Channel,ChannelIndependentBlock,ParameterBlock,choose,ParameterCalculations,ParameterValidations,ModuleDef".Contains(iTargetNode.Name))
                {
                    ProcessChannel(iDefine, iChannel, iTargetNode, iInclude);
                }
            }
        }

        static void ReplaceStrings(List<XmlAttribute> iAttributes, string iSourceText, string iTargetText)
        {
            foreach (XmlAttribute lAttribute in iAttributes)
            {
                if (!lAttribute.Value.Contains(iSourceText)) continue;
                XmlNode lNode = lAttribute.OwnerElement;
                XmlNode lComment = lNode.OwnerDocument.CreateComment("Replaced " + iSourceText + " by '" + iTargetText + "'");
                lNode.ParentNode.InsertBefore(lComment, lNode);
                lAttribute.Value = lAttribute.Value.Replace(iSourceText, iTargetText);
            }
        }

        bool ProcessFinish(XmlNode iTargetNode)
        {
            Console.WriteLine("Processing merged file...");
            ProcessConfig(iTargetNode);
            MergeParameterTypes();
            ReplaceKoTemplateFinal(iTargetNode);
            // ensure, that we found maxKoNumber
            XmlNodeList lKoNumbers = iTargetNode.SelectNodes("//ComObject/@Number");
            foreach (XmlAttribute lKoNumber in lKoNumbers)
                if (int.TryParse(lKoNumber.Value, out int lKoValue))
                    sMaxKoNumber = (lKoValue > sMaxKoNumber) ? lKoValue : sMaxKoNumber;
            bool lWithVersions = false;
            XmlNode lApplicationProgramNode = iTargetNode.RequiredNode(cApplicationProgramPath);
            // evaluate oknxp:version, if available
            XmlNode lMcVersionNode = iTargetNode.SelectSingleNode("//oknxp:version", nsmgr);
            string lInlineData = "";
            string lVersionMessage = "";
            string lVersionInfoProducer = "";
            StringBuilder lVersionInformation = new StringBuilder();
            if (lMcVersionNode != null)
            {
                // found oknxp:version, we apply its attributes to knxprod-xml
                int lOpenKnxId = 175;
                string lValue = lMcVersionNode.RequiredAttr("OpenKnxId").Value;
                lValue = lValue.Replace("0x", "");
                if (!int.TryParse(lValue, System.Globalization.NumberStyles.HexNumber, CultureInfo.InvariantCulture, out lOpenKnxId))
                    Program.Message(true, "OpenKnxId could not be parsed, given value was {0}", lMcVersionNode.RequiredAttr("OpenKnxId").Value);
                int lAppNumber = 0;
                if (!int.TryParse(lMcVersionNode.RequiredAttr("ApplicationNumber").Value, out lAppNumber))
                    Program.Message(true, "ApplicationNumber could not be parsed, given value was {0}", lMcVersionNode.RequiredAttr("ApplicationNumber").Value);
                int lCalcAppNumber = lAppNumber + (lOpenKnxId << 8);
                lApplicationProgramNode.RequiredAttr("ApplicationNumber").Value = lCalcAppNumber.ToString();
                int lAppVersion = 1;
                if (!int.TryParse(lMcVersionNode.RequiredAttr("ApplicationVersion").Value, out lAppVersion))
                    Program.Message(true, "ApplicationVersion could not be parsed, given value was {0}", lMcVersionNode.RequiredAttr("ApplicationVersion").Value);
                lApplicationProgramNode.RequiredAttr("ApplicationVersion").Value = lAppVersion.ToString();
                string lReplVersions = lMcVersionNode.RequiredAttr("ReplacesVersions").Value;
                if (lReplVersions == "") lReplVersions = "0";
                lApplicationProgramNode.RequiredAttr("ReplacesVersions").Value = lReplVersions;
                int lAppRevision = 0;
                if (!int.TryParse(lMcVersionNode.RequiredAttr("ApplicationRevision").Value, out lAppRevision))
                    Program.Message(true, "ApplicationRevision could not be parsed, given value was {0}", lMcVersionNode.RequiredAttr("ApplicationRevision").Value);
                int lFirmwareRevision = -1;
                if (!int.TryParse(lMcVersionNode.NodeAttr("FirmwareRevision", "-1"), out lFirmwareRevision))
                    Program.Message(true, "FirmwareRevision could not be parsed, given value was {0}", lMcVersionNode.Attributes.GetNamedItem("FirmwareRevision").Value);
                // now we calculate according versioning verification string
                int lDerivedVersion = lAppVersion - lAppRevision;
                lInlineData = string.Format("0000{0:X4}{1:X2}00", lCalcAppNumber, lDerivedVersion);
                lVersionInfoProducer = string.Format("00FA{0:X4}{1:X2}", lCalcAppNumber, lDerivedVersion);
                lVersionMessage = string.Format("{0}.{1}", (lDerivedVersion >> 4), (lDerivedVersion & 0x0F));
                // we create a comment from version node
                string lVersion = " " + string.Join(" ", lMcVersionNode.OuterXml.Split().Skip(1).SkipLast(2)) + " ";
                XmlNode lVersionComment = ((XmlDocument)iTargetNode).CreateComment(lVersion);
                lMcVersionNode.ParentNode.ReplaceChild(lVersionComment, lMcVersionNode);
                lWithVersions = true; // we have to deal with versions
                // finally, we make some version info available in header file
                lVersionInformation.AppendFormat("#define MAIN_OpenKnxId 0x{0:X2}", lOpenKnxId);
                lVersionInformation.AppendLine();
                lVersionInformation.AppendFormat("#define MAIN_ApplicationNumber {0}", lAppNumber);
                lVersionInformation.AppendLine();
                lVersionInformation.AppendFormat("#define MAIN_ApplicationVersion {0}", lAppVersion - lAppRevision);
                lVersionInformation.AppendLine();
                if (lFirmwareRevision >= 0)
                {
                    lVersionInformation.AppendFormat("#define MAIN_FirmwareRevision {0}", lFirmwareRevision);
                    lVersionInformation.AppendLine();
                }
                lVersionInformation.AppendFormat("#define MAIN_ApplicationEncoding {0}", """iso-8859-15""");
                lVersionInformation.AppendLine();
            }
            // change all Id-Attributes / renumber ParameterSeparator and ParameterBlock
            string lApplicationId = lApplicationProgramNode.ApplicationId();
            int lApplicationNumber = -1;
            bool lIsInt = int.TryParse(lApplicationProgramNode.RequiredAttr("ApplicationNumber").Value, out lApplicationNumber);
            int lApplicationVersion = -1;
            lIsInt = int.TryParse(lApplicationProgramNode.RequiredAttr("ApplicationVersion").Value, out lApplicationVersion);
            XmlNode lReplacesVersionsAttribute = lApplicationProgramNode.Attributes.GetNamedItem("ReplacesVersions");
            string lOldId = lApplicationId;//.Replace("M-00FA_A", ""); // CalculateId(1, 1);
            if (lOldId.StartsWith("M-", StringComparison.Ordinal) && lOldId.Length > 8) lOldId = lOldId.Substring(8);
            string lNewId = CalculateId(lApplicationNumber, lApplicationVersion);
            if (lOldId == "%AID%") lNewId = "M-00FA_A" + lNewId;

            // support ModuleCopy
            ExtendedEtsSupport.AddEtsExtensions(this, lApplicationVersion, lApplicationNumber);
            // now all parameters have their final name, type and default
            HardwareParameters.Collect(this);
            // has to be done before Ids are replaced and numbered
            HardwareGenerator.Generate(this);

            int lParameterSeparatorCount = 1;
            int lParameterBlockCount = 1;
            // Baggages handling
            PreprocessBaggages(iTargetNode);
            ReplaceBaggages(iTargetNode);
            ReplaceExtensions(iTargetNode);
            List<XmlAttribute> lAttrs = iTargetNode.AttributesWith("%AID%");
            if (lAttrs.Count == 0)
                lAttrs = [.. iTargetNode.SelectNodes("//*/@*[string-length() > '13']").Cast<XmlAttribute>()];
            foreach (XmlAttribute lAttr in lAttrs)
            {
                if (lAttr.Value != null)
                {
                    lAttr.Value = lAttr.Value.Replace(lOldId, lNewId);
                    if (ProcessInclude.Renumber)
                    {
                        // ParameterSeparator is renumbered
                        if (lAttr.Value.Contains("_PS-"))
                        {
                            lAttr.Value = string.Format("{0}-{1}", lAttr.Value.Substring(0, lAttr.Value.LastIndexOf('-')), lParameterSeparatorCount);
                            lParameterSeparatorCount += 1;
                        }
                        // ParameterBlock is renumbered
                        if (lAttr.Value.Contains("_PB-"))
                        {
                            lParameterBlockCount = RenumberParameterBlock(lParameterBlockCount, lAttr);
                        }
                    }
                }
            }
            // move OAM-specific definitions to visible channel (common)
            XmlNodeList lMoveToCommon = mDocument.SelectNodes("//ParameterBlock[@oknxp:moveToCommon='true']", nsmgr);
            if (lMoveToCommon != null && lMoveToCommon.Count > 0)
            {
                XmlNode lCommonChannel = mDocument.SelectSingleNode("//Dynamic/Channel[@Number='BASE']");
                foreach (XmlNode lBlock in lMoveToCommon)
                {
                    if (lBlock.ParentNode.ChildNodes.Count == 1)
                    {
                        // just remove the whole channel, if this was the only block
                        lBlock.ParentNode.ParentNode.RemoveChild(lBlock.ParentNode);
                    }
                    lBlock.ParentNode.RemoveChild(lBlock);
                    var lAttribute = lBlock.SelectSingleNode("@oknxp:moveToCommon", nsmgr);
                    lBlock.Attributes.RemoveNamedItem(lAttribute.Name);
                    lCommonChannel.InsertAfter(lBlock, null);
                }
            }

            // remove empty elements (without attributes and without children)
            XmlNodeList lEmptyElements = iTargetNode.SelectNodes("//*[not(node()) and not(@*)]");
            foreach (XmlNode lEmptyElement in lEmptyElements)
                lEmptyElement.ParentNode.RemoveChild(lEmptyElement);
            // process Enumeration-IDs (%ENID%)
            XmlNodeList lEnumerations = iTargetNode.SelectNodes("//ParameterType//*[@Id='%ENID%']");
            foreach (XmlNode lEnumeration in lEnumerations)
            {
                XmlNode lIdNode = lEnumeration.Attributes.GetNamedItem("Id");
                XmlNode lParameterType = lEnumeration.ParentNode.ParentNode;
                lIdNode.Value = lParameterType.NodeAttr("Id") + "_EN-" + lEnumeration.NodeAttr("Value");
            }
            Console.WriteLine("- ApplicationNumber: {0:X4} ({0}), ApplicationVersion: {1}, old ID is: {3}, new (calculated) ID is: {2}", lApplicationNumber, lApplicationVersion, lNewId, lOldId);
            if (lInlineData != "") Console.WriteLine("- Calculated InlineData for Versioning: {0}", lInlineData);
            // create registration entry
            XmlNode lHardwareNode = iTargetNode.RequiredNode("/KNX/ManufacturerData/Manufacturer/Hardware/Hardware");
            int lHardwareVersion = 1;
            int.TryParse(lHardwareNode.RequiredAttr("VersionNumber").Value, out lHardwareVersion);
            string lSerialNumber = lHardwareNode.RequiredAttr("SerialNumber").Value;
            XmlNode lRegistrationNumber = iTargetNode.SelectSingleNode("/KNX/ManufacturerData/Manufacturer/Hardware/Hardware/Hardware2Programs/Hardware2Program/RegistrationInfo/@RegistrationNumber");
            if (lRegistrationNumber == null)
            {
                Console.WriteLine("- Missing 'RegistrationVersion', no updates via 'ReplacesVersion' in ETS possible!");
            }
            else
            {
                lRegistrationNumber.Value = string.Format("0001/{0}{1}", lHardwareVersion, lApplicationVersion);
                Console.WriteLine("- RegistrationVersion is: {0}", lRegistrationNumber.Value);
            }
            // Add ReplacesVersions 
            if (lReplacesVersionsAttribute != null)
            {
                string lReplacesVersions = lReplacesVersionsAttribute.Value;
                Console.WriteLine("- ReplacesVersions entry is: {0}", lReplacesVersions);
            }
            // set the right Size attributes
            string lSize = ParameterBlockSize.ToString();
            string lPartId = CalculateId(lApplicationNumber, lApplicationVersion);
            string lHardwareId = "M-00FA_H-%SerialNumberEncoded%-%HardwareVersionEncoded%";
            string lHardware2ProgramId = lHardwareId + "_HP" + lPartId;
            string lCatalogItemId = lHardware2ProgramId + "_CI-%OrderNumberEncoded%-1";
            string lProductId = lHardwareId + "_P-%OrderNumberEncoded%";

            string lHardwareVersionEncoded = Program.GetEncoded(lHardwareVersion.ToString());
            string lSerialNumberEncoded = Program.GetEncoded(lSerialNumber);
            XmlNode lOrderNumberAttribute = iTargetNode.RequiredNode("/KNX/ManufacturerData/Manufacturer/Hardware/Hardware/Products/Product/@OrderNumber");
            string lOrderNumberEncoded = Program.GetEncoded(lOrderNumberAttribute.Value);
            if (lMcVersionNode != null)
            {
                lVersionInformation.AppendFormat("#define MAIN_ParameterSize {0}", lSize);
                lVersionInformation.AppendLine();
                lVersionInformation.AppendFormat("#define MAIN_MaxKoNumber {0}", sMaxKoNumber);
                lVersionInformation.AppendLine();
                lVersionInformation.AppendFormat("#define MAIN_OrderNumber \"{0}\"", lOrderNumberAttribute.Value);
                lVersionInformation.AppendLine();
                mHeaderGenerated.Insert(0, lVersionInformation);

                // finally we add also FIRMWARE_NAME
                XmlNode lCatalogItemNode = iTargetNode.SelectSingleNode("/KNX/ManufacturerData/Manufacturer/Catalog/CatalogSection/CatalogItem");
                string lCatalogItemName = "";
                if (lCatalogItemNode != null)
                {
                    lCatalogItemName = lCatalogItemNode.NodeAttr("Name");
                }
                if (lCatalogItemName != "")
                {
                    lCatalogItemName = lCatalogItemName.Replace("OpenKNX: ", "");
                    lCatalogItemName = NormalizeString(lCatalogItemName);
                    StringBuilder lFirmwareName = new();
                    lFirmwareName.AppendFormat("#define MAIN_FirmwareName \"{0}\"", lCatalogItemName);
                    lFirmwareName.AppendLine();
                    mHeaderGenerated.Insert(0, lFirmwareName);
                }

            }
            var lNodes = iTargetNode.SelectNodes("/KNX/ManufacturerData/Manufacturer/*[self::Catalog or self::Hardware or self::Languages or self::ApplicationPrograms/ApplicationProgram/Static]/descendant::*/@*[contains(.,'%')]");
            foreach (XmlNode lNode in lNodes)
            {
                if (lNode.Value != null)
                {
                    string lValue = lNode.Value;
                    // these need to be replaced first
                    lValue = lValue.Replace("%CatalogItemId%", lCatalogItemId);
                    lValue = lValue.Replace("%ProductId%", lProductId);
                    lValue = lValue.Replace("%HardwareId%", lHardwareId);
                    lValue = lValue.Replace("%Hardware2ProgramId%", lHardware2ProgramId);
                    lValue = lValue.Replace("%MemorySize%", lSize);
                    // now we replace encoded values
                    lValue = lValue.Replace("%HardwareVersionEncoded%", lHardwareVersionEncoded);
                    lValue = lValue.Replace("%OrderNumberEncoded%", lOrderNumberEncoded);
                    lValue = lValue.Replace("%SerialNumberEncoded%", lSerialNumberEncoded);
                    lValue = lValue.Replace("%VersionCheck%", lInlineData);
                    lValue = lValue.Replace("%VersionInfoProducer%", lVersionInfoProducer);
                    lValue = lValue.Replace("%VersionMessage%", lVersionMessage);
                    // TODO: solve this in a more generic way
                    lValue = lValue.Replace("%MaxKoNumber%", sMaxKoNumber.ToString());
                    lValue = lValue.Replace("-%MaxKoNumber%", (-sMaxKoNumber).ToString());
                    lValue = lValue.Replace("%MaxKoNumber-1%", (sMaxKoNumber - 1).ToString());
                    lNode.Value = lValue;
                }
            }
            // Handle messages
            var lScripts = iTargetNode.SelectNodes("//ApplicationPrograms/ApplicationProgram/Static/Script");
            if (lScripts.Count == 1)
            {
                XmlNode lMessages = iTargetNode.SelectSingleNode("//ApplicationPrograms/ApplicationProgram/Static/Messages");
                if (lMessages != null)
                {
                    string lScript = lScripts[0].InnerText;
                    var lMatches = FastRegex.JavaScriptCalcMessageId().Matches(lScript);
                    if (lMatches.Count > 0)
                    {
                        foreach (Match lMatch in lMatches)
                        {
                            string lMessageId = FindMessageId(lMessages, lMatch.Groups[1].Value);
                            lScript = lScript.Replace(lMatch.Groups[0].Value, lMessageId);
                        }
                        lScripts[0].InnerText = lScript;
                    }
                }
            }
            return lWithVersions;
        }

        private static string FindMessageId(XmlNode iMessages, string iName)
        {
            string lId = "1";
            XmlNode lMessage = iMessages.SelectSingleNode($"Message[@Name='{iName}']");
            if (lMessage != null)
            {
                lId = lMessage.NodeAttr("Id");
                lId = lId[(lId.IndexOf("_M-", StringComparison.Ordinal)+3)..];
            }
            else
                Program.Message(true, $"JavaScript: calcMessage(\"{iName}\") does not refer an existing message");
            return lId;
        }

        static readonly Dictionary<string, string> sNormalizeChars = new() { { "Ä", "Ae" }, { "ä", "ae" }, { "Ö", "Oe" }, { "ö", "oe" }, { "Ü", "Ue" }, { "ü", "ue" }, { "ß", "ss" } };


        public static string NormalizeString(string iSource, string iForbiddenCharReplace = "-")
        {
            string lResult = iSource;

            // replace special characters
            foreach (var lEntry in sNormalizeChars)
                lResult = lResult.Replace(lEntry.Key, lEntry.Value);

            // get rid of forbidden characters
            foreach (char lChar in iSource)
                if (lChar < 32 || lChar > 126)
                    lResult = lResult.Replace(lChar.ToString(), iForbiddenCharReplace);

            // replace multiple dashes with single dashes
            lResult = FastRegex.DocChapterWhitespaces().Replace(lResult, "-");

            // get rid of whitespaces at start and end
            lResult = lResult.Trim(' ', '-');
            return lResult;
        }


        Dictionary<string, string> mBaggageId = new Dictionary<string, string>();
        private void PreprocessBaggages(XmlNode iTargetNode)
        {
            XmlNode lBaggages = iTargetNode.SelectSingleNode(@"//Baggages", nsmgr);
            bool lWithHelp = false;
            bool lWithIcons = false;
            string lPath = "";
            string lFileName = "";
            XmlNode lIdNode = null;

            bool HandleZipFile(string iZipPattern, ref bool eZipType)
            {
                if (lIdNode.Value.StartsWith(iZipPattern, StringComparison.Ordinal))
                {
                    if (eZipType)
                    {
                        // mark for removal
                        lIdNode.Value = "!!DELETE!!";
                        return true;
                    }
                    // the following happens just once
                    eZipType = true;
                    string lSourceDirName = Path.Combine(mCurrentDir, mBaggagesName, lPath, lFileName.Replace(".zip", ""));
                    string lTargetName = Path.Combine(mCurrentDir, mBaggagesName, lPath, lFileName);
                    // TODO: check if skip is ok
                    if (Directory.Exists(lSourceDirName))
                    {
                        System.IO.Compression.ZipFile.CreateFromDirectory(lSourceDirName, lTargetName);
                        // before we delete the underlying directories, we store some information
                        HashSet<string> lHashId = new();
                        var lFiles = Directory.EnumerateFiles(lSourceDirName);
                        foreach (var lFile in lFiles)
                        {
                            lHashId.Add(Path.GetFileNameWithoutExtension(lFile));
                        }
                        if (iZipPattern == "%FILE-HELP")
                        {
                            mBaggageHelpFileName = Path.Combine(lPath, lFileName);
                            mBaggageHelpId = lHashId;
                            ParseHelpFiles(lFiles);
                        }
                        else if (iZipPattern == "%FILE-ICONS")
                        {
                            mBaggageIconFileName = Path.Combine(lPath, lFileName);
                            mBaggageIconId = lHashId;
                        }
                        Directory.Delete(lSourceDirName, true);
                    }
                }
                return false;
            }

            if (lBaggages != null)
            {
                foreach (XmlNode lBaggage in lBaggages.ChildNodes)
                {
                    if (lBaggage.NodeType != XmlNodeType.Comment)
                    {
                        // We need to create according Id from Baggage filename
                        lPath = lBaggage.NodeAttr("TargetPath");
                        if (!System.OperatingSystem.IsWindows() && lPath.Contains("\\"))
                        {
                            // convert xml path back to OS specific path
                            lPath = lPath.Replace("\\", Path.DirectorySeparatorChar.ToString());
                            lPath = lPath.Replace(Path.AltDirectorySeparatorChar.ToString(), Path.DirectorySeparatorChar.ToString());
                        }
                        lFileName = lBaggage.NodeAttr("Name");
                        lIdNode = lBaggage.Attributes.GetNamedItem("Id");
                        if (HandleZipFile("%FILE-HELP", ref lWithHelp)) continue;
                        if (HandleZipFile("%FILE-ICONS", ref lWithIcons)) continue;

                        string lBaggageId = string.Format("M-00FA_BG-{0}-{1}", Program.GetEncoded(lPath), Program.GetEncoded(lFileName));
                        if (!mBaggageId.ContainsKey(lIdNode.Value))
                            mBaggageId.Add(lIdNode.Value, lBaggageId);
                        lIdNode.Value = lBaggageId;
                        DateTime lFileLastWrite = File.GetLastWriteTimeUtc(Path.Combine(mCurrentDir, mBaggagesName, lPath, lFileName));
                        string lIsoDateTime = lFileLastWrite.ToString("o", CultureInfo.InvariantCulture);
                        XmlNode lTimeInfo = lBaggage.SelectSingleNode("FileInfo/@TimeInfo", nsmgr);
                        if (lTimeInfo != null && lTimeInfo.Value == "%DATETIME%")
                            lTimeInfo.Value = lIsoDateTime;
                    }
                }
                // duplicate zip-baggages are deleted
                XmlNodeList lDeletes = lBaggages.SelectNodes(@"Baggage[@Id ='!!DELETE!!']", nsmgr);
                foreach (XmlNode lDelete in lDeletes)
                {
                    lDelete.ParentNode.RemoveChild(lDelete);
                }
            }
        }

        /// <summary>
        /// Check if any of provided help files contains foreign links, this is forbidden in ETS
        /// </summary>
        /// <param name="lFiles">List of files to check</param>
        private static void ParseHelpFiles(IEnumerable<string> lFiles)
        {
            if (lFiles != null)
            {
                Regex lLinkPattern = FastRegex.LinkPattern();
                foreach (var lFileName in lFiles)
                {
                    using var lFile = File.OpenText(lFileName);
                    string lContent = lFile.ReadToEnd();
                    Match lMatch = lLinkPattern.Match(lContent);
                    if (lMatch.Success)
                    {
                        string lName = Path.GetFileNameWithoutExtension(lFileName);
                        if (lMatch.Value.StartsWith("!"))
                            Program.Message(true, "Baggage file {0} contains a file link '{1}', this ist not allowed in ETS!", lName, lMatch.Value);
                        else
                            Program.Message(false, "Baggage file {0} contains a link '{1}', this will not work in ETS!", lName, lMatch.Value);
                    }
                }
            }
        }

        private void ReplaceBaggages(XmlNode iTargetNode)
        {
            int lProjectNamespace = GetIdOfProjectNamespace((XmlDocument)iTargetNode);
            foreach (XmlAttribute lRefId in iTargetNode.AttributesWith("%FILE-"))
            {
                if (!lRefId.Value.StartsWith("%FILE-", StringComparison.Ordinal)) continue;
                if (mBaggageId.TryGetValue(lRefId.Value, out string lBaggageId))
                    lRefId.Value = lBaggageId;
                if (lProjectNamespace == 14)
                {
                    if (lRefId.Name == "ContextHelpFile")
                        lRefId.Value = mBaggageHelpFileName;
                    else if (lRefId.Name == "IconFile")
                        lRefId.Value = mBaggageIconFileName;
                }
            }
        }

        private void ReplaceExtensions(XmlNode iTargetNode)
        {
            XmlNode lExtensions = iTargetNode.SelectSingleNode(@"//Extension", nsmgr);
            if (lExtensions != null)
            {
                lExtensions.RemoveAll();
                foreach (var lBaggageId in mBaggageId)
                {
                    XmlNode lBaggage = ((XmlDocument)iTargetNode).CreateElement("Baggage");
                    lExtensions.AppendChild(lBaggage);
                    XmlAttribute lRefId = ((XmlDocument)iTargetNode).CreateAttribute("RefId");
                    lBaggage.Attributes.Append(lRefId);
                    lRefId.Value = lBaggageId.Value;
                }
            }
        }

        string mLastParameterBlockId = "";
        private int RenumberParameterBlock(int lParameterBlockCount, XmlNode lAttr)
        {
            // for inline parameter blocks like grid and table we need
            // the same PB number in all subblocks.
            // we assume, that the iterator first provides the PB and later on the subPB, 
            // before the next PB is offered.
            string lValue = lAttr.Value;
            int lPos = lValue.IndexOf("_PB-", StringComparison.Ordinal);
            if (lValue[(lPos + 4)..].Contains('_'))
            {
                // this is a subblock, we assume, that its main block was already renumbered
                lValue = lValue[..lValue.LastIndexOf("_", StringComparison.Ordinal)];
                lAttr.Value = lAttr.Value.Replace(lValue, mLastParameterBlockId);
            }
            else
            {
                int lNumber = 0;
                if (lValue.Length - lPos - 4 > 6)
                {
                    lValue = lValue[(lValue.LastIndexOf('-') + 1)..];
                    _ = int.TryParse(lValue, out lNumber);
                }
                if (lNumber < 1000000) {
                    // it is a main block, renumber it and store the result
                    lValue = string.Format("{0}-{1}", lAttr.Value.Substring(0, lAttr.Value.LastIndexOf('-')), lParameterBlockCount);
                    mLastParameterBlockId = lValue;
                    lAttr.Value = lValue;
                    lParameterBlockCount += 1;
                }
                else
                {
                    // it is a main block, but with a very high number, we do not renumber it, but store the number for subblocks
                    mLastParameterBlockId = lAttr.Value;
                }
            }
            return lParameterBlockCount;
        }

        public static int CalcParamSize(XmlNode iParameter, bool iIsInUnion = false)
        {
            int lResult = CalcParamSizeInBit(iParameter, iIsInUnion);
            return lResult == 0 ? 0 : (lResult - 1) / 8 + 1;
        }

        public static int CalcParamSizeInBit(XmlNode iParameter, bool iIsInUnion = false)
        {
            if (sParameterTypes.Count == 0) return 0;
            // we calculate the size only, if the parameter uses some memory in the device storage
            if (!iIsInUnion && iParameter["Memory"] == null) return 0;
            XmlNode lSizeNode = iParameter.Name == "Union" ? iParameter : ParameterType(iParameter.NodeAttr("ParameterType"));
            return lSizeNode == null ? 0 : HeaderType.SizeInBit(lSizeNode);
        }

        public static int CalcParamSize(XmlNodeList iParameterList)
        {
            int lResult = 0;
            foreach (XmlNode lNode in iParameterList)
            {
                int lSize = CalcParamSize(lNode);
                if (lSize > 0)
                {
                    // at this point we know there is a memory reference, we look at the offset
                    int lOffset = lNode["Memory"].NumberAttr("Offset");
                    lResult = Math.Max(lResult, lOffset + lSize);
                }
            }
            return lResult;
        }

        private static string ReplaceChannelName(string iName)
        {
            string lResult = iName;
            lResult = iName.Replace("%C%", "");
            lResult = lResult.Replace(" ", "_");
            return lResult;
        }

        private void ExportHeaderKoStart(DefineContent iDefine, StringBuilder cOut, string iHeaderPrefixName)
        {
            if (!mHeaderKoStartGenerated)
            {
                StringBuilder lOut = new StringBuilder();
                mHeaderKoStartGenerated = ExportHeaderKo(iDefine, lOut, iHeaderPrefixName);
                if (mHeaderKoStartGenerated && iDefine.IsParameter)
                {
                    cOut.AppendLine("// Communication objects with single occurrence");
                    cOut.Append(lOut);
                }
            }
        }

        private static int MaxKoNumber(XmlNodeList iComObjects)
        {
            int lResult = 0;
            foreach (XmlNode lKo in iComObjects)
            {
                string lNumberString = lKo.NodeAttr("Number");
                lNumberString = lNumberString.Replace("%", "");
                lNumberString = lNumberString.Replace("K", "");
                if (int.TryParse(lNumberString, out int lValue))
                    lResult = Math.Max(lResult, lValue);
            }
            if (lResult < iComObjects.Count)
                return iComObjects.Count;
            else if (iComObjects.Count == 0)
                return 0;
            else
                return ++lResult;
        }

        private void ExportHeaderKoBlock(DefineContent iDefine, StringBuilder cOut, string iHeaderPrefixName)
        {
            if (!mHeaderKoBlockGenerated)
            {
                XmlNodeList lComObjects = mDocument.SelectNodes("//ApplicationProgram/Static/ComObjectTable/ComObject");
                mKoBlockSize = MaxKoNumber(lComObjects);
                if (iDefine.IsTemplate && iDefine.KoBlockSize > 0 && iDefine.KoBlockSize != mKoBlockSize)
                {
                    Program.Message(true, "KoBlockSize from template is {0}, but calculated KoBlockSize is {1}, this might be caused by wrong include order", iDefine.KoBlockSize, mKoBlockSize);
                    return;
                }
                if (iDefine.IsTemplate) iDefine.KoBlockSize = mKoBlockSize;
                StringBuilder lOut = new();
                mHeaderKoBlockGenerated = ExportHeaderKo(iDefine, lOut, iHeaderPrefixName);
                if (mHeaderKoBlockGenerated)
                {
                    if (iDefine.IsTemplate)
                    {
                        cOut.AppendLine("// deprecated");
                        cOut.AppendFormat("#define {0}KoOffset {1}", iHeaderPrefixName, KoOffset);
                        cOut.AppendLine();
                        cOut.AppendLine();
                        cOut.AppendLine("// Communication objects per channel (multiple occurrence)");
                        cOut.AppendFormat("#define {0}KoBlockOffset {1}", iHeaderPrefixName, KoOffset);
                        cOut.AppendLine();
                        cOut.AppendFormat("#define {0}KoBlockSize {1}", iHeaderPrefixName, mKoBlockSize);
                        cOut.AppendLine();
                        cOut.AppendLine();
                        cOut.AppendFormat("#define {0}KoCalcNumber(index) (index + {0}KoBlockOffset + _channelIndex * {0}KoBlockSize)", iHeaderPrefixName);
                        cOut.AppendLine();
                        cOut.AppendFormat("#define {0}KoCalcIndex(number) ((number >= {0}KoCalcNumber(0) && number < {0}KoCalcNumber({0}KoBlockSize)) ? (number - {0}KoBlockOffset) % {0}KoBlockSize : -1)", iHeaderPrefixName);
                        cOut.AppendLine();
                        cOut.AppendFormat("#define {0}KoCalcChannel(number) ((number >= {0}KoBlockOffset && number < {0}KoBlockOffset + {0}ChannelCount * {0}KoBlockSize) ? (number - {0}KoBlockOffset) / {0}KoBlockSize : -1)", iHeaderPrefixName);
                        cOut.AppendLine();
                        cOut.AppendLine();
                    }
                    cOut.Append(lOut);
                }
            }
        }

        private bool ExportHeaderKo(DefineContent iDefine, StringBuilder cOut, string iHeaderPrefixName)
        {
            XmlNodeList lNodes = mDocument.SelectNodes("//ApplicationProgram/Static/ComObjectTable/ComObject");
            StringBuilder lOut = new();

            bool lResult = false;
            foreach (XmlNode lNode in lNodes)
            {
                string lComment = "// " + lNode.NodeAttr("Text");
                string lNumber = ReplaceKoTemplate(iDefine, lNode.NodeAttr("Number"), 1, null, true);
                string lName = ReplaceChannelName(lNode.NodeAttr("Name"));
                cOut.AppendFormat("#define {0}Ko{1} {2}", iHeaderPrefixName, lName, lNumber);
                cOut.AppendLine();
                lOut.AppendLine(RemoveControlChars(lComment));
                if (iDefine.IsTemplate)
                    lOut.AppendFormat("#define Ko{0}{3,-35} (knx.getGroupObject({0}KoCalcNumber({0}Ko{1})))", iHeaderPrefixName, lName, lNumber, lName);
                else
                    lOut.AppendFormat("#define Ko{0}{3,-35} (knx.getGroupObject({0}Ko{1}))", iHeaderPrefixName, lName, lNumber, lName);
                lOut.AppendLine();
                lResult = true;
            }
            if (lResult)
            {
                cOut.AppendLine();
                cOut.Append(lOut);
                cOut.AppendLine();
            }
            return lResult;
        }

        // slow for huge documents, should be used just if the parameters are really necessary
        private XmlNodeList SelectParameters()
        {
            return mDocument.SelectNodes("//ApplicationProgram/Static/Parameters//Parameter");
        }

        private void ExportHeaderParameterStart(DefineContent iDefine, StringBuilder cOut, string iHeaderPrefixName)
        {
            if (!mHeaderParameterStartGenerated && iDefine.IsParameter)
            {
                cOut.AppendLine("// Parameter with single occurrence");
                ExportHeaderParameter(SelectParameters(), iDefine, cOut, iHeaderPrefixName, iDefine.IsParameter);
                mHeaderParameterStartGenerated = true;
            }
        }

        private void ExportHeaderParameterBlock(DefineContent iDefine, StringBuilder cOut, string iHeaderPrefixName)
        {
            if (!mHeaderParameterBlockGenerated)
            {
                if (iDefine.IsTemplate)
                {
                    cOut.AppendFormat("#define {0}ChannelCount {1}", iHeaderPrefixName, ChannelCount);
                    cOut.AppendLine();
                    cOut.AppendLine();
                    cOut.AppendLine("// Parameter per channel");
                    cOut.AppendFormat("#define {0}ParamBlockOffset {1}", iHeaderPrefixName, ParameterBlockOffset);
                    cOut.AppendLine();
                    cOut.AppendFormat("#define {0}ParamBlockSize {1}", iHeaderPrefixName, ParameterBlockSize);
                    cOut.AppendLine();
                    cOut.AppendFormat("#define {0}ParamCalcIndex(index) (index + {0}ParamBlockOffset + _channelIndex * {0}ParamBlockSize)", iHeaderPrefixName);
                    cOut.AppendLine();
                    cOut.AppendLine();
                }
                ExportHeaderParameter(SelectParameters(), iDefine, cOut, iHeaderPrefixName, iDefine.IsParameter);
                mHeaderParameterBlockGenerated = true;
            }
        }

        static string RemoveControlChars(string iText)
        {
            return iText.Replace("\n", "");
        }

        // Everything we need to write one parameter to the header file
        private record HeaderParameter(string Prefix, string Name, string MacroArgs, string Address, int Offset, int BitOffset, HeaderType Type);

        /// <summary>
        /// Writes a define with the offset and a macro for the access to the value for each parameter
        /// </summary>
        /// <param name="iAddress">Calculates the address of a parameter, {0} is the define of this parameter</param>
        /// <param name="iMacroArgs">Arguments of the macros, if they are necessary for the calculation of the address</param>
        public void ExportHeaderParameter(XmlNodeList iNodes, DefineContent iDefine, StringBuilder cOut, string iHeaderPrefixName, bool iWithAbsoluteOffset, string iAddress = "", string iMacroArgs = "")
        {
            if (!iDefine.IsTemplate) iAddress = "{0}";
            else if (iAddress == "") iAddress = iHeaderPrefixName + "ParamCalcIndex({0})";
            // all macros are written after the last define
            StringBuilder lMacros = new();
            foreach (XmlNode lNode in iNodes)
            {
                string lName = lNode.Attributes.GetNamedItem("Name")?.Value;
                if (lName == null)
                {
                    Program.Message(true, "Parameter {0} has no Name attribute", lNode.NodeAttr("Id"));
                    continue;
                }
                lName = ReplaceChannelName(lName);
                XmlNode lMemory = (lNode.ParentNode.Name == "Union" ? lNode.ParentNode : lNode).FirstChild;
                while (lMemory != null && lMemory.NodeType == XmlNodeType.Comment) lMemory = lMemory.NextSibling;
                if (lMemory == null || sParameterTypes.Count == 0) continue;

                string lParameterTypeId = lNode.NodeAttr("ParameterType");
                HeaderType lType = new(ParameterType(lParameterTypeId));
                int lOffset = GetHeaderOffset(iDefine, lMemory, "Offset");
                int lBitOffset = GetHeaderOffset(iDefine, lMemory, "BitOffset");
                // Offset and BitOffset might be also defined in Parameter
                if (lNode.Attributes["Offset"] != null) lOffset += lNode.NumberAttr("Offset");
                if (iWithAbsoluteOffset && !AbsoluteSingleParameters) lOffset += ParameterBlockOffset;
                if (lNode.Attributes["BitOffset"] != null) lBitOffset += lNode.NumberAttr("BitOffset");

                HeaderParameter lParameter = new(iHeaderPrefixName, lName, iMacroArgs, string.Format(iAddress, iHeaderPrefixName + lName), lOffset, lBitOffset, lType);
                string lMacro = lType.IsBitField ? ExportHeaderBitField(lParameter, cOut) : ExportHeaderFullType(lParameter, cOut);
                if (lMacro == null) continue;
                string lComment = RemoveControlChars("// " + lNode.NodeAttr("Text"));
                lMacros.AppendLine(lComment);
                lMacros.AppendLine(lMacro);
                // new time base handling
                if (lType.IsBitField && lParameterTypeId.Contains("_PT-DelayTime"))
                {
                    lMacros.AppendLine(lComment + " (in Millisekunden)");
                    lMacros.AppendLine(GetParamMacro(lParameter, lName + "MS" + iMacroArgs, $"(paramDelay({lType.Read(lParameter.Address)}))"));
                }
            }
            cOut.AppendLine();
            cOut.Append(lMacros);
            cOut.AppendLine();
        }

        /// <param name="iStorage">Memory or Property</param>
        private static int GetHeaderOffset(DefineContent iDefine, XmlNode iStorage, string iAttributeName)
        {
            // Property of a template might contain a calculation like %C-1%, which is replaced later on for each channel.
            // The result is different for each channel, so there is no offset for the header file
            string lValue = iStorage.NodeAttr(iAttributeName);
            if (iDefine.IsTemplate && iStorage.Name == "Property" && lValue.Contains('%') && int.TryParse(ReplaceChannelTemplate(lValue, 1), out _))
                return 0;
            // wrong numbers were silently treated as 0 before producer 4.5.0
            return iStorage.NumberAttr(iAttributeName, "4.5.0");
        }

        private static string GetParamMacro(HeaderParameter iParameter, string iName, string iExpression)
        {
            return $"#define Param{iParameter.Prefix}{iName,-35} {iExpression}";
        }

        private static void AppendHeaderOffset(HeaderParameter iParameter, StringBuilder cOut, string iComment)
        {
            cOut.AppendLine($"#define {iParameter.Prefix}{iParameter.Name,-35} {iParameter.Offset,2}      // {iComment}");
        }

        /// <summary>
        /// Writes the defines of a parameter which does not use all bits which are read at once
        /// </summary>
        /// <returns>The macro for the access to the value, null if the value cannot be read at once</returns>
        private static string ExportHeaderBitField(HeaderParameter iParameter, StringBuilder cOut)
        {
            HeaderType lType = iParameter.Type;
            string lFullName = iParameter.Prefix + iParameter.Name;
            string lMacroName = iParameter.Name + iParameter.MacroArgs;
            string lRead = lType.Read(iParameter.Address);
            int lShift = lType.BaseSize - lType.Bits - iParameter.BitOffset;
            bool lHasMask = lType.Bits < lType.BaseSize && lShift >= 0;
            // Mask and Shift lose the sign of negative values, so signed bit fields need a different calculation
            bool lIsSigned = lHasMask && lType.IsSigned && lType.Bits > 1;

            string lComment = lIsSigned ? $"int{lType.BaseSize}_t, " : "";
            lComment += $"{lType.Bits} Bit{(lType.Bits == 1 ? "" : "s")}, Bit {lType.BaseSize - 1 - iParameter.BitOffset}";
            if (lType.Bits > 1) lComment += $"-{lShift}";
            AppendHeaderOffset(iParameter, cOut, lComment);

            if (!lHasMask)
                return lType.IsEnum ? GetParamMacro(iParameter, lMacroName, $"{lType.EnumCast}({lRead})") : null;

            uint lMask = ((1u << lType.Bits) - 1) << lShift;
            cOut.AppendLine($"#define     {lFullName}Mask 0x{lMask:X2}");
            cOut.AppendLine($"#define     {lFullName}Shift {lShift}");
            if (lIsSigned)
            {
                // LShift removes all bits left of the value, the cast ensures that RShift fills up with the sign
                cOut.AppendLine($"#define     {lFullName}LShift {iParameter.BitOffset}");
                cOut.AppendLine($"#define     {lFullName}RShift {lType.BaseSize - lType.Bits}");
                return GetParamMacro(iParameter, lMacroName, $"({lType.SignedCast}({lType.ReadRaw(iParameter.Address)} << {lFullName}LShift) >> {lFullName}RShift)");
            }
            if (lType.Bits == 1 && lType.EnumCast == "")
                return GetParamMacro(iParameter, lMacroName, $"((bool)({lRead} & {lFullName}Mask))");
            if (lShift == 0)
                return GetParamMacro(iParameter, lMacroName, $"{lType.EnumCast}({lRead} & {lFullName}Mask)");
            return GetParamMacro(iParameter, lMacroName, $"{lType.EnumCast}(({lRead} & {lFullName}Mask) >> {lFullName}Shift)");
        }

        /// <summary>
        /// Writes the defines of a parameter which uses all bits which are read
        /// </summary>
        /// <returns>The macro for the access to the value</returns>
        private static string ExportHeaderFullType(HeaderParameter iParameter, StringBuilder cOut)
        {
            HeaderType lType = iParameter.Type;
            string lFullName = iParameter.Prefix + iParameter.Name;
            string lMacroName = iParameter.Name + iParameter.MacroArgs;
            AppendHeaderOffset(iParameter, cOut, lType.HasFullName ? lType.Name : $"{lType.Name}{lType.Bits}_t");
            string lMacro = GetParamMacro(iParameter, lMacroName, $"({lType.Read(iParameter.Address)})");
            if (!lType.IsText) return lMacro;
            // texts can be read as pointer to the memory or as string
            cOut.AppendLine($"#define     {lFullName}Length {lType.Bits / 8}");
            return lMacro + "\n" + GetParamMacro(iParameter, iParameter.Name + "Str" + iParameter.MacroArgs, $"(knx.paramString({iParameter.Address}, {lFullName}Length))");
        }

        string mCurrentDir = "";
        public string BaggagesBaseDir = "";
        readonly Dictionary<string, string> mBaggageTargetZipDirName = new();
        readonly string mBaggagesName = "";
        string mBaggageHelpFileName = "";
        string mBaggageIconFileName = "";
        HashSet<string> mBaggageHelpId = new();
        HashSet<string> mBaggageIconId = new();

        public bool IsHelpContextId(string iId)
        {
            if (iId.Contains("{{")) return true;
            return mBaggageHelpId.Contains(iId);
        }

        public bool IsIconId(string iId)
        {
            return mBaggageIconId.Contains(iId);
        }

        public string BaggagesName { get { return mBaggagesName; } }
        public string CurrentDir { get { return mCurrentDir; } }
        

        private bool VerifyModuleDependency(DefineContent iDefine, string iCurrentDir)
        {
            bool lResult = true;
            if (iDefine.VerifyFile != "")
            {
                string lFileName = PathHelper.BuildFullPath(iCurrentDir, iDefine.VerifyFile);
                string lVersion = "-1";
                int lVersionInt = -1;
                try
                {
                    using (var lVersionFile = File.OpenText(lFileName))
                    {
                        Regex lKeyword = new Regex(iDefine.VerifyRegex);
                        string lLine;
                        lResult = false;
                        while ((lLine = lVersionFile.ReadLine()) != null)
                        {
                            Match lMatch = lKeyword.Match(lLine);
                            if (lMatch.Success)
                            {
                                if (lMatch.Groups.Count == 2)
                                {
                                    lVersion = lMatch.Groups[1].Value;
                                    mHeaderGenerated.AppendFormat(@"#define {0}_ModuleVersion {1}", iDefine.prefix, lVersion);
                                    mHeaderGenerated.AppendLine();
                                    lResult = int.TryParse(lVersion, out lVersionInt);
                                    break;
                                }
                                else if (lMatch.Groups.Count == 3)
                                {
                                    lVersionInt = int.Parse(lMatch.Groups[1].Value) * 16 + int.Parse(lMatch.Groups[2].Value);
                                    mHeaderGenerated.AppendFormat(@"#define {0}_ModuleVersion {1}", iDefine.prefix, lVersionInt);
                                    mHeaderGenerated.AppendLine();
                                    lResult = (lVersionInt >= 0);
                                    break;
                                }
                            }
                        }
                    }
                    if (lResult && iDefine.VerifyVersion >= 0)
                    {
                        lResult = (iDefine.VerifyVersion == lVersionInt);
                        if (!lResult)
                            Program.Message(true, "You need to >>> INCREASE YOUR <<< ETS ApplicationVersion and manually synchronize op:verify of the {0} Module to ModuleVersion {1}.{2}, see https://github.com/OpenKNX/OpenKNX/wiki/Versionierung-von-Modulen-(OFM)", iDefine.prefix, lVersionInt / 16, lVersionInt % 16);
                    }
                    else
                    {
                        // add warning
                        Program.Message(false, "Verify for module {0} was not specified or could not be parsed. You should enable this for consistent ETS Applications, see https://github.com/OpenKNX/OpenKNX/wiki/Versionierung-von-Modulen-(OFM)", iDefine.prefix);
                    }
                }
                catch (System.IO.FileNotFoundException)
                {
                    Program.Message(true, "Version file {0} not found, please check name and path.", iDefine.VerifyFile);
                    lResult = false;
                }
            }
            return lResult;
        }

        /// <summary>
        /// Load xml document from file resolving includes recursively
        /// </summary>
        public bool LoadAdvanced(string iFileName)
        {
            bool lIsNew = false;
            if (!mLoaded)
            {
                string labsoluteFilePath = PathHelper.BuildFullPath(Directory.GetCurrentDirectory(), iFileName);;
                string lCurrentDir = Path.GetDirectoryName(labsoluteFilePath);
                mCurrentDir = lCurrentDir;
                string lFileData;
                try
                {
                    lFileData = File.ReadAllText(labsoluteFilePath);
                }
                catch (IOException e)
                {
                    throw new DocumentException(e.Message, e);
                }
                lFileData = ReplaceXmlns(lFileData);
                mLoaded = true;
                lIsNew = true;
                if (IsScript)
                {
                    XmlElement lElement = mDocument.CreateElement("Script");
                    mDocument.AppendChild(lElement);
                    lElement.AppendChild(mDocument.CreateTextNode(lFileData));
                }
                else
                {
                    using StringReader sr = new(lFileData);
                    try
                    {
                        mDocument.Load(sr);
                    }
                    catch (XmlException e)
                    {
                        throw new DocumentException($"File {labsoluteFilePath} is not valid XML: {e.Message}", e);
                    }
                    // ResolveNaming();
                    ResolveIncludes(lCurrentDir);
                }
            }
            return lIsNew;
        }

        private readonly Dictionary<string, string> mParameterNames = new();
        private readonly Dictionary<string, string> mComObjectNames = new();

        const char cNameMarker = '#';

        public void ResolveNaming()
        {
            XmlNodeList lParameters = mDocument.SelectNodes("//ApplicationProgram/Static/Parameters//Parameter");
            foreach (XmlNode lParameter in lParameters)
            {
                string lName = cNameMarker + lParameter.NodeAttr("Name") + cNameMarker;
                string lId = lParameter.NodeAttr("Id");
                mParameterNames.Add(lName, lId);
            }
            XmlNodeList lIdAttributes = mDocument.SelectNodes($"*//@*[contains(.,'{cNameMarker}')]");
            foreach (XmlNode lIdAttribute in lIdAttributes)
            {
                string lValue = lIdAttribute.Value;
                string lRefIdSuffix = "";
                if (lValue.Length < 5 || !lValue.StartsWith(cNameMarker) || (!lValue.EndsWith(cNameMarker) && lValue[^3] != cNameMarker))
                    continue;
                if (!lValue.EndsWith(cNameMarker))
                {
                    lRefIdSuffix = lValue[^2..];
                    lValue = lValue[..^2];
                }
                if (mParameterNames.ContainsKey(lValue))
                {
                    lValue = mParameterNames[lValue];
                    if (lRefIdSuffix != "")
                    {
                        lValue = lValue + "_R" + lValue[lValue.IndexOf("-%T", StringComparison.Ordinal)..] + lRefIdSuffix;
                    }
                    lIdAttribute.Value = lValue;
                }
                else
                {
                    Program.Message(true, "Attribute {0} with Value {1} could not be replaced, use original key for this object", lIdAttribute.Name, lIdAttribute.Value);
                }
            }

        }

        public static string ReplaceXmlns(string iXmlString)
        {
            if (iXmlString.Contains("oldxmlns"))
            {
                // we get rid of default namespace, we already have an original (this file was already processed by our processor)
                int lStart = iXmlString.IndexOf(" xmlns=\"", StringComparison.Ordinal);
                if (lStart < 0)
                {
                    iXmlString = iXmlString.Replace("oldxmlns", "xmlns");
                }
                else
                {
                    iXmlString = iXmlString.Remove(lStart, 38);
                }
            }
            else
            {
                // we get rid of default namespace, but remember the original
                iXmlString = iXmlString.Replace(" xmlns=\"", " oldxmlns=\"");
            }

            return iXmlString;
        }

        public static void LoadConfig(string iConfigFileName, string iCurrentDir)
        {
            XmlDocument lConfig = new();
            string lConfigFileName = Path.Combine(iCurrentDir, iConfigFileName);
            try
            {
                lConfig.Load(lConfigFileName);
            }
            catch (IOException e)
            {
                throw new DocumentException(e.Message, e);
            }
            catch (XmlException e)
            {
                throw new DocumentException($"File {lConfigFileName} is not valid XML: {e.Message}", e);
            }
            XmlNamespaceManager nsmgr = new(lConfig.NameTable);
            nsmgr.AddNamespace("oknxp", ProcessInclude.cOwnNamespace);
            GetMinVersions(lConfig, nsmgr);
            // process config
            XmlNodeList lNodes = lConfig.SelectNodes("//oknxp:config", nsmgr);
            if (lNodes != null && lNodes.Count > 0)
                ParseConfig(lNodes, iCurrentDir, null);
            // we also allow nowarn in config files
            lNodes = lConfig.SelectNodes("//oknxp:nowarn", nsmgr);
            if (lNodes != null && lNodes.Count > 0)
                ParseNoWarn(lNodes);
        }

        public static bool AddConfig(string iName, string iValue, bool iWasReplaced = false)
        {
            bool lResult = false;
            if (!iName.StartsWith('%')) iName = '%' + iName;
            if (!iName.EndsWith('%')) iName += '%';
            if (iName != "%%" && !Config.ContainsKey(iName))
            {
                Config[iName] = new() { ConfigValue = iValue, WasReplaced = iWasReplaced };
                if (iName.IndexOf('%', 1) < iName.Length - 1) sHasNestedConfigName = true;
                lResult = true;
            }
            return lResult;
        }

        public static void ParseConfig(XmlNodeList iConfigNodes, string iCurrentDir, ProcessInclude iInclude)
        {
            // config consists of a list of name-value pairs to be replaced in document
            foreach (XmlNode lNode in iConfigNodes)
            {
                if (lNode.NodeType == XmlNodeType.Comment) continue;
                string lHref = lNode.NodeAttr("href");
                if (lHref == "")
                {
                    bool lAdded = false;
                    string lName = lNode.NodeAttr("name");
                    string lValue = lNode.NodeAttr("value");
                    lNode.ParentNode.RemoveChild(lNode);
                    if (iInclude != null && lName.Contains("%C%") && iInclude.ChannelCount > 0) 
                    {
                        DefineContent lDefine = DefineContent.GetDefineContent(iInclude.mHeaderPrefixName.Trim('_'));
                        if (lDefine != null)
                        {
                            int lNumChannels = lDefine.NumChannels;
                            for (int i = 0; i < lNumChannels; i++)
                            {
                                string lChannelName = lName.Replace("%C%", (i+1).ToString());
                                AddConfig(lChannelName, lValue);
                                lAdded = true;
                            }
                        }
                    }
                    if (!lAdded) AddConfig(lName, lValue);
                }
                else
                {
                    LoadConfig(lHref, iCurrentDir);
                }
            }
        }

        public static void ParseNoWarn(XmlNodeList iNodes)
        {
            foreach (XmlNode lNode in iNodes)
            {
                if (lNode.NodeType == XmlNodeType.Comment) continue;
                lNode.ParentNode.RemoveChild(lNode);
                if (!uint.TryParse(lNode.NodeAttr("id"), out uint lId)) continue;
                string lRegex = lNode.NodeAttr("regex");
                try
                {
                    _ = new Regex(lRegex);
                }
                catch (ArgumentException e)
                {
                    Program.Message("4.5.0", "{0} with id {1} contains an invalid regex: {2}", lNode.Name, lId, e.Message);
                    continue;
                }
                CheckHelper.AddNoWarn(lId, lRegex);
            }
        }

        public static void ProcessConfig(XmlNode iNode)
        {
            // we check for all attributes of current node and all child nodes in the subtree
            foreach (XmlAttribute lAttr in iNode.AttributesWith("%"))
            {
                // most values contain just other placeholders like %AID%, setting an attribute is slow
                string lValue = lAttr.Value;
                if (ContainsConfigName(lValue)) lAttr.Value = ReplaceConfig(lValue);
            }
        }

        private static string ReplaceConfig(string iValue)
        {
            // the order is important, a config value might contain names of following entries
            foreach (var lConfig in Config)
            {
                string lNewValue = iValue.Replace(lConfig.Key, lConfig.Value.ConfigValue);
                if (lNewValue != iValue) lConfig.Value.WasReplaced = true;
                iValue = lNewValue;
            }
            return iValue;
        }

        /// <summary>
        /// Fast check, if there is anything to replace. A config name starts and ends with %,
        /// so it is sufficient to look up each text from one % to the next one
        /// </summary>
        private static bool ContainsConfigName(string iValue)
        {
            if (sHasNestedConfigName) return true;
            var lConfigNames = Config.GetAlternateLookup<ReadOnlySpan<char>>();
            int lStart = iValue.IndexOf('%');
            while (lStart >= 0)
            {
                int lEnd = iValue.IndexOf('%', lStart + 1);
                if (lEnd >= 0 && lConfigNames.ContainsKey(iValue.AsSpan(lStart..(lEnd + 1)))) return true;
                lStart = lEnd;
            }
            return false;
        }

        private void InitNamespaceManager()
        {
            nsmgr = new XmlNamespaceManager(mDocument.NameTable);
            nsmgr.AddNamespace("oknxp", cOwnNamespace);
        }


        /// <summary>
        /// Resolves Includes inside xml document
        /// </summary>
        /// <param name="iCurrentDir">Directory to use for relative href expressions</param>
        public void ResolveIncludes(string iCurrentDir)
        {
            InitNamespaceManager();
            ResolveHardwareConfig();
            // retrieve min version
            GetMinVersions(mDocument, nsmgr);
            ParseConfigNodes(iCurrentDir);
            XmlNodeList lDefineNodes = mDocument.SelectNodes("//oknxp:define", nsmgr);
            bool lIsApplicationInclude = lDefineNodes.Count > 0;
            if (lIsApplicationInclude)
                ProcessDefines(lDefineNodes, iCurrentDir);

            // parse hardware support
            XmlNodeList lHardwareParams = mDocument.SelectNodes("//Parameter[@oknxp:hardwareDefault]", nsmgr);
            if (lHardwareParams != null && lHardwareParams.Count > 0)
                HardwareSupportCustom.ParseHardwareParams(lHardwareParams, mHeaderPrefixName, ChannelCount);

            FetchParameterTypes();
            GenerateApplication();
            if (lIsApplicationInclude)
                AddMemoryIdConfig();

            //find all XIncludes in a copy of the document
            XmlNodeList lNodes = mDocument.SelectNodes("//oknxp:include|//oknxp:part|//oknxp:usePart", nsmgr); // get all <include> nodes
            // part preprocessing: we add instance nodes
            List<XmlNode> lIncludeNodes = ProcessPart.Preprocess(lNodes, mDocument);
            foreach (XmlNode lIncludeNode in lIncludeNodes)
                ResolveInclude(lIncludeNode, iCurrentDir);

            foreach (XmlNode lDefineNode in lDefineNodes)
                lDefineNode.ParentNode.RemoveChild(lDefineNode);
        }

        /// <summary>
        /// Elements with op:hardwareConfig are just used with a build JSON. The others have to be removed at first,
        /// so their op:config and op:nowarn have no effect and their includes are not loaded
        /// </summary>
        private void ResolveHardwareConfig()
        {
            foreach (XmlAttribute lAttribute in mDocument.SelectNodes("//@oknxp:hardwareConfig", nsmgr).Cast<XmlAttribute>().ToList())
            {
                XmlElement lElement = lAttribute.OwnerElement;
                if (lAttribute.Value == "true" && !HardwareConfig.HasFile)
                    lElement.ParentNode.RemoveChild(lElement);
                else
                    lElement.RemoveAttributeNode(lAttribute);
            }
        }

        /// <summary>
        /// Processes op:config and op:nowarn
        /// </summary>
        private void ParseConfigNodes(string iCurrentDir)
        {
            XmlNodeList lConfigNodes = mDocument.SelectNodes("//oknxp:config", nsmgr);
            if (lConfigNodes != null && lConfigNodes.Count > 0)
                ParseConfig(lConfigNodes, iCurrentDir, this);

            XmlNodeList lNoWarnNodes = mDocument.SelectNodes("//oknxp:nowarn", nsmgr);
            if (lNoWarnNodes != null && lNoWarnNodes.Count > 0)
                ParseNoWarn(lNoWarnNodes);
        }

        /// <summary>
        /// Processes op:ETS and all op:define, including the version check of modules
        /// </summary>
        private void ProcessDefines(XmlNodeList iDefineNodes, string iCurrentDir)
        {
            GenerateHeaderTypes.DeriveProducerNamespacePrefix(iDefineNodes[0].Name);
            // we first process config for op:ETS
            XmlNodeList lEtsNodes = mDocument.SelectNodes("//oknxp:ETS", nsmgr);
            if (lEtsNodes != null && lEtsNodes.Count == 1)
                ProcessConfig(lEtsNodes[0]);

            foreach (XmlNode lDefineNode in iDefineNodes)
            {
                // allow config in defines (Cornelius' idea)
                ProcessConfig(lDefineNode);
                DefineContent lDefine = DefineContent.Factory(lDefineNode);
                VerifyModuleDependency(lDefine, iCurrentDir);
            }
            DefineContent.ValidateDefines();
        }

        /// <summary>
        /// Replaces a document with a generate node by the generated application facade
        /// </summary>
        private void GenerateApplication()
        {
            XmlNodeList lGenerate = mDocument.SelectNodes("//generate");
            if (lGenerate.Count == 0) return;
            TemplateApplication lTemplateApplication = new();
            var lDocument = lTemplateApplication.Generate(this, lGenerate[0]);
            mDocument.LoadXml(lDocument);
            InitNamespaceManager();
        }

        /// <summary>
        /// We evaluate correct MemoryId
        /// </summary>
        private void AddMemoryIdConfig()
        {
            XmlNode lMemoryNode = mDocument.SelectSingleNode("//ApplicationProgram/Static/Code/RelativeSegment|//ApplicationProgram/Static/Code/AbsoluteSegment");
            if (lMemoryNode == null) return;
            string lMemoryId = lMemoryNode.NodeAttr("Id");
            if (lMemoryId != "") AddConfig("%MID%", lMemoryId);
        }

        /// <summary>
        /// Replaces an include node (op:include, op:part, op:usePart) by the nodes of the included document
        /// </summary>
        private void ResolveInclude(XmlNode iIncludeNode, string iCurrentDir)
        {
            ProcessInclude lInclude = LoadInclude(iIncludeNode, iCurrentDir, out DefineContent lDefine);
            if (lInclude == null) return;
            XmlDocument lDocument = lInclude.GetDocument();
            if (lInclude.IsPart)
            {
                lDocument = ProcessPart.GetDocument(iIncludeNode);
                if (lDocument == null)
                {
                    Program.Message(true, "Part {0} not found!", iIncludeNode.OuterXml);
                    return;
                }
            }
            if (lDefine.prefix == "BASE")
                ExtendedEtsSupport.GenerateModuleListPreprocess(lInclude, lDocument);
            string lXPath = iIncludeNode.NodeAttr("xpath", lInclude.IsPart ? "/KNY" : "//*");
            XmlNodeList lChildren = SelectIncludeNodes(lDocument, lXPath, lInclude);
            // we replace config params before we multiply all channels (faster)
            foreach (XmlNode lNode in lChildren)
                ProcessConfig(lNode);
            // we process parameter names for ets after any static defaults are replaced
            if (lDefine.IsParameter || lXPath.Contains("Parameters/Parameter") || lXPath.Contains("Parameters/Union") || lXPath.Contains("Parameters//Parameter"))
                ExtendedEtsSupport.GenerateScriptContent(lInclude, lDefine);
            lInclude.ModuleType = lDefine.ModuleType;
            if (lChildren.Count == 0 && lInclude.IsPart)
                Program.Message(true, "usePart {1} without existing xpath {0} found!", lXPath, iIncludeNode.NodeAttr("name"));
            string lFirstName = lChildren.Count > 0 ? lChildren[0].LocalName : "";
            bool lIsDefinition = IsDefinition(lFirstName);
            if (lIsDefinition || (lChildren.Count > 0 && lInclude.IsInnerInclude))
                PrepareChannels(lChildren, lInclude, lDefine);

            DateTime lStart = DateTime.Now;
            if (!lInclude.IsInnerInclude && !lInclude.IsScript)
                ReplacePlaceholders(lInclude, lDefine);
            // the declaration of a part is just loaded, its content is inserted by usePart
            if (iIncludeNode.LocalName != "part")
                InsertChannels(iIncludeNode, lChildren, lInclude, lDefine);
            XmlNode lParent = iIncludeNode.ParentNode;
            lParent.RemoveChild(iIncludeNode);
            // an xpath with text() finds just the first one of adjacent text nodes, the other scripts would be lost
            if (lInclude.IsScript) lParent.Normalize();
            TimeSpan lDiff = DateTime.Now - lStart;
            if (lDiff.TotalSeconds >= 1 && lDefine.IsTemplate)
                Console.WriteLine("Multiplying {2} channels of {1} took {0:0.##} seconds", lDiff.TotalSeconds, lInclude.mHeaderPrefixName.Trim('_'), lInclude.ChannelCount);
            // we replace also all additional replace key value pairs
            for (int lCount = 0; lCount < lInclude.ReplaceKeys.Length; lCount++)
                ReplaceStrings(mDocument.AttributesWith(lInclude.ReplaceKeys[lCount]), lInclude.ReplaceKeys[lCount], lInclude.ReplaceValues[lCount]);

            // we replace all HelpContext Ids 
            // string lFileName = Path.GetFileNameWithoutExtension(mXmlFileName) + ".dbg.xml";
            // mDocument.Save("xml/" + lFileName);
            bool lIsDynamicPart = lChildren.Count > 0 && !lIsDefinition && !IsReference(lFirstName);
            if (lInclude.mHeaderPrefixName != "" && lIsDynamicPart && !lInclude.IsScript && !lInclude.IsInnerInclude)
                ProcessHelpContext(lDefine, mDocument, lInclude);
        }

        /// <summary>
        /// Elements which define something for all channels, they are relevant for channel count and header file
        /// </summary>
        private static bool IsDefinition(string iName)
        {
            return iName is "ParameterType" or "Parameter" or "Union" or "ComObject" or "BusInterface" or "ParameterCalculation" or "ParameterValidation" or "SNIPPET";
        }

        /// <summary>
        /// Further elements which do not belong to the dynamic part
        /// </summary>
        private static bool IsReference(string iName)
        {
            return iName is "ParameterRef" or "ComObjectRef" or "ModuleDef" or "Baggage" or "#text";
        }

        /// <summary>
        /// Loads the file of an include node, including all its includes
        /// </summary>
        /// <returns>null, if a used part does not exist</returns>
        private static ProcessInclude LoadInclude(XmlNode iIncludeNode, string iCurrentDir, out DefineContent oDefine)
        {
            oDefine = null;
            string lIncludeName = iIncludeNode.NodeAttr("href");
            string lType = iIncludeNode.NodeAttr("type");
            bool lIsPartDeclaration = iIncludeNode.LocalName == "part";
            bool lIsPart = iIncludeNode.LocalName == "usePart";
            if (lIsPart)
            {
                ProcessPart lPart = ProcessPart.GetPart(iIncludeNode);
                if (lPart == null)
                {
                    Program.Message(true, "Part '{0}' not found!", iIncludeNode.NodeAttr("name"));
                    return null;
                }
                lIncludeName = lPart.IncludeName;
            }
            ProcessInclude lInclude = Factory(lIncludeName, iIncludeNode.NodeAttr("prefix"));
            // we handle parts as special includes
            lInclude.IsInnerInclude = lIsPart || lIsPartDeclaration || iIncludeNode.NodeAttr("IsInner") == "true";
            lInclude.IsScript = lType == "script";
            lInclude.IsPart = lIsPart;
            bool lIsNew = lInclude.LoadAdvanced(Path.Combine(iCurrentDir, lIncludeName));
            if (lIsPartDeclaration)
                ProcessPart.Init(iIncludeNode, lInclude);
            oDefine = DefineContent.GetDefineContent(lInclude.mHeaderPrefixName.Trim('_'));
            // the include might contain includes with the same prefix, so the type has to be set after loading
            oDefine.IsTemplate = lType == "template";
            oDefine.IsParameter = lType == "parameter";
            if (lIsNew)
                ReplacePrefix(oDefine, lInclude);
            return lInclude;
        }

        private XmlNodeList SelectIncludeNodes(XmlDocument iDocument, string iXPath, ProcessInclude iInclude)
        {
            try
            {
                return iDocument.SelectNodes(iXPath);
            }
            catch (XPathException e)
            {
                throw new DocumentException($"The xpath '{iXPath}' of include {iInclude.mXmlFileName} in {mXmlFileName} is not valid: {e.Message}", e);
            }
        }

        /// <summary>
        /// Sets channel count and KO offsets of an include and exports its part of the header file
        /// </summary>
        private void PrepareChannels(XmlNodeList iChildren, ProcessInclude iInclude, DefineContent iDefine)
        {
            string lFirstName = iChildren[0].LocalName;
            if (lFirstName == "ParameterType")
            {
                iInclude.OriginalChannelCount = iDefine.NumChannels;
                return;
            }
            if (iDefine.IsTemplate)
            {
                // at this point we are including a template file
                // ChannelCount and KoOffset are taken from correct prefix
                iInclude.ChannelCount = iDefine.NumChannels;
                iInclude.KoOffset = iDefine.KoOffset;
                iInclude.KoSingleOffset = iDefine.KoSingleOffset;
                iInclude.ReplaceKeys = iDefine.ReplaceKeys;
                iInclude.ReplaceValues = iDefine.ReplaceValues;
            }
            else if (iDefine.IsParameter || lFirstName == "ComObject")
                iInclude.OriginalChannelCount = iDefine.NumChannels;
            else
                return;
            if (!iInclude.IsInnerInclude)
                ExportHeader(iDefine, iInclude.mHeaderPrefixName, iInclude, iChildren);
            // debug
            // string lDebugHeader = mHeaderGenerated.ToString();
            // File.WriteAllText(Path.Combine("debug", Path.ChangeExtension(Path.GetFileName(iInclude.mXmlFileName), ".h")), lDebugHeader);
        }

        private static void ReplacePlaceholders(ProcessInclude iInclude, DefineContent iDefine)
        {
            // all placeholders contain a %, so one search in the document is sufficient
            List<XmlAttribute> lPlaceholders = iInclude.mDocument.AttributesWith("%");
            ReplaceStrings(lPlaceholders, "%ModuleVersion%", iDefine.VerifyVersionString);
            if (iInclude.OriginalChannelCount > 0)
            {
                // TODO: Improve this in a more generic way
                ReplaceStrings(lPlaceholders, "%N%", iInclude.OriginalChannelCount.ToString());
                ReplaceStrings(lPlaceholders, "%N-1%", (iInclude.OriginalChannelCount - 1).ToString());
            }
        }

        /// <summary>
        /// Here we do template processing and repeat the template as many times as
        /// the Channels parameter in header file
        /// </summary>
        private void InsertChannels(XmlNode iIncludeNode, XmlNodeList iChildren, ProcessInclude iInclude, DefineContent iDefine)
        {
            XmlNode lParent = iIncludeNode.ParentNode;
            XmlNode lInsertNode = iIncludeNode;
            for (int lChannel = 1; lChannel <= iInclude.ChannelCount; lChannel++)
            {
                foreach (XmlNode lChild in iChildren)
                {
                    if (lChild.LocalName == "SNIPPET") continue;
                    //necessary for move between XmlDocument contexts
                    XmlNode lImportNode = lParent.OwnerDocument.ImportNode(lChild, true);
                    // for any Parameter node we do offset recalculation
                    // if there is no prefix name, we do no template replacement
                    if (iInclude.IsScript)
                        lImportNode = lImportNode.ChildNodes[0];
                    else if (!iInclude.IsPart && iInclude.mHeaderPrefixName != "" && lChild.NodeType != XmlNodeType.Text)
                        ProcessTemplate(iDefine, lChannel, lImportNode, iInclude);
                    lParent.InsertAfter(lImportNode, lInsertNode);
                    if (lChild.LocalName == "ParameterType")
                        UpdateParameterType(lChild.NodeAttr("Name", "#unknown"), lImportNode);
                    lInsertNode = lImportNode;
                }
            }
        }

        /// <summary>
        /// For merge processing of ParameterTypes we have to update global ParameterTypes cache
        /// </summary>
        private static void UpdateParameterType(string iName, XmlNode iParameterType)
        {
            if (!sParameterTypes.ContainsKey(iName)) return;
            XmlNode lTypeChild = iParameterType.FirstChild;
            while (lTypeChild != null && lTypeChild.NodeType == XmlNodeType.Comment) lTypeChild = lTypeChild.NextSibling;
            sParameterTypes[iName] = lTypeChild;
        }

        private static void ReplacePrefix(DefineContent iDefine, ProcessInclude iInclude)
        {
            foreach (XmlAttribute lAttribute in iInclude.mDocument.AttributesWith("%PREFIX%"))
                lAttribute.Value = lAttribute.Value.Replace("%PREFIX%", iDefine.prefix);
        }

        public XmlNode CreateElement(string iName, params string[] iAttr)
        {
            XmlNode lNode = mDocument.CreateElement(iName);
            for (int i = 0; i < iAttr.Length; i += 2)
            {
                XmlAttribute lAttr = mDocument.CreateAttribute(iAttr[i]);
                lAttr.Value = iAttr[i + 1];
                lNode.Attributes.Append(lAttr);
            }
            return lNode;
        }

        private void ExportHeader(DefineContent iDefine, string iHeaderPrefixName, ProcessInclude iInclude, XmlNodeList iChildren = null)
        {
            if (sParameterTypes.Count > 0)
            {
                // the main document contains necessary ParameterTypes definitions
                // there are new parameters in include, we have to calculate a new parameter offset
                ParameterBlockSize = CalcParamSize(mDocument.SelectNodes("//ApplicationProgram/Static/Parameters/*[self::Parameter or self::Union]"));
                if (iChildren != null)
                {
                    // ... and we do parameter processing, so we calculate ParamBlockSize for this include
                    int lBlockSize = CalcParamSize(iChildren);
                    if (lBlockSize > 0)
                    {
                        iInclude.ParameterBlockSize = lBlockSize;
                        // we calculate also ParamOffset
                        iInclude.ParameterBlockOffset = ParameterBlockSize;
                    }
                }
            }
            // Header file generation is only possible before we resolve includes
            // First we serialize local parameters of this instance
            ExportHeaderParameterStart(iDefine, mHeaderGenerated, iHeaderPrefixName);
            // followed by template parameters of the include
            if (iInclude != this)
                iInclude.ExportHeaderParameterBlock(iDefine, mHeaderGenerated, iHeaderPrefixName);

            ExportHeaderKoStart(iDefine, mHeaderGenerated, iHeaderPrefixName);
            if (iInclude != this) iInclude.ExportHeaderKoBlock(iDefine, mHeaderGenerated, iHeaderPrefixName);
        }
    }
}

