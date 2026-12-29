using System.Globalization;
using System.Numerics;
using System.Text.RegularExpressions;
using System.Xml;

namespace OpenKNXproducer
{
    /// <summary>
    /// Checks of the resolved document. Each check is one method, data which is used by more than one check is
    /// provided by a property or field and calculated just once.
    /// </summary>
    class SanityChecks
    {
        private readonly CheckHelper mCheck = new();
        private readonly ProcessInclude mInclude;
        private readonly XmlDocument mXml;
        private readonly bool mWithVersions;
        private readonly bool mWithComments;

        // Node cache: all nodes by Id, filled by CheckIdUniqueness
        private readonly Dictionary<string, XmlNode> mIds = [];

        private Dictionary<string, List<XmlNode>> mNodesByAttribute;
        private XmlNodeList mComObjectNodes;
        private Dictionary<string, XmlNode> mComObjects;
        private Dictionary<string, XmlNode> mParameterTypes;
        private string mApplicationId;

        /// <param name="iWithVersions">Document contains op:version, Ids have to be in OpenKNX format</param>
        /// <param name="iWithComments">Add comments with the names of referenced parameters and communication objects</param>
        public SanityChecks(ProcessInclude iInclude, bool iWithVersions, bool iWithComments)
        {
            mInclude = iInclude;
            mXml = iInclude.GetDocument();
            mWithVersions = iWithVersions;
            mWithComments = iWithComments;
        }

        /// <summary>
        /// All elements with the given attribute. The document is huge, so it is searched just once for all these attributes
        /// </summary>
        private List<XmlNode> NodesWith(string iAttribute)
        {
            mNodesByAttribute ??= mXml.ElementsByAttribute("Id", "RefId", "ParamRefId", "AllocatorRefId", "BaseValue", "BaseOffset", "TextParameterRefId",
                "SourceParamRefRef", "TargetParamRefRef", "ParameterType", "SerialNumber", "HelpContext", "Icon");
            return mNodesByAttribute[iAttribute];
        }

        private XmlNodeList ComObjectNodes => mComObjectNodes ??= mXml.SelectNodes("//ComObject");

        // ComObjects by Id
        private Dictionary<string, XmlNode> ComObjects
        {
            get
            {
                if (mComObjects == null)
                {
                    mComObjects = [];
                    foreach (XmlNode lNode in ComObjectNodes)
                        mComObjects.TryAdd(lNode.NodeAttr("Id"), lNode);
                }
                return mComObjects;
            }
        }

        // ParameterTypes by Id
        private Dictionary<string, XmlNode> ParameterTypes
        {
            get
            {
                if (mParameterTypes == null)
                {
                    mParameterTypes = [];
                    foreach (XmlNode lNode in mXml.SelectNodes("//ParameterType[@Id]"))
                        if (!mParameterTypes.TryAdd(lNode.NodeAttr("Id"), lNode))
                            mCheck.WriteFail("ParameterType {0} is defined more than once", lNode.NodeAttr("Id"));
                }
                return mParameterTypes;
            }
        }

        private string ApplicationId => mApplicationId ??= mXml.RequiredNode(ProcessInclude.cApplicationProgramPath).ApplicationId();

        /// <summary>
        /// Executes all checks. The order is important: CheckIdUniqueness fills the node cache for the following checks,
        /// checks of references add comments and checks of values correct some values in the document
        /// </summary>
        /// <returns>false, if there was at least one error</returns>
        public bool Run()
        {
            Console.WriteLine("Sanity checks... ");
            if (!CheckProducerVersion()) return false;
            if (!CheckIdHomogeneity()) return false;
            CheckIdUniqueness();
            CheckParameterTypeIdSyntax();
            CheckRefSuffixUniqueness();
            CheckReferences("RefId");
            CheckReferences("ParamRefId");
            CheckReferences("AllocatorRefId");
            CheckReferences("BaseValue");
            CheckReferences("BaseOffset");
            CheckReferences("TextParameterRefId");
            CheckReferences("SourceParamRefRef", "-Source");
            CheckReferences("TargetParamRefRef", "-Target");
            CheckReferences("ParameterType");
            CheckUnions();
            CheckParameterNameUniqueness();
            CheckParameterValues();
            CheckParameterRefValues();
            CheckComObjectNameUniqueness();
            CheckComObjectNumberUniqueness();
            if (mCheck.CheckVersion("4.2.5"))
            {
                CheckComObjectSizes();
                CheckComObjectRefSizes();
            }
            CheckRefIdFitsToId();
            CheckRefRefKind();
            CheckIdNamespace();
            CheckIdFormat();
            CheckSerialNumber();
            CheckHelpContextIds();
            CheckIconIds();
            CheckBaggageFiles();
            CheckBaggageNames();
            CheckApplicationData();
            CheckMemorySize();
            CheckChannelNumber();
            CheckChannelInChannel();
            CheckUnusedConfig();
            CheckUnreplacedConfig();
            CheckScriptFunctions();
            CheckModuleVersions();
            HardwareConfig.WriteMessages(mCheck);
            WriteAdditionalMessages();

            // cleanup
            RemoveAllUnionNoWarnAttributes(mXml);
            RemoveAllParameterNoWarnAttributes(mXml);

            Console.WriteLine();
            return !mCheck.IsFail;
        }

        private bool CheckProducerVersion()
        {
            mCheck.Start("- Minimal required OpenKNXproducer version...");
            Version lCurrentVersion = typeof(Program).Assembly.GetName().Version;
            if (lCurrentVersion < mCheck.MinProducerVersion) 
                mCheck.WriteFail("This document requires at least OpenKNXproducer version {0}.{1}.{2}, but you are using version {3}.{4}.{5}. Please update OpenKNXproducer to process this document!", mCheck.MinProducerVersion.Major, mCheck.MinProducerVersion.Minor, mCheck.MinProducerVersion.Build, lCurrentVersion.Major, lCurrentVersion.Minor, lCurrentVersion.Build);
            mCheck.Finish();
            if (mCheck.IsFail)
            {
                Console.WriteLine();
                Console.WriteLine("No further check due to outdated OpenKNXproducer version!");
                Console.WriteLine();
                return false;
            }
            return true;
        }

        private bool CheckIdHomogeneity()
        {
            mCheck.Start("- Id-Homogeneity...");
            foreach (XmlNode lNode in NodesWith("Id"))
            {
                string lId = lNode.Attributes.GetNamedItem("Id").Value;
                if (lId.Contains("%AID%"))
                {
                    mCheck.WriteFail("There are includes with new '%AID%' and with old 'M-00FA_A-0001-01-0000' notation, this cannot be mixed. No further checks possible until this is solved!");
                    return false; // fail
                }
            }
            mCheck.Finish();
            return true;
        }

        private void CheckIdUniqueness()
        {
            mCheck.Start("- Id-Uniqueness...");
            foreach (XmlNode lNode in NodesWith("Id"))
            {
                string lId = lNode.Attributes.GetNamedItem("Id").Value;
                string lId2 = "";
                if (lId.Contains("_P-"))
                    lId2 = lId.Replace("_P-", "_UP-");
                else if (lId.Contains("_UP-"))
                    lId2 = lId.Replace("_UP-", "_P-");
                if (mIds.ContainsKey(lId))
                        mCheck.WriteFail("{0} is a duplicate Id in {1}", lId, lNode.NodeAttr("Name"));
                else if (lId2 != "" && mIds.ContainsKey(lId2))
                        mCheck.WriteFail("{0} is a duplicate Id (mixture of _P- and _UP-) in {1}", lId, lNode.NodeAttr("Name"));
                else
                        mIds.Add(lId, lNode);
            }
            mCheck.Finish();
        }

