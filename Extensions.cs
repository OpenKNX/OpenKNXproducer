using System.Xml;
using System.IO;

namespace OpenKNXproducer
{
    public static class ExtensionMethods
    {

        public static string NodeAttr(this XmlNode iNode, string iAttributeName, string iDefault = "")
        {
            string lResult = iDefault;
            XmlNode lAttribute = iNode.Attributes.GetNamedItem(iAttributeName);
            if (lAttribute != null) lResult = lAttribute.Value.ToString();
            return lResult;
        }

        /// <returns>Part of the Id after the separator, empty if there is no separator</returns>
        public static string SubId(this XmlNode iNode, string iAttributeName, string iIdSeparator)
        {
            string[] lParts = iNode.NodeAttr(iAttributeName).Split(iIdSeparator);
            return lParts.Length > 1 ? lParts[1] : "";
        }

        /// <summary>
        /// Finds all attributes of the node and its subtree, which contain the given text.
        /// Same result as the XPath //@*[contains(.,'text')], but much faster in huge documents
        /// </summary>
        public static List<XmlAttribute> AttributesWith(this XmlNode iNode, string iText)
        {
            List<XmlAttribute> lResult = [];
            CollectAttributes(iNode, iText, lResult);
            return lResult;
        }

        private static void CollectAttributes(XmlNode iNode, string iText, List<XmlAttribute> cResult)
        {
            // HasAttributes prevents that an empty attribute list is created for each element
            if (iNode is XmlElement { HasAttributes: true })
                foreach (XmlAttribute lAttribute in iNode.Attributes)
                    if (lAttribute.Value.Contains(iText)) cResult.Add(lAttribute);
            for (XmlNode lChild = iNode.FirstChild; lChild != null; lChild = lChild.NextSibling)
                if (lChild is XmlElement) CollectAttributes(lChild, iText, cResult);
        }

        /// <summary>
        /// Finds all elements of the node and its subtree for each of the given attributes in document order.
        /// Same result as the XPath //*[@name] for each name, but the document is searched just once
        /// </summary>
        public static Dictionary<string, List<XmlNode>> ElementsByAttribute(this XmlNode iNode, params string[] iNames)
        {
            Dictionary<string, List<XmlNode>> lResult = [];
            foreach (string lName in iNames)
                lResult[lName] = [];
            CollectElements(iNode, lResult);
            return lResult;
        }

        private static void CollectElements(XmlNode iNode, Dictionary<string, List<XmlNode>> cResult)
        {
            if (iNode is XmlElement { HasAttributes: true })
                foreach (XmlAttribute lAttribute in iNode.Attributes)
                    if (cResult.TryGetValue(lAttribute.Name, out List<XmlNode> lNodes)) lNodes.Add(iNode);
            for (XmlNode lChild = iNode.FirstChild; lChild != null; lChild = lChild.NextSibling)
                if (lChild is XmlElement) CollectElements(lChild, cResult);
        }

        /// <summary>
        /// For nodes which are necessary for any further processing
        /// </summary>
        public static XmlNode RequiredNode(this XmlNode iNode, string iXPath)
        {
            return iNode.SelectSingleNode(iXPath) ?? throw new DocumentException($"The document does not contain the element {iXPath}");
        }

        /// <summary>
        /// For attributes which are necessary for any further processing
        /// </summary>
        public static XmlNode RequiredAttr(this XmlNode iNode, string iAttributeName)
        {
            return iNode.Attributes.GetNamedItem(iAttributeName) ?? throw new DocumentException($"Attribute {iAttributeName} of {iNode.Name} is missing");
        }

        /// <summary>
        /// Id of the application, there is no further processing possible without this Id
        /// </summary>
        public static string ApplicationId(this XmlNode iApplicationProgram)
        {
            string lId = iApplicationProgram.RequiredAttr("Id").Value;
            return lId != "" ? lId : throw new DocumentException($"Attribute Id of {iApplicationProgram.Name} is empty");
        }

        /// <summary>
        /// Reads a numeric attribute. A missing or wrong number is reported and treated as 0
        /// </summary>
        /// <param name="iMinVersion">Minimal producer version, from which on a wrong number is an error (before it is a warning)</param>
        public static int NumberAttr(this XmlNode iNode, string iAttributeName, string iMinVersion = "0.0")
        {
            string lValue = iNode.Attributes[iAttributeName]?.Value;
            if (int.TryParse(lValue, out int lResult)) return lResult;
            if (lValue == null)
                Program.Message(true, "Attribute {0} of {1} is missing", iAttributeName, iNode.Describe());
            else
                Program.Message(iMinVersion, "Attribute {0} of {1} is not a number, value is '{2}'", iAttributeName, iNode.Describe(), lValue);
            return 0;
        }

        // Name of a node for messages, also for nodes without an own name
        private static string Describe(this XmlNode iNode)
        {
            if (iNode.Name is "Memory" or "Property") return $"{iNode.Name} in {iNode.ParentNode.Describe()}";
            if (iNode.Name == "Union") return "Union with Parameter " + iNode.SelectSingleNode("Parameter/@Name")?.Value;
            if (iNode.ParentNode?.Name == "ParameterType") return iNode.ParentNode.Describe();
            return $"{iNode.Name} {iNode.NodeAttr("Name")}";
        }

        /// <summary>
        /// Reads the version of op:minOpenKNXproducerVersion and op:minModuleVersion. A wrong version is reported and treated as 0.0.0
        /// </summary>
        public static Version VersionAttr(this XmlNode iNode)
        {
            string lValue = iNode.NodeAttr("value", "0.0.0");
            if (Version.TryParse(lValue + ".0", out Version lResult)) return lResult;
            Program.Message(true, "Value '{0}' of {1} is not a valid version, expected is a version like 4.5.0", lValue, iNode.Name);
            return new Version(0, 0, 0);
        }

        public static void DeepCopy(this DirectoryInfo directory, string destinationDir)
        {
            Directory.CreateDirectory(destinationDir);
            foreach (string dir in Directory.GetDirectories(directory.FullName, "*", SearchOption.AllDirectories))
            {
                string dirToCreate = dir.Replace(directory.FullName, destinationDir);
                Directory.CreateDirectory(dirToCreate);
            }

            foreach (string newPath in Directory.GetFiles(directory.FullName, "*.*", SearchOption.AllDirectories))
            {
                string lTargetPath = newPath.Replace(directory.FullName, destinationDir);
                if (lTargetPath.EndsWith(".md"))
                    lTargetPath = lTargetPath[..^3] + ".txt";
                File.Copy(newPath, lTargetPath, true);
            }
        }
    }
}

