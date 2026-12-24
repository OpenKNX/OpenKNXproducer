using System.Xml;

namespace OpenKNXproducer
{
    public class DefineContent
    {
        private static readonly Dictionary<string, DefineContent> sDefines = new();
        public static DefineContent Empty = new();
        private static bool sWithConfigTransfer = false;

        public static int ApplicationVersion = -1;

        private bool mNoConfigTransfer = false;
        private string mConfigTransferName = "";

        public string prefix = "LOG";
        public string prefixDoc = "LOG";
        public string prefixSubmodule = "";
        public int KoOffset = 1;
        public int KoSingleOffset;
        public int KoBlockSize = 0;
        public string[] ReplaceKeys = Array.Empty<string>();
        public string[] ReplaceValues = Array.Empty<string>();
        public int NumChannels = 1;
        public int ModuleType = 1;
        public string header;
        public bool IsTemplate;
        public bool IsParameter = true;
        public string VerifyFile = "";
        public string VerifyRegex = "";
        public int mVerifyVersion = -1;
        public string share;
        public string template;
        public bool useApplicationVersion = false;

        public static bool WithConfigTransfer
        {
            get { return sWithConfigTransfer; }
            private set { sWithConfigTransfer = value; }
        }

        public bool NoConfigTransfer
        {
            get { return mNoConfigTransfer; }
            private set { mNoConfigTransfer = value; }
        }

        public string ConfigTransferName
        {
            get { return mConfigTransferName; }
            private set { mConfigTransferName = value; }
        }

        public int VerifyVersion
        {
            get
            {
                if (mVerifyVersion < 0 && useApplicationVersion && ApplicationVersion >= 0)
                    return ApplicationVersion;
                else
                    return mVerifyVersion;
            }
            set { mVerifyVersion = value; }
        }

        public string VerifyVersionString
        {
            get {
                if (VerifyVersion < 0)
                    return "-.-";
                else
                    return string.Format("{0}.{1}", VerifyVersion / 16, VerifyVersion % 16);
            }
        }