        private void CheckParameterTypeIdSyntax()
        {
            mCheck.Start("- ParameterType-Id-Syntax...");
            foreach (XmlNode lNode in NodesWith("Id"))
            {
                string lId = lNode.Attributes.GetNamedItem("Id").Value;
                int lPos = lId.IndexOf("_PT-", StringComparison.Ordinal);
                if (lPos > 0)
                {
                    string lPartId = lId[(lPos + 4)..];
                    lPos = lPartId.IndexOf("_EN-", StringComparison.Ordinal);
                    if (lPos < 0)
                        foreach (char lChar in "-_")
                            if (lPartId.Contains(lChar))
                                mCheck.WriteFail("{0} contains not allowed character {1} in {2} {3}", lId, lChar, lNode.Name, lNode.NodeAttr("Name"));
                }
            }
            mCheck.Finish();
        }

        private void CheckRefSuffixUniqueness()
        {
            mCheck.Start("- Id-R_Suffix-Uniqueness...");
            Dictionary<string, bool> lParameterSuffixes = new();
            Dictionary<string, bool> lComObjectSuffixes = new();
            foreach (XmlNode lNode in NodesWith("Id"))
            {
                string lId = lNode.Attributes.GetNamedItem("Id").Value;
                int lPos = lId.LastIndexOf("_R-", StringComparison.Ordinal);
                if (lId.Contains("_MD-")) lPos = 0;
                Dictionary<string, bool> lSuffixes = null;
                if (lPos > 0)
                {
                    if (lId[..lPos].Contains("_P-"))
                        lSuffixes = lParameterSuffixes;
                    else if (lId[..lPos].Contains("_O-"))
                        lSuffixes = lComObjectSuffixes;
                    if (lSuffixes != null)
                    {
                        string lSuffix = lId.Substring(lPos + 3);
                        if (lSuffixes.ContainsKey(lSuffix))
                            mCheck.WriteFail("{0} is a duplicate _R-Suffix in {1}", lId, lNode.Name);
                        else
                            lSuffixes.Add(lSuffix, false);
                    }
                }
            }
            mCheck.Finish();
        }

        /// <summary>
        /// All values of the given attribute have to be a defined Id
        /// </summary>
        private void CheckReferences(string iAttribute, string iCommentSuffix = "")
        {
            mCheck.Start($"- {iAttribute}-Integrity...");
            foreach (XmlNode lNode in NodesWith(iAttribute))
            {
                if (lNode.Name == "Manufacturer") continue; // is not defined in the document
                string lId = lNode.NodeAttr(iAttribute);
                if (!mIds.ContainsKey(lId))
                    mCheck.WriteFail("{0} is referenced in {1} {2}, but not defined", lId, lNode.Name, lNode.NodeAttr("Name"));
                else if (iAttribute != "ParameterType")
                    CreateComment(mXml, lNode, lId, iCommentSuffix);
            }
            mCheck.Finish();
        }

        private void CheckUnions()
        {
            mCheck.Start("- Union-Integrity...");
            XmlNodeList lNodes = mXml.SelectNodes("//Union");
            List<UnionRange> lRanges = []; // all Unions which are checked for overlaps
            for (int lUnionCount = 0; lUnionCount < lNodes.Count; lUnionCount++)
            {
                XmlNode lNode = lNodes[lUnionCount];
                if (!lNode.HasChildNodes)
                {
                    // an empty Union has no Memory definition, this was always reported just after a Union with content
                    if (lRanges.Count > 0) GetUnionOffset(mCheck, lNode);
                    continue;
                }
                // add a comment with union number for orientation within debug document
                XmlNode lComment = mXml.CreateComment($" Union {lUnionCount} ");
                lNode.InsertBefore(lComment, lNode.FirstChild);
                int lSize = GetUnionSize(mCheck, lNode);

                // first check parameter overlap in this union, starting with producer 4.2.5
                if (mCheck.CheckVersion("4.2.5"))
                    CheckParameterOverlap(mCheck, lNode, lSize * 8, lUnionCount);

                GetUnionRange(mCheck, lNode, out int lCurrentOffset, out int lCurrentEnd);
                if (lSize < lCurrentEnd - lCurrentOffset)
                    if (mCheck.CheckVersion("3.13.0"))
                        mCheck.WriteFail("The Parameters of Union {3} (SizeInBit=\"{0}\" / Offset=\"{1}\") takes '{2}' bits, which is larger than the defined size {0}", lSize * 8, lCurrentOffset, (lCurrentEnd - lCurrentOffset) * 8, lUnionCount);
                    else
                        mCheck.WriteWarn(9, "The Parameters of Union {3} (SizeInBit=\"{0}\" / Offset=\"{1}\") takes '{2}' bits, which is larger than the defined size {0}", lSize * 8, lCurrentOffset, (lCurrentEnd - lCurrentOffset) * 8, lUnionCount);
                    
                if (!GetNoWarnAttribute(lNode))
                    lRanges.Add(new UnionRange(lNode, lUnionCount, lCurrentOffset, lCurrentEnd));
            }
            CheckUnionOverlap(lRanges);
            mCheck.Finish();
        }

        /// <summary>
        /// Memory which is occupied by the Parameters of a Union: [Start, End)
        /// </summary>
        private record UnionRange(XmlNode Node, int Number, int Start, int End);

        /// <summary>
        /// Report all pairs of Unions which are using the same memory. Unions of a document are not sorted by Offset
        /// </summary>
        private void CheckUnionOverlap(List<UnionRange> iRanges)
        {
            List<(UnionRange First, UnionRange Second)> lOverlaps = [];
            // Offsets are just comparable within the same segment and with the same BaseOffset (Unions of modules)
            foreach (var lGroup in iRanges.Where(lRange => lRange.End > lRange.Start).GroupBy(lRange => GetUnionSegment(lRange.Node)))
            {
                List<UnionRange> lSorted = [.. lGroup.OrderBy(lRange => lRange.Start)];
                for (int lIndex = 0; lIndex < lSorted.Count; lIndex++)
                {
                    UnionRange lRange = lSorted[lIndex];
                    for (int lNext = lIndex + 1; lNext < lSorted.Count && lSorted[lNext].Start < lRange.End; lNext++)
                    {
                        UnionRange lOther = lSorted[lNext];
                        lOverlaps.Add(lRange.Number < lOther.Number ? (lRange, lOther) : (lOther, lRange));
                    }
                }
            }
            // messages are written in the order of the document
            foreach (var (lFirst, lSecond) in lOverlaps.OrderBy(lPair => lPair.First.Number).ThenBy(lPair => lPair.Second.Number))
            {
                int lBytes = Math.Min(lFirst.End, lSecond.End) - Math.Max(lFirst.Start, lSecond.Start);
                mCheck.WriteWarn(9, "Union {5} (SizeInBit=\"{0}\" / Offset=\"{1}\") is overlapping ({2} Bytes) with Union {6} (SizeInBit=\"{3}\" / Offset=\"{4}\")", lFirst.Node.NodeAttr("SizeInBit"), lFirst.Start, lBytes, lSecond.Node.NodeAttr("SizeInBit"), lSecond.Start, lFirst.Number, lSecond.Number);
            }
        }

        private static (string, string) GetUnionSegment(XmlNode iNode)
        {
            XmlNode lMemory = iNode["Memory"];
            return (lMemory?.NodeAttr("CodeSegment"), lMemory?.NodeAttr("BaseOffset"));
        }

        private static int GetUnionSize(CheckHelper iCheck, XmlNode iNode)
        {
            bool lSuccess = int.TryParse(iNode.NodeAttr("SizeInBit"), out int lSize);
            if (!lSuccess || lSize == 0)
                iCheck.WriteFail("Union has invalid SizeInBit value '{0}'", iNode.NodeAttr("SizeInBit"));
            if (lSize % 8 != 0)
                iCheck.WriteWarn(9, "Union SizeInBit '{0}' is not byte aligned", iNode.NodeAttr("SizeInBit"));
            return lSize / 8;
        }

