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

