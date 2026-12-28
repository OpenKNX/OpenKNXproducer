using System.Text;
using System.Text.Encodings.Web;
using System.Xml;

namespace OpenKNXproducer
{
    /// <summary>
    /// Fills the hardware page of Common with the devices of the build JSON: dropdown, a copy of the template for each device
    /// and the data of the script. Ids of the copies are still placeholders, so they are numbered with all others later on.
    /// </summary>
    static class HardwareGenerator
    {
        private const string cPrefix = "BASE_"; // the page is part of Common
        private const string cKey = "%HwKey%";
        private const string cState = "%HwState%";
        private const string cPartAttribute = "hardwarePart";

        /// <summary>The parts of the hardware page which are filled</summary>
        /// <param name="Everything">Entry "Alles" of the dropdown</param>
        /// <param name="Device">Template with the content for one entry of the dropdown</param>
        private record HardwarePage(XmlNode Everything, XmlNode Device, XmlNode Script)
        {
            /// <returns>null, if the page is not (completely) part of the application</returns>
            public static HardwarePage Find(ProcessInclude iInclude)
            {
                XmlNode lParameter = iInclude.SelectSingleNode($"//ApplicationProgram/Static/Parameters/Parameter[@Name='{cPrefix}HwDevice']");
                if (lParameter == null) return null;
                XmlNode lParameterRef = iInclude.SelectSingleNode($"//ApplicationProgram/Static/ParameterRefs/ParameterRef[@RefId='{lParameter.NodeAttr("Id")}']");
                if (lParameterRef == null) return null;
                string lRefId = lParameterRef.NodeAttr("Id");
                XmlNode lEverything = iInclude.SelectSingleNode($"//ApplicationProgram/Static/ParameterTypes/ParameterType[@Id='{lParameter.NodeAttr("ParameterType")}']/TypeRestriction/Enumeration[@Value='0']");
                XmlNode lDropDown = iInclude.SelectSingleNode($"//ApplicationProgram/Dynamic//ParameterRefRef[@RefId='{lRefId}']");
                XmlNode lDevice = iInclude.SelectSingleNode($"//ApplicationProgram/Dynamic//choose[@ParamRefId='{lRefId}']/when[@test='{cKey}']");
                XmlNode lScript = iInclude.SelectSingleNode("//ApplicationProgram/Static/Script");
                return lEverything == null || lDropDown == null || lDevice == null || lScript == null ? null : new(lEverything, lDevice, lScript);
            }
        }

        /// <summary>
        /// Has to be called after HardwareParameters.Collect and before the Ids are numbered
        /// </summary>
        public static void Generate(ProcessInclude iInclude)
        {
            if (!HardwareConfig.HasFile) return;
            // with errors there is no knxprod, a page with wrong data would just lead to further messages
            if (!HardwareConfig.HasErrors)
            {
                HardwarePage lPage = HardwarePage.Find(iInclude);
                if (lPage == null)
                    HardwareConfig.Fail("The hardware page is missing. Update OGM-Common or include the pages of its channel in your application");
                else
                    FillPage(lPage);
            }
            RemoveTemplates(iInclude);
        }

        /// <summary>
        /// Check number of the hardware values of a device, 31 bit. If it changes, ETS shows that the values are not applied yet
        /// </summary>
        /// <returns>never 0, this is the state of "Alles"</returns>
        public static int State(HardwareEntry iEntry)
        {
            StringBuilder lValues = new();
            foreach (var (lName, lValue) in HardwareParameters.Values(iEntry))
                lValues.Append(lName).Append('=').Append(lValue.Text).Append('\n');
            int lState = (int)(HardwareFile.Fnv1a(lValues.ToString()) & 0x7FFFFFFF);
            return lState == 0 ? 1 : lState;
        }