        private static int GetUnionOffset(CheckHelper iCheck, XmlNode iNode)
        {
            XmlNode lMemory = iNode["Memory"];
            if (lMemory == null)
            {
                iCheck.WriteFail("Found Union without Memory definition");
                return 0;
            }
            bool lSuccess = int.TryParse(lMemory.NodeAttr("Offset"), out int lOffset);
            if (!lSuccess)
                iCheck.WriteFail("Found Union with invalid Memory.Offset value '{0}'", lMemory.NodeAttr("Offset"));
            if (lMemory.NodeAttr("BitOffset") != "0")
                iCheck.WriteWarn(9, "Found Union with BitOffset != '0'! Be careful, there is no producer support (checks, calculations) for Unions with unaligned BitOffset");
            return lOffset;
        }

        private static void GetUnionRange(CheckHelper iCheck, XmlNode iNode, out int oOffsetStart, out int oOffsetEnd)
        {
            oOffsetStart = GetUnionOffset(iCheck, iNode);
            int lMaxSize = 0;
            XmlNodeList lParameters = iNode.SelectNodes("Parameter");
            foreach (XmlNode lParameter in lParameters)
            {
                bool lSuccess = int.TryParse(lParameter.NodeAttr("Offset"), out int lParamOffset);
                if (!lSuccess)
                    iCheck.WriteFail("Found Union Parameter '{0}' with invalid Offset value '{1}'", lParameter.NodeAttr("Name"), lParameter.NodeAttr("Offset"));
                int lParamSize = ProcessInclude.CalcParamSize(lParameter, true);
                if (lParamOffset + lParamSize > lMaxSize)
                    lMaxSize = lParamOffset + lParamSize;
            }
            oOffsetEnd = oOffsetStart + lMaxSize;
        }

        private static void CheckParameterOverlap(CheckHelper iCheck, XmlNode iNode, int iSizeInBit, int iUnionCount)
        {
            int lOffsetStart = GetUnionOffset(iCheck, iNode);
            BigInteger lUnionBitfield = new(0);
            List<ParameterBucket> lBucketsOk = [];
            List<ParameterBucket> lBucketsOverlap = [];
            List<ParameterBucket> lBucketsMerged = [];
            XmlNodeList lParameters = iNode.SelectNodes("Parameter");

            // speedup: we first find if the union has any overlapping Parameters
            foreach (XmlNode lParameter in lParameters)
            {
                ParameterBucket lBucket = new(lParameter, iCheck);
                if (lBucket.Valid) {
                    if ((lBucket.BitField & lUnionBitfield) > 0) {
                        lBucketsOverlap.Add(lBucket);
                    } else {
                        lBucketsOk.Add(lBucket);
                    }
                    lUnionBitfield |= lBucket.BitField;
                }
            }

            // in case there are overlapping parameters, we group them to ParameterBuckets
            // first we group overlapping parameters
            ParameterBucket.Merge(lBucketsOverlap, out lBucketsMerged);
            // second we check again if any of the OK parameters overlap now with the new groups
            foreach (ParameterBucket lBucket in lBucketsMerged)
            {
                lBucket.Merge(lBucketsOk);
            }
            // third we merge also all newly added ok buckets with all other buckets
            bool lMerged = false;
            do
            {
                lMerged = ParameterBucket.Merge(lBucketsMerged, out lBucketsOverlap);
                lBucketsMerged = lBucketsOverlap;
            } 
            while (lMerged);
            // finally we log all buckets
            for (int lCount = 0; lCount < lBucketsMerged.Count; lCount++)
            {
                lBucketsMerged[lCount].WriteCheck(iCheck, lOffsetStart, iSizeInBit, lCount + 1, iUnionCount);
            }
        }

        private void CheckParameterNameUniqueness()
        {
            mCheck.Start("- Parameter-Name-Uniqueness...");
            XmlNodeList lNodes = mXml.SelectNodes("//Parameter[@Name]");
            Dictionary<string, bool> lParameterNames = new Dictionary<string, bool>();
            foreach (XmlNode lNode in lNodes)
            {
                string lName = lNode.Attributes.GetNamedItem("Name").Value;
                if (lParameterNames.ContainsKey(lName))
                    mCheck.WriteFail("{0} is a duplicate Name in Parameter '{1}'", lName, lNode.NodeAttr("Text"));
                else
                    lParameterNames.Add(lName, true);
            }
            mCheck.Finish();
        }

        private void CheckParameterValues()
        {
            mCheck.Start("- Parameter-Value-Integrity...");
            XmlNodeList lNodes = mXml.SelectNodes("//Parameter");
            foreach (XmlNode lNode in lNodes)
            {
                // we add the node to parameter cache
                string lNodeId = lNode.NodeAttr("Id");
                string lMessage = string.Format("Parameter {0}", lNode.NodeAttr("Name"));
                XmlNode lParameterAttr = lNode.Attributes.GetNamedItem("Value");
                if (lParameterAttr == null)
                {
                    mCheck.WriteFail("{0} has no Value attribute", lMessage);
                }
                else
                {
                    lParameterAttr.Value = CheckParameterValueIntegrity(lNode, lParameterAttr.Value, lMessage);
                }
            }
            mCheck.Finish();
        }

        private void CheckParameterRefValues()
        {
            bool lSkipTest = false;
            mCheck.Start("- ParameterRef-Value-Integrity...");
            XmlNodeList lNodes = mXml.SelectNodes("//ParameterRef[@Value]");
            foreach (XmlNode lNode in lNodes)
            {
                // find parameter
                XmlNode lParameterNode = GetNodeById(mXml, lNode.NodeAttr("RefId"));
                if (lParameterNode == null)
                {
                    lSkipTest = true;
                    break;
                }
                string lMessage = string.Format("ParameterRef {0}, referencing Parameter {1},", lNode.NodeAttr("Id"), lParameterNode.NodeAttr("Name"));
                XmlNode lParameterRefValueAttr = lNode.Attributes.GetNamedItem("Value");
                lParameterRefValueAttr.Value = CheckParameterValueIntegrity(lParameterNode, lParameterRefValueAttr.Value, lMessage);
            }
            if (lSkipTest)
                mCheck.WriteFail("Test not possible due to Errors in ParameterRef definitions (sove above problems first)");
            mCheck.Finish();
        }

        /// <summary>
        /// Checks the ParameterType of a parameter and whether the value fits to this type
        /// </summary>
        /// <param name="iMessage">Describes the checked node in messages</param>
        /// <returns>The value in the notation necessary for knxprod</returns>
        private string CheckParameterValueIntegrity(XmlNode iParameterNode, string iValue, string iMessage)
        {
            // has to be first: this reports ParameterTypes which are defined more than once
            Dictionary<string, XmlNode> lParameterTypes = ParameterTypes;
            string lParameterTypeId = iParameterNode.NodeAttr("ParameterType");
            if (lParameterTypeId == "")
            {
                mCheck.WriteFail("Parameter {0} has no ParameterType attribute", iParameterNode.NodeAttr("Name"));
                return iValue;
            }
            // a missing ParameterType is already reported by ParameterType-Integrity
            if (!lParameterTypes.TryGetValue(lParameterTypeId, out XmlNode lParameterType)) return iValue;

            // get first child ignoring comments
            XmlNode lType = lParameterType.FirstChild;
            while (lType != null && lType.NodeType != XmlNodeType.Element) lType = lType.NextSibling;
            if (lType == null)
            {
                mCheck.WriteFail("ParameterType {0} does not contain a type definition", lParameterType.NodeAttr("Name"));
                return iValue;
            }

            switch (lType.Name)
            {
                case "TypeNumber":
                    CheckNumberValue(lParameterType, lType, iValue, iMessage);
                    break;
                case "TypeRestriction":
                    CheckRestrictionValue(lParameterTypeId, lType, iValue, iMessage);
                    break;
                case "TypeText":
                    CheckTextValue(lType, iValue, iMessage);
                    break;
                case "TypeIPAddress":
                    CheckIpAddressValue(iValue);
                    break;
                case "TypeFloat":
                    return CheckFloatValue(iValue, iMessage);
                case "TypeColor":
                    return CheckColorValue(iValue, iMessage);
                case "TypePicture":
                case "TypeDate":
                case "TypeRawData":
                    // values are not checked and there is no SizeInBit attribute
                    break;
                default:
                    // values are not checked, but SizeInBit
                    GetNumberOfValues(lType, iMessage);
                    break;
            }
            return iValue;
        }