        public static DefineContent Factory(XmlNode iDefineNode)
        {
            DefineContent lResult = new();
            string lPrefix = iDefineNode.NodeAttr("prefix", "LOG");
            if (sDefines.TryGetValue(lPrefix, out DefineContent lDefine))
            {
                lResult = lDefine;
            }
            else
            {
                lResult.prefix = lPrefix;
                lResult.prefixDoc = iDefineNode.NodeAttr("prefixDoc", lPrefix);
                lResult.prefixSubmodule = iDefineNode.NodeAttr("isSubmoduleOf", lResult.prefixDoc);
                lResult.header = iDefineNode.NodeAttr("header");

                if (!int.TryParse(iDefineNode.NodeAttr("NumChannels"), out lResult.NumChannels)) lResult.NumChannels = 0;
                if (lResult.NumChannels > 0)
                {
                    // we add a config which replaces the old %N% macro
                    ProcessInclude.AddConfig($"{lPrefix}_N", lResult.NumChannels.ToString(), true);
                }
                if (!int.TryParse(iDefineNode.NodeAttr("KoOffset"), out lResult.KoOffset)) lResult.KoOffset = 1;
                if (!int.TryParse(iDefineNode.NodeAttr("KoSingleOffset"), out lResult.KoSingleOffset)) lResult.KoSingleOffset = 0;
                string lReplaceKeys = iDefineNode.NodeAttr("ReplaceKeys");
                string lReplaceValues = iDefineNode.NodeAttr("ReplaceValues");
                if (lReplaceKeys.Length > 0)
                {
                    lResult.ReplaceKeys = lReplaceKeys.Split(" ");
                    lResult.ReplaceValues = lReplaceValues.Split(" ");
                    if (lResult.ReplaceKeys.Length != lResult.ReplaceValues.Length)
                    {
                        Program.Message(true, "ReplaceKeys and ReplaceValues of op:define with prefix {0} need the same number of entries, but there are {1} keys and {2} values", lPrefix, lResult.ReplaceKeys.Length, lResult.ReplaceValues.Length);
                        lResult.ReplaceKeys = Array.Empty<string>();
                        lResult.ReplaceValues = Array.Empty<string>();
                    }
                }
                string lModuleType = iDefineNode.NodeAttr("ModuleType");
                if (!int.TryParse(lModuleType, out lResult.ModuleType) || lResult.ModuleType < 1 || lResult.ModuleType > 99)
                {
                    Program.Message(true, "ModuleType '{0}' of op:define with prefix {1} is invalid, it has to be a number between 1 and 99", lModuleType, lPrefix);
                    lResult.ModuleType = 1;
                }
                XmlNode lVerify = iDefineNode.FirstChild;
                while (lVerify != null && lVerify.NodeType != XmlNodeType.Element)
                    lVerify = lVerify.NextSibling;
                if (lVerify != null && lVerify.Name == "op:verify")
                {
                    lResult.VerifyFile = lVerify.NodeAttr("File");
                    lResult.VerifyRegex = lVerify.NodeAttr("Regex", "\\s\"version\":\\s\"(\\d{1,2}).(\\d{1,2}).*\",");
                    lResult.VerifyVersion = TemplateApplication.ParseNumberValue("ModuleVersion", lVerify.NodeAttr("ModuleVersion", "-1"));
                    // int.TryParse(lVerify.NodeAttr("ModuleVersion", "-1"), out lResult.VerifyVersion);
                }
                lResult.share = iDefineNode.NodeAttr("share");
                lResult.NoConfigTransfer = iDefineNode.NodeAttr("noConfigTransfer") == "true";
                lResult.ConfigTransferName = iDefineNode.NodeAttr("configTransferName");
                if (lResult.share.Contains("ConfigTransfer.share.xml"))
                {
                    lResult.NoConfigTransfer = true;
                    DefineContent.WithConfigTransfer = true;
                }
                lResult.useApplicationVersion = iDefineNode.NodeAttr("useApplicationVersion") == "true";
                lResult.template = iDefineNode.NodeAttr("template");
                lResult.IsParameter = false;
                lResult.IsTemplate = false;
                sDefines.Add(lPrefix, lResult);
            }
            return lResult;
        }

        public static DefineContent GetDefineContent(string iPrefix)
        {
            DefineContent lResult;
            lResult = sDefines.ContainsKey(iPrefix) ? sDefines[iPrefix] : Empty;
            return lResult;
        }

        public static bool ValidateDefines()
        {
            bool lResult = false;
            int[] lModuleTypes = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
            foreach (var lDefineEntry in sDefines)
            {
                DefineContent lDefine = lDefineEntry.Value;
                int lModuleTypeLen = lDefine.ModuleType.ToString().Length;
                int lModuleTypeIndex = lDefine.ModuleType < 10 ? lDefine.ModuleType : lDefine.ModuleType / 10;
                switch (lModuleTypes[lModuleTypeIndex])
                {
                    case 1:
                        if (lModuleTypeLen == 2)
                            Program.Message(true, "Inconsistent ModuleType definitions found: {0} and {1}. Use always 2-digit ModuleTypes except you know what you are doing!", lModuleTypeIndex, lDefine.ModuleType);
                        break;
                    case 2:
                        if (lModuleTypeLen == 1)
                            Program.Message(true, "Inconsistent ModuleType definitions found: {0}x and {0}. Use always 2-digit ModuleTypes except you know what you are doing!", lModuleTypeIndex);
                        break;
                    default:
                        lModuleTypes[lModuleTypeIndex] = lModuleTypeLen;
                        break;
                }
            }
            return lResult;
        }

        public static Dictionary<string, DefineContent> Defines()
        {
            return sDefines;
        }
    }
}