        private static void FillPage(HardwarePage iPage)
        {
            // "Alles" is a device without any values, so the script sets all defaults
            List<string> lDevices = [GetScriptDevice(0, 0, "", iPage.Everything.NodeAttr("Text"), 0, new())];
            AddDevice(iPage.Device, null, 0, 0);
            XmlNode lLast = iPage.Everything;
            foreach (HardwareEntry lEntry in HardwareConfig.ActiveEntries)
            {
                XmlNode lEnumeration = lLast.ParentNode.InsertAfter(iPage.Everything.CloneNode(true), lLast);
                lEnumeration.Attributes["Text"].Value = lEntry.Title;
                lEnumeration.Attributes["Value"].Value = lEntry.Key.ToString();
                lLast = lEnumeration;

                int lState = State(lEntry);
                AddDevice(iPage.Device, lEntry, lEntry.Key, lState);
                lDevices.Add(GetScriptDevice(lEntry.Key, lEntry.Number, lEntry.Info, lEntry.Title, lState, HardwareParameters.Values(lEntry)));
            }
            string lDefaults = GetScriptValues(HardwareParameters.All.Select(lParameter => (lParameter.Name, lParameter.Default)));
            iPage.Script.InnerText = $"\nvar {cPrefix}hwDefaults = {lDefaults};\nvar {cPrefix}hwDevices = {{\n{string.Join(",\n", lDevices)}\n}};\n" + iPage.Script.InnerText;
        }

        /// <param name="iEntry">null for "Alles"</param>
        private static void AddDevice(XmlNode iTemplate, HardwareEntry iEntry, int iKey, int iState)
        {
            // copies are inserted in front of the template, so they have the same order as the dropdown
            XmlNode lDevice = iTemplate.ParentNode.InsertBefore(iTemplate.CloneNode(true), iTemplate);
            FillParts(lDevice, iEntry);
            foreach (XmlAttribute lAttribute in lDevice.AttributesWith("%Hw"))
                lAttribute.Value = lAttribute.Value.Replace(cKey, iKey.ToString()).Replace(cState, iState.ToString());
        }

        // parts of a device which are optional, currently no device has any
        private static void FillParts(XmlNode iDevice, HardwareEntry iEntry)
        {
            foreach (XmlElement lPart in FindParts(iDevice))
                lPart.ParentNode.RemoveChild(lPart);
        }

        private static List<XmlElement> FindParts(XmlNode iNode)
        {
            return iNode.SelectNodes($".//*[@*[local-name()='{cPartAttribute}' and namespace-uri()='{ProcessInclude.cOwnNamespace}']]").Cast<XmlElement>().ToList();
        }

        private static void RemoveTemplates(ProcessInclude iInclude)
        {
            XmlNode lProgram = iInclude.SelectSingleNode("//ApplicationProgram");
            foreach (XmlElement lPart in FindParts(lProgram))
                lPart.ParentNode.RemoveChild(lPart);
            foreach (XmlNode lDevice in lProgram.SelectNodes($"Dynamic//when[@test='{cKey}']").Cast<XmlNode>().ToList())
                lDevice.ParentNode.RemoveChild(lDevice);
        }

        private static string GetScriptDevice(int iKey, int iNumber, string iInfo, string iName, int iState, SortedDictionary<string, HardwareValue> iValues)
        {
            string lValues = GetScriptValues(iValues.Select(lValue => (lValue.Key, lValue.Value)));
            return $"\"{iKey}\":{{\"no\":{iNumber},\"info\":{GetScriptText(iInfo)},\"name\":{GetScriptText(iName)},\"state\":{iState},\"values\":{lValues}}}";
        }

        private static string GetScriptValues(IEnumerable<(string Name, HardwareValue Value)> iValues)
        {
            return $"{{{string.Join(',', iValues.Select(lValue => $"{GetScriptText(lValue.Name)}:{lValue.Value.Script}"))}}}";
        }

        private static string GetScriptText(string iText)
        {
            return $"\"{JavaScriptEncoder.Default.Encode(iText)}\"";
        }
    }
}