        private void CheckNumberValue(XmlNode iParameterType, XmlNode iType, string iValue, string iMessage)
        {
            long lNumberOfValues = GetNumberOfValues(iType, iMessage);
            if (int.TryParse(iType.NodeAttr("SizeInBit"), out int lSizeInBit) && lSizeInBit is < 1 or > 32)
            {
                // this was not detected before producer 4.5.0
                const string lMessage = "SizeInBit of ParameterType {0} has to be between 1 and 32, value is '{1}'";
                object[] lParams = [iParameterType.NodeAttr("Name"), lSizeInBit];
                if (mCheck.CheckVersion("4.5.0"))
                    mCheck.WriteFail(lMessage, lParams);
                else
                    mCheck.WriteWarn(12, lMessage, lParams);
            }
            long lValue = ParseNumber("Value", iValue, iMessage);
            long lMin = ParseNumber("MinInclusive", iType.Attributes["minInclusive"]?.Value, iMessage);
            long lMax = ParseNumber("MaxInclusive", iType.Attributes["maxInclusive"]?.Value, iMessage);

            switch (iType.NodeAttr("Type"))
            {
                case "unsignedInt":
                    if (lMin < 0)
                        mCheck.WriteFail("MinInclusive of {0} cannot be smaller than 0, value is '{1}'", iMessage, lMin);
                    CheckMaxInclusive(iParameterType, iType, lMax, lNumberOfValues, iMessage);
                    break;

                case "signedInt":
                    if (lMin < -(lNumberOfValues / 2))
                        mCheck.WriteFail("MinInclusive of {0} cannot be smaller than {1}, value is '{2}'", iMessage, -(lNumberOfValues / 2), lMin);
                    CheckMaxInclusive(iParameterType, iType, lMax, lNumberOfValues / 2, iMessage);
                    break;
            }
            if (lValue < lMin)
                mCheck.WriteWarn(4, "Value of {0} cannot be smaller than MinInclusive {1}, value is '{2}'", iMessage, lMin, iValue);
            if (lValue > lMax)
                mCheck.WriteWarn(5, "Value of {0} cannot be greater than MaxInclusive {1}, value is '{2}'", iMessage, lMax, iValue);
        }

        /// <param name="iLimit">First value which is too large</param>
        private void CheckMaxInclusive(XmlNode iParameterType, XmlNode iType, long iMax, long iLimit, string iMessage)
        {
            if (iMax > iLimit)
                mCheck.WriteFail("MaxInclusive of {0} cannot be greater than {1}, value is '{2}'", iMessage, iLimit - 1, iMax);
            else if (iMax == iLimit)
                ReportMaxInclusiveExceeded(iParameterType, iType, iMax);
        }

        /// <summary>
        /// MaxInclusive is exactly one too large, this was not detected before producer 4.5.0.
        /// The message contains just the ParameterType, so it is written once and not for each parameter
        /// </summary>
        private void ReportMaxInclusiveExceeded(XmlNode iParameterType, XmlNode iType, long iMax)
        {
            const string lMessage = "MaxInclusive of ParameterType {0} (SizeInBit=\"{1}\", {2}) cannot be greater than {3}, value is '{4}'";
            object[] lParams = [iParameterType.NodeAttr("Name"), iType.NodeAttr("SizeInBit"), iType.NodeAttr("Type"), iMax - 1, iMax];
            if (mCheck.CheckVersion("4.5.0"))
                mCheck.WriteFail(lMessage, lParams);
            else
                mCheck.WriteWarn(11, lMessage, lParams);
        }

        private void CheckRestrictionValue(string iParameterTypeId, XmlNode iType, string iValue, string iMessage)
        {
            long lNumberOfValues = GetNumberOfValues(iType, iMessage);
            bool lFound = false;
            int lMaxEnumValue = -1;
            foreach (XmlNode lEnumeration in iType.ChildNodes)
            {
                if (lEnumeration.Name != "Enumeration") continue;
                string lEnumValue = lEnumeration.NodeAttr("Value");
                if (lEnumValue == iValue) lFound = true;
                if (int.TryParse(lEnumValue, out int lNumber))
                    lMaxEnumValue = Math.Max(lMaxEnumValue, lNumber);
                else
                    mCheck.WriteFail("Enum Value of {2} in {0} cannot be converted to an int, value is '{1}'", iMessage, lEnumValue, iParameterTypeId);
            }
            if (!lFound)
                mCheck.WriteFail("Value of {0} is not contained in enumeration {2}, value is '{1}'", iMessage, iValue, iParameterTypeId);
            if (lMaxEnumValue >= lNumberOfValues)
                mCheck.WriteFail("Max Enum Value of {0} can not be greater than {2}, value is '{1}'", iMessage, lMaxEnumValue, lNumberOfValues - 1);
        }

        private void CheckTextValue(XmlNode iType, string iValue, string iMessage)
        {
            int lMaxLength = TryGetSizeInBit(iType, iMessage, out int lSizeInBit) ? lSizeInBit / 8 : 0;
            if (iValue.Length > lMaxLength)
                mCheck.WriteFail("String Length of {0} can not be greater than {2}, length is '{1}'", iMessage, iValue.Length, lMaxLength);
        }

        private void CheckIpAddressValue(string iValue)
        {
            if (FastRegex.IpAddress().IsMatch(iValue)) return;

            // values like 300.1.1.1 or 1.2.3.4.5 were not detected before producer 4.5.0
            const string lMessage = "Value {0} for IPAddress is not in the expected format xxx.xxx.xxx.xxx";
            if (mCheck.CheckVersion("4.5.0") || !FastRegex.IpAddressBefore450().IsMatch(iValue))
                mCheck.WriteFail(lMessage, iValue);
            else
                mCheck.WriteWarn(13, lMessage, iValue);
        }

        /// <returns>The value in scientific notation</returns>
        private string CheckFloatValue(string iValue, string iMessage)
        {
            //TODO check value
            if (double.TryParse(iValue, NumberStyles.Float, CultureInfo.InvariantCulture, out double lValue) && !iValue.Contains(','))
                return lValue.ToString("E15", CultureInfo.InvariantCulture);
            mCheck.WriteFail("Value of {0} cannot be converted to a float, value is '{1}'", iMessage, iValue);
            return iValue;
        }

        /// <returns>The value with a preceding '#'</returns>
        private string CheckColorValue(string iValue, string iMessage)
        {
            string lValue = iValue;
            if (!iValue.StartsWith('#') && iValue.Length == 6)
            {
                mCheck.WriteWarn(6, "Value of {0} should be preceded by a '#' character, this is corrected by OpenKNXproducer in knxprod", iMessage);
                lValue = '#' + iValue;
            }
            if (lValue.Length != 7 || !int.TryParse(lValue[1..], NumberStyles.HexNumber, CultureInfo.InvariantCulture, out _))
                mCheck.WriteFail("Value of {0} should be a color in hex format #RRGGBB, but is {1}", iMessage, iValue);
            return lValue;
        }

        /// <returns>The number or 0, if the conversion was not possible</returns>
        private long ParseNumber(string iTitle, string iNumber, string iMessage)
        {
            if (!long.TryParse(iNumber, out long lResult))
                mCheck.WriteFail("{0} of {1} cannot be converted to a number, value is '{2}'", iTitle, iMessage, iNumber ?? "empty");
            return lResult;
        }

        private bool TryGetSizeInBit(XmlNode iType, string iMessage, out int oSizeInBit)
        {
            string lSizeInBit = iType.Attributes["SizeInBit"]?.Value;
            bool lResult = int.TryParse(lSizeInBit, out oSizeInBit);
            if (!lResult)
                mCheck.WriteFail("SizeInBit of {0} cannot be converted to a number, value is '{1}'", iMessage, lSizeInBit ?? "empty");
            return lResult;
        }

        /// <returns>How many different values fit into SizeInBit, 0 if SizeInBit is missing or wrong</returns>
        private long GetNumberOfValues(XmlNode iType, string iMessage)
        {
            if (!TryGetSizeInBit(iType, iMessage, out int lSizeInBit)) return 0;
            // the result does not fit into a long anymore, but such big sizes are allowed for some types
            if (lSizeInBit >= 63) return long.MaxValue;
            return Convert.ToInt64(Math.Pow(2, lSizeInBit));
        }

        private void CheckComObjectNameUniqueness()
        {
            mCheck.Start("- ComObject-Name-Uniqueness...");
            Dictionary<string, bool> lKoNames = new Dictionary<string, bool>();
            foreach (XmlNode lNode in ComObjectNodes)
            {
                string lName = lNode.Attributes.GetNamedItem("Name")?.Value;
                if (lName == null)
                {
                    mCheck.WriteFail("ComObject {0} has no Name attribute", lNode.NodeAttr("Id"));
                    continue;
                }
                if (lKoNames.ContainsKey(lName))
                    mCheck.WriteFail("{0} is a duplicate Name in ComObject number {1}", lName, lNode.NodeAttr("Number"));
                else
                    lKoNames.Add(lName, true);
            }
            mCheck.Finish();
        }

        private void CheckComObjectNumberUniqueness()
        {
            mCheck.Start("- ComObject-Number-Uniqueness...");
            Dictionary<int, bool> lKoNumbers = new Dictionary<int, bool>();
            foreach (XmlNode lNode in ComObjectNodes)
            {
                int lNumber = 0;
                bool lIsInt = int.TryParse(lNode.NodeAttr("Number"), out lNumber);
                if (lIsInt)
                {
                    if (lNumber == 0)
                        mCheck.WriteFail("ComObject Number 0 is not allowed in ComObject with name {1}", lNumber, lNode.NodeAttr("Name"));
                    else if (!lKoNumbers.TryAdd(lNumber, true))
                        mCheck.WriteFail("{0} is a duplicate Number in ComObject with name {1}", lNumber, lNode.NodeAttr("Name"));
                }
                else
                    mCheck.WriteFail("ComObject.Number is not an Integer in ComObject with name {0}", lNode.NodeAttr("Name"));
            }
            mCheck.Finish();
        }

        private void CheckComObjectSizes()
        {
            mCheck.Start("- ComObject-ObjectSize-Integrity...");
            foreach (XmlNode lNode in ComObjectNodes)
            {
                string lObjectSize = lNode.NodeAttr("ObjectSize");
                string lDatapointType = lNode.NodeAttr("DatapointType");
                if (!CheckComObjectSize(lObjectSize, lDatapointType))
                    ReportComObjectSize(lObjectSize, lDatapointType, $"ComObject '{lNode.NodeAttr("Name")}': ObjectSize '{lObjectSize}' does not fit with DatePointType '{lDatapointType}'");
            }
            mCheck.Finish();
        }

        private void CheckComObjectRefSizes()
        {
            mCheck.Start("- ComObjectRef-ObjectSize-Integrity...");
            XmlNodeList lNodes = mXml.SelectNodes("//ComObjectRef[@DatapointType or @ObjectSize]");
            foreach (XmlNode lNode in lNodes)
            {
                string lObjectSize = lNode.NodeAttr("ObjectSize");
                string lDatapointType = lNode.NodeAttr("DatapointType");
                string lRefId = lNode.NodeAttr("RefId");
                // a missing ComObject is already reported by RefId-Integrity
                if (!ComObjects.TryGetValue(lRefId, out XmlNode lComObject)) continue;
                if (string.IsNullOrEmpty(lObjectSize))
                {
                    // we get the Size from according ComObject
                    lObjectSize = lComObject.NodeAttr("ObjectSize");
                }
                if (string.IsNullOrEmpty(lDatapointType))
                {
                    // we get the Size from according ComObject
                    lDatapointType = lComObject.NodeAttr("DatapointType");
                }
                if (!CheckComObjectSize(lObjectSize, lDatapointType))
                    ReportComObjectSize(lObjectSize, lDatapointType, $"ComObjectRef '{lNode.NodeAttr("Id")}': ObjectSize '{lObjectSize}' does not fit with DatePointType '{lDatapointType}' (one might me derived from ComObject {lComObject.NodeAttr("Name")})");
            }
            mCheck.Finish();
        }

        /// <summary>
        /// A DPT without subtype was also found as part of another one (DPT-1 in DPT-12) before producer 4.5.0,
        /// so the wrong size was not detected
        /// </summary>
        private void ReportComObjectSize(string iObjectSize, string iDatapointType, string iMessage)
        {
            bool lIsPartOfOtherDpt = sValidDptSizes.TryGetValue(iObjectSize, out string lValidDpts)
                && (lValidDpts.Contains(iDatapointType) || cDptsWithAnySize.Contains(iDatapointType));
            if (mCheck.CheckVersion("4.5.0") || !lIsPartOfOtherDpt)
                mCheck.WriteFail(iMessage);
            else
                mCheck.WriteWarn(14, iMessage);
        }

        private const string cDptsWithAnySize = "DPT-24, DPT-28,";

        private static readonly Dictionary<string, string> sValidDptSizes = new()
        {
            { "1 Bit", "DPT-1," },
            { "2 Bit", "DPT-2, DPT-23," },
            { "4 Bit", "DPT-3," },
            { "1 Byte", "DPT-4, DPT-5, DPT-6, DPT-17, DPT-18, DPT-20, DPT-21, DPT-25, DPT-26, DPT-236, DPT-238," },
            { "2 Bytes", "DPT-7, DPT-8, DPT-9, DPT-22, DPT-207, DPT-217, DPT-234, DPT-237, DPT-244, DPT-246," },
            { "3 Bytes", "DPT-10, DPT-11, DPT-30, DPT-206, DPT-225, DPT-232, DPT-240, DPT-250, DPT-254," },
            { "4 Bytes", "DPT-12, DPT-13, DPT-14, DPT-15, DPT-27, DPT-241, DPT-253," },
            { "5 Bytes", "DPT-248, DPT-252," },
            { "6 Bytes", "DPT-219, DPT-222, DPT-229, DPT-235, DPT-242, DPT-245, DPT-249, DPT-251," },
            { "7 Bytes", "DPT-272," },
            { "8 Bytes", "DPT-19, DPT-29, DPT-230, DPT-255, DPT-273, DPT-275, DPT-288," },
            { "12 Bytes", "DPT-247," },
            { "14 Bytes", "DPT-16," },
            { "16 Bytes", "DPT-285," }
        };

        private static bool CheckComObjectSize(string iObjectSize, string iDatapointType)
        {
            if (string.IsNullOrEmpty(iDatapointType)) return true; // nothing to check

            string lDpt = iDatapointType;
            if (lDpt.StartsWith("DPST", StringComparison.Ordinal))
            {
                int lPos = lDpt.LastIndexOf('-');
                if (lPos > 0) lDpt = lDpt[..lPos]; // DPST-1-1 -> DPST-1
                lDpt = lDpt.Replace("DPST", "DPT");
            }
            lDpt += ','; // otherwise DPT-1 is also found in DPT-12
            if (cDptsWithAnySize.Contains(lDpt)) return true;
            if (!sValidDptSizes.ContainsKey(iObjectSize)) return false; // unknown size
            return sValidDptSizes[iObjectSize].Contains(lDpt);
        }

        private void CheckRefIdFitsToId()
        {
            mCheck.Start("- RefId-Id-Comparison...");
            XmlNodeList lNodes = mXml.SelectNodes("//ParameterRef|//ComObjectRef");
            Regex regex = FastRegex.ParamAndComobjectRef();
            foreach (XmlNode lNode in lNodes)
            {
                string lId = lNode.NodeAttr("Id");
                string lRefId = lNode.NodeAttr("RefId");
                if (lNode.Attributes["Id"] == null)
                    mCheck.WriteFail("{0} with RefId {1} has no Id attribute", lNode.Name, lRefId);
                if (lNode.Attributes["RefId"] == null)
                    mCheck.WriteFail("{0} {1} has no RefId attribute", lNode.Name, lId);
                string[] lIds = regex.Split(lId);
                string[] lRefIds = regex.Split(lRefId);
                // incomplete Ids are reported by Id-Format and RefId-Integrity
                if (lIds.Length < 5 || lRefIds.Length < 3) continue;
                if (lIds[2].Length == 7 && lIds[4].Length == 9 && lRefIds[2].Length == 7)
                {
                    // seems to be OpenKNX naming convention
                    if (lIds[2] != lRefIds[2])
                    {
                        if (lNode.NodeAttr("op:noerror") == "true")
                        {
                            // this is an exception, no error
                            mCheck.WriteWarn(7, "{0} {1}: The first Id-Part {2}{3} should fit to the RefId-Part {2}{4} (OpenKNX naming convention)", lNode.Name, lId, lIds[1], lIds[2], lRefIds[2]);
                            lNode.Attributes.RemoveNamedItem("op:noerror");
                        }
                        else
                        {
                            mCheck.WriteFail("{0} {1}: The first Id-Part {2}{3} should fit to the RefId-Part {2}{4} (OpenKNX naming convention)", lNode.Name, lId, lIds[1], lIds[2], lRefIds[2]);
                        }
                    } 
                }
            }
            mCheck.Finish();
        }

        private void CheckRefRefKind()
        {
            mCheck.Start("- RefId-RefRef-Comparison...");
            XmlNodeList lNodes = mXml.SelectNodes("//ParameterRefRef|//ComObjectRefRef");
            Regex regex1 = FastRegex.ParamAndComobjectRefRef();
            foreach (XmlNode lNode in lNodes)
            {
                string lId = lNode.NodeAttr("RefId");
                if (lNode.Name == "ParameterRefRef")
                {
                    if (!regex1.IsMatch(lId))
                        mCheck.WriteFail("{0} {1}: Referenced Id is not a Parameter", lNode.Name, lId);
                }
                else if (lNode.Name == "ComObjectRefRef")
                {
                    if (!lId.Contains("_O-"))
                        mCheck.WriteFail("{0} {1}: Referenced Id is not a ComObject", lNode.Name, lId);
                }
            }
            mCheck.Finish();
        }

        private void CheckIdNamespace()
        {
            mCheck.Start("- Id-Namespace...");
            string lRefNs = ApplicationId; //.Replace("M-00FA_A", "");
            if (lRefNs.StartsWith("M-", StringComparison.Ordinal) && lRefNs.Length > 8) lRefNs = lRefNs.Substring(8);
            // check all nodes according to refid
            Regex regex3 = FastRegex.IdNamespace();
            // each match starts with a dash, this includes also Ids of Hardware
            foreach (XmlAttribute lNode in mXml.AttributesWith("-"))
            {
                if (lNode.Value != null && !HardwareGenerator.IsUserText(lNode))
                {
                    var lMatch = regex3.Match(lNode.Value);
                    if (lMatch.Success)
                    {
                        if (lMatch.Value != lRefNs)
                        {
                            XmlElement lElement = lNode.OwnerElement;
                            mCheck.WriteFail("{0} of node {2} {3} is in a different namespace than application namespace {1}", lMatch.Value, lRefNs, lElement.Name, lElement.NodeAttr("Name"));
                        }
                    }
                }
            }
            mCheck.Finish();
        }

        private void CheckIdFormat()
        {
            mCheck.Start("- Id-Format...");
            // An id has to fulfill a specific format
            string lIdPart = "";
            foreach (var lKeyValuePair in mIds)
            {
                string lId = lKeyValuePair.Key;
                string lIdMatch = "";
                string lIdMatchReadable = "";
                lId = lId.Replace(ApplicationId, "");
                // remove module prefixes
                if (lId.StartsWith("_MD-", StringComparison.Ordinal))
                {
                    var lUnderscoreIndex = lId.IndexOf('_', 3);
                    if (lUnderscoreIndex > 0)
                        lId = lId[lUnderscoreIndex..];
                }
                XmlNode lElement = lKeyValuePair.Value;
                switch (lElement.Name)
                {
                    case "Parameter":
                        if (lElement.ParentNode.Name == "Union")
                        {
                            lIdPart = "_UP-";
                        }
                        else
                        {
                            lIdPart = "_P-";
                        }
                        lIdMatch = lIdPart + @"[1-3]?\d\d{6}";
                        lIdMatchReadable = lIdPart + "tcccnnn$";
                        break;
                    case "ComObject":
                        lIdPart = "_O-";
                        lIdMatch = lIdPart + @"[1-3]?\d\d{6}";
                        lIdMatchReadable = lIdPart + "tcccnnn$";
                        break;
                    case "ParameterType":
                        lIdPart = "_PT-";
                        break;
                    case "Enumeration":
                        lIdPart = "_PT-";
                        string pt_id = "";
                        XmlNode lSubElement = lElement.ParentNode;
                        if (lSubElement != null) lSubElement = lSubElement.ParentNode;
                        if (lSubElement != null) pt_id = lSubElement.NodeAttr("Id");
                        if (pt_id != "") lIdPart = pt_id[pt_id.IndexOf("_PT-", StringComparison.Ordinal)..] + "_EN-"; // + lElement.Attributes["Value"].Value; don't check the value, ETS accepts anyway.
                        break;
                    case "ParameterRef":
                    case "ComObjectRef":
                        lIdPart = "_R-";
                        if (lId.Contains(lIdPart)) lIdPart = "";
                        lIdMatch = @"([1-3]?\d\d{6})_R-\1\d\d$";
                        lIdMatchReadable = "tcccnnn_R-tcccnnnrr";
                        break;
                    case "ParameterBlock":
                        lIdPart = "_PB-";
                        break;
                    case "ParameterSeparator":
                        lIdPart = "_PS-";
                        break;
                    case "Channel":
                        lIdPart = "_CH-";
                        break;
                    case "Row":
                        lIdPart = "_R-";
                        if (lId.Contains(lIdPart)) lIdPart = "_PB-";
                        break;
                    case "Column":
                        lIdPart = "_C-";
                        if (lId.Contains(lIdPart)) lIdPart = "_PB-";
                        break;
                    default:
                        lIdPart = "";
                        break;
                }
                if (lIdPart != "" && !lId.StartsWith(lIdPart, StringComparison.Ordinal))
                    mCheck.WriteFail("{0} {1} has the Id={2}, but this Id is missing the required part {3}", lElement.Name, lElement.NodeAttr("Name"), lKeyValuePair.Key, lIdPart);
                if (mWithVersions && lIdMatch != "" && !Regex.IsMatch(lId, lIdMatch))
                    mCheck.WriteFail("{0} {1} has the Id={2}, but this Id has not the OpenKNX-Format {3}", lElement.Name, lElement.NodeAttr("Name"), lKeyValuePair.Key, lIdMatchReadable);
            }
            mCheck.Finish();
        }

        private void CheckSerialNumber()
        {
            mCheck.Start("- Serial number...");
            foreach (XmlNode lNode in NodesWith("SerialNumber"))
            {
                string lSerialNumber = lNode.Attributes.GetNamedItem("SerialNumber").Value;
                if (lSerialNumber.Contains('-'))
                    mCheck.WriteFail("Hardware.SerialNumber={0}, it contains a dash (-), this will cause problems in knxprod.", lSerialNumber);
            }
            mCheck.Finish();
        }

        private void CheckHelpContextIds()
        {
            mCheck.Start("- HelpContext-Ids...");
            foreach (XmlNode lNode in NodesWith("HelpContext"))
            {
                string lHelpContext = lNode.NodeAttr("HelpContext");
                if (!mInclude.IsHelpContextId(lHelpContext))
                    mCheck.WriteFail("HelpContext {0} not found in HelpContext baggage", lHelpContext);
            }
            mCheck.Finish();
        }

        private void CheckIconIds()
        {
            mCheck.Start("- Icon-Ids...");
            foreach (XmlNode lNode in NodesWith("Icon"))
            {
                string lIcon = lNode.NodeAttr("Icon");
                if (!mInclude.IsIconId(lIcon))
                    mCheck.WriteFail("Icon {0} not found in Icon baggage", lIcon);
            }
            mCheck.Finish();
        }

        private void CheckBaggageFiles()
        {
            mCheck.Start("- Baggage-File-Existence...");
            XmlNodeList lNodes = mXml.SelectNodes("//Baggage[@TargetPath]");
            foreach (XmlNode lNode in lNodes)
            {

                string lBaggagePath = lNode.NodeAttr("TargetPath");
                if (!System.OperatingSystem.IsWindows() && lBaggagePath.Contains("\\"))
                {
                    // convert xml path back to OS specific path
                    lBaggagePath = lBaggagePath.Replace("\\", Path.DirectorySeparatorChar.ToString());
                    lBaggagePath = lBaggagePath.Replace(Path.AltDirectorySeparatorChar.ToString(), Path.DirectorySeparatorChar.ToString());
                }
                string lFileName = Path.Combine(mInclude.BaggagesName, lBaggagePath, lNode.NodeAttr("Name"));
                if (!File.Exists(Path.Combine(mInclude.CurrentDir, lFileName)))
                    mCheck.WriteFail("File {0} not found in baggage dir", lFileName);
            }
            mCheck.Finish();
        }

        /// <summary>
        /// The signature of a knxprod depends on the order of its files. ETS uses the sort order of Windows (NLS), .NET uses ICU on all
        /// systems. The order is only the same for letters, digits, blank, underscore and dot, and even there an underscore is sorted
        /// before a dot and a backslash by one of them and after it by the other one. ETS refuses a knxprod with a different order.
        /// </summary>
        private void CheckBaggageNames()
        {
            const string lReason = "ETS sorts it differently and might report an invalid signature of the knxprod";
            mCheck.Start("- Baggage-File-Names...");
            List<string> lPaths = [];
            foreach (XmlNode lNode in mXml.SelectNodes("//Baggage[@TargetPath]"))
            {
                string lPath = (lNode.NodeAttr("TargetPath").Replace('/', '\\') + "\\" + lNode.NodeAttr("Name")).TrimStart('\\');
                if (lPaths.Contains(lPath, StringComparer.OrdinalIgnoreCase)) continue;
                if (!FastRegex.BaggagePath().IsMatch(lPath))
                    mCheck.WriteFail("File {0}: {1}. Please rename it, allowed are just A-Z, a-z, 0-9, underscore, dot and blank", lPath, lReason);
                foreach (string lOther in lPaths)
                    if (IsSortedDifferently(lPath, lOther))
                        mCheck.WriteFail("File {0} next to {1}: {2}. Please rename one of them, the first difference must not be an underscore against a dot or a directory", lPath, lOther, lReason);
                lPaths.Add(lPath);
            }
            mCheck.Finish();
        }

        // the first difference decides, upper and lower case are the same
        private static bool IsSortedDifferently(string iPath1, string iPath2)
        {
            int lPos = 0;
            int lLength = Math.Min(iPath1.Length, iPath2.Length);
            while (lPos < lLength && char.ToUpperInvariant(iPath1[lPos]) == char.ToUpperInvariant(iPath2[lPos])) lPos++;
            if (lPos == lLength) return false;
            char lChar1 = iPath1[lPos];
            char lChar2 = iPath2[lPos];
            return (lChar1 == '_' && lChar2 is '.' or '\\') || (lChar2 == '_' && lChar1 is '.' or '\\');
        }

        private void CheckApplicationData()
        {
            mCheck.Start("- Application data...");
            XmlNodeList lNodes = mXml.SelectNodes("//ApplicationProgram");
            foreach (XmlNode lNode in lNodes)
            {
                int lNumber = -1;
                bool lIsInt = int.TryParse(lNode.NodeAttr("ApplicationNumber"), out lNumber);
                if (!lIsInt || lNumber < 0)
                    mCheck.WriteFail("ApplicationProgram.ApplicationNumber is incorrect or could not be parsed");
                lNumber = -1;
                lIsInt = int.TryParse(lNode.NodeAttr("ApplicationVersion"), out lNumber);
                if (!lIsInt || lNumber < 0)
                    mCheck.WriteFail("ApplicationProgram.ApplicationVersion is incorrect or could not be parsed");
            }
            mCheck.Finish();
        }

        private void CheckMemorySize()
        {
            mCheck.Start("- Memory size...");
            XmlNodeList lNodes = mXml.SelectNodes("//*[self::RelativeSegment or self::LdCtrlRelSegment or self::LdCtrlWriteRelMem][@Size]");
            foreach (XmlNode lNode in lNodes)
            {
                int lNumber = -1;
                string lValue = lNode.Attributes.GetNamedItem("Size").Value;
                bool lIsInt = int.TryParse(lValue, out lNumber);
                if (!lIsInt || lNumber <= 0)
                    mCheck.WriteFail("Size-Attribute of {0} is incorrect ({1}), are you missing %MemorySize% replacement?", lNode.Name, lValue);
            }
            mCheck.Finish();
        }

        private void CheckChannelNumber()
        {
            mCheck.Start("- Channel-Number-Prefix consistency...");
            XmlNodeList lNodes = mXml.SelectNodes("//Channel");
            foreach (XmlNode lNode in lNodes)
            {
                string lNumber = lNode.NodeAttr("Number");
                if (lNumber == "%UPDATE%")
                {
                    lNode.Attributes.GetNamedItem("Number").Value = "UPDATE";
                    continue;
                }
                DefineContent lDefineContent = DefineContent.GetDefineContent(lNumber);
                if (lDefineContent.header == null)
                {
                    string lText = string.Format("Channel number for Channel {1} should be same as module prefix, but is {0}. Use Number=\"%PREFIX%\"", lNumber, lNode.NodeAttr("Name"));
                    if (ExtendedEtsSupport.ModulesListGenerated)
                        mCheck.WriteFail(lText);
                    else
                        mCheck.WriteWarn(8, lText);
                }
            }
            mCheck.Finish();
        }

        private void CheckChannelInChannel()
        {
            mCheck.Start("- Channel-in-Channel prevention...");
            XmlNodeList lNodes = mXml.SelectNodes("//Channel[ancestor::Channel]");
            foreach (XmlNode lNode in lNodes)
            {
                    string lText = string.Format("Channel {0} is a child of an other Channel, ETS has problems with this construct. Use as child a ParameterBlock with ShowInComObjectTree Attribute.", lNode.NodeAttr("Name"));
                        mCheck.WriteWarn(8, lText);
            }
            mCheck.Finish();
        }

        private void CheckUnusedConfig()
        {
            mCheck.Start("- Unused config entries...");
            foreach (var lConfig in ProcessInclude.Config)
            {
                if (!lConfig.Value.WasReplaced)
                    mCheck.WriteWarn(1, "Config name {0} with value {1} was never replaced", lConfig.Key, lConfig.Value.ConfigValue);
            }
            mCheck.Finish();
        }

        private void CheckUnreplacedConfig()
        {
            mCheck.Start("- Not replaced config entries...");
            Regex lConfigName = FastRegex.ConfigName();
            foreach (XmlAttribute lAttr in mXml.AttributesWith("%"))
            {
                // i.e. a url with %20
                if (HardwareGenerator.IsUserText(lAttr)) continue;
                Match lMatch = lConfigName.Match(lAttr.Value);
                    if (lMatch.Success)
                        mCheck.WriteWarn(2, "The value {0} of attribute {1} in node {2} might be an unreplaced config entry", lAttr.Value, lAttr.Name, lAttr.OwnerElement.Name);
            }
            mCheck.Finish();
        }

        private void CheckScriptFunctions()
        {
            mCheck.Start("- Integrity of script methods...");
            XmlNode lScript = mXml.SelectSingleNode("//Script");
            if (lScript != null)
            {
                Regex lFindFunctions = FastRegex.ScriptMethodName();
                MatchCollection lFunctions = lFindFunctions.Matches(lScript.InnerText);
                XmlNodeList lAttributes = mXml.SelectNodes("//Button/@EventHandler|//ParameterCalculation/@LRTransformationFunc|//ParameterCalculation/@RLTransformationFunc|//ParameterValidation/@ValidationFunc");
                // speedup: transfer function call into a Hashtable
                Dictionary<string, bool> lFunctionCalls = [];
                foreach (XmlNode lAttribute in lAttributes)
                    if (!lFunctionCalls.ContainsKey(lAttribute.Value))
                        lFunctionCalls[lAttribute.Value] = false;
                // check unused javascript functions
                foreach (Match lFunction in lFunctions.Cast<Match>())
                {
                    string lFunctionName = lFunction.Groups[2].Value;
                    if (lFunction.Value.StartsWith("//"))
                        mCheck.WriteWarn(3, "Function with name {0} is commented in <Script> block, you should remove it to reduce application size", lFunctionName);
                    else
                    {
                        if (lFunctionCalls.ContainsKey(lFunctionName))
                            lFunctionCalls[lFunctionName] = true;
                        else
                            mCheck.WriteWarn(3, "Function with name {0} was never called from xml", lFunctionName);
                    }
                }
                foreach (var lFunctionCall in lFunctionCalls)
                    if (!lFunctionCall.Value)
                        mCheck.WriteFail("Function with name {0} is missing in <Script> definitions", lFunctionCall.Key);
            }
            mCheck.Finish();
        }

        private void CheckModuleVersions()
        {
            // we check minimal Module versions required for this document
            mCheck.Start("- Minimal required module versions...");
            Dictionary<string, Version> lMinVersions = [];
            // we calculate the miniml required version per module prefix
            foreach (XmlNode lNode in ProcessInclude.MinVersionNodes)
            {
                if (lNode.LocalName == "minModuleVersion")
                {
                    Version lVersion = lNode.VersionAttr();
                    string lPrefix = lNode.NodeAttr("prefix", "");
                    if (lPrefix == "") continue;
                    // additional existential dependency check
                    if (lNode.NodeAttr("dependency", "onlyIfUsed") == "forceUsage" && DefineContent.GetDefineContent(lPrefix).share == null)
                    {
                        mCheck.WriteFail("Module with prefix '{0}' is required but missing", lPrefix);
                    } 
                    else
                    {
                        if (lMinVersions.ContainsKey(lPrefix))
                        {
                            if (lVersion > lMinVersions[lPrefix])
                                lMinVersions[lPrefix] = lVersion;
                        }
                        else
                            lMinVersions[lPrefix] = lVersion;
                    }
                }
            }
            // now we check module list against current version
            foreach (var lVersion in lMinVersions)
            {
                DefineContent lDefineContent = DefineContent.GetDefineContent(lVersion.Key);
                if (lDefineContent.share != null)
                {
                    if (lDefineContent.VerifyVersion < lVersion.Value.Major * 16 + lVersion.Value.Minor)
                        mCheck.WriteFail("This document requires at least version {0}.{1} of module with prefix '{2}', but you are using version {3}.", lVersion.Value.Major, lVersion.Value.Minor, lVersion.Key, lDefineContent.VerifyVersionString);
                }
            }
            mCheck.Finish();
        }

        private void WriteAdditionalMessages()
        {
            mCheck.Start("- Further messages during document processing...");
            foreach (var lMessage in Program.additionalMessages)
            {

                if (mCheck.CheckVersion(lMessage.Value))
                    mCheck.WriteFail(lMessage.Key);
                else
                    mCheck.WriteWarn(0, lMessage.Key);
            }
            mCheck.Finish("NONE");
        }

        private XmlNode GetNodeById(XmlNode iRootNode, string iId)
        {
            XmlNode lResult = null;
            if (mIds.ContainsKey(iId))
            {
                lResult = mIds[iId];
            }
            else
            {
                lResult = iRootNode.SelectSingleNode(string.Format("//*[@Id='{0}']", iId));
                if (lResult != null) mIds.Add(iId, lResult);
            }
            return lResult;
        }

        private void CreateComment(XmlDocument iTargetNode, XmlNode iNode, string iId, string iSuffix = "")
        {
            if (!mWithComments) return;

            int lLength = iId.LastIndexOf("_R", StringComparison.Ordinal);
            if (lLength >= 0)
            {
                string lNodeId = iId[..lLength];
                string lTextId = iId;
                string lNodeName = "Id-mismatch! Name not found!";
                string lText = "Id-mismatch! Text not found!";
                if (mIds.ContainsKey(lNodeId)) lNodeName = mIds[lNodeId].NodeAttr("Name");
                if (mIds.ContainsKey(lTextId) && mIds[lTextId].NodeAttr("Text") == "") lTextId = lNodeId;
                if (mIds.ContainsKey(lTextId))
                {
                    lText = mIds[lTextId].NodeAttr("Text");
                    // -- is not allowed in a comment, the document could not be saved
                    while (lText.Contains("--")) lText = lText.Replace("--", "- -");
                    XmlComment lComment = iTargetNode.CreateComment(string.Format(" {0}{3} {1} '{2}'", iNode.Name, lNodeName, lText, iSuffix));
                    // this is very slow!!! But there is no alternative in the current implementation
                    iNode.ParentNode.InsertBefore(lComment, iNode);
                    // very fast, but wrong output
                    // iNode.ParentNode.InsertAfter(lComment, iNode);
                    // alternative is even slower
                    // XmlNode lParentNode = iNode.ParentNode; //necessary, in next line parent gets lost
                    // lParentNode.ReplaceChild(lComment, iNode);
                    // lParentNode.InsertAfter(iNode, lComment);
                }
            }
        }

        public static bool GetNoWarnAttribute(XmlNode cNode)
        {
            var lAttribute = cNode.SelectSingleNode("@oknxp:nowarn", ProcessInclude.nsmgr);
            bool lNoWarn = lAttribute != null && lAttribute.Value == "true";
            return lNoWarn;
        }

        private static void RemoveAllUnionNoWarnAttributes(XmlNode iNode)
        {
            XmlNodeList lUnions = iNode.SelectNodes("//Union[@oknxp:nowarn]", ProcessInclude.nsmgr);
            if (lUnions != null && lUnions.Count > 0)
            {
                var lAttribute = lUnions[0]?.SelectSingleNode("@oknxp:nowarn", ProcessInclude.nsmgr);
                if (lAttribute != null)
                    foreach (XmlNode lUnion in lUnions)
                        // we remove noWarn attribute because is is not part of ets xsd
                        lUnion.Attributes.RemoveNamedItem(lAttribute.Name);
            }        
        }

        private static void RemoveAllParameterNoWarnAttributes(XmlNode iNode)
        {
            XmlNodeList lParameters = iNode.SelectNodes("//Parameter[@oknxp:nowarn]", ProcessInclude.nsmgr);
            if (lParameters != null && lParameters.Count > 0)
            {
                var lAttribute = lParameters[0]?.SelectSingleNode("@oknxp:nowarn", ProcessInclude.nsmgr);
                if (lAttribute != null)
                    foreach (XmlNode lParameter in lParameters)
                        // we remove noWarn attribute because is is not part of ets xsd
                        lParameter.Attributes.RemoveNamedItem(lAttribute.Name);
            }        
        }
    }
}
