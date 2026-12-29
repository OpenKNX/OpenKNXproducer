using System.Text;
using System.Text.Encodings.Web;
using System.Xml;

namespace OpenKNXproducer
{
    /// <summary>
    /// Fills the hardware page of Common with the devices of the build JSON: dropdown, a copy of the template for each device
    /// with its picture, text and url, and the data of the script.
    /// Ids of the copies are still placeholders, so they are numbered with all others later on.
    /// </summary>
    static class HardwareGenerator
    {
        private const string cPrefix = "BASE_"; // the page is part of Common
        private const string cKey = "%HwKey%";
        private const string cState = "%HwState%";
        private const string cNumber = "%HwNumber%";
        private const string cName = "%HwName%";
        private const string cPicture = "%HwPicture%";
        private const string cPictureFile = "%HwPictureFile%";
        private const string cText1 = "%HwText1%";
        private const string cText2 = "%HwText2%";
        private const string cUrl = "%HwUrl%";
        private const string cUrlJson = "%HwUrlJson%";
        private const string cPartAttribute = "hardwarePart";
        // values of this attribute
        private const string cPartImage = "image";
        private const string cPartText1 = "text1";
        private const string cPartText2 = "text2";
        private const string cPartUrl = "url";
        private const string cPictureDir = "Hardware";
        private const int cMaxPictureWidth = 500;
        private const int cMaxTextLength = 255; // of a ParameterSeparator
        private const int cMaxDevices = 999;    // numbers have three digits

        // attributes with a text of the build JSON, it might look like a placeholder
        private static readonly HashSet<XmlAttribute> sUserTexts = [];

        /// <summary>The parts of the hardware page which are filled</summary>
        /// <param name="Everything">Entry "Alles" of the dropdown</param>
        /// <param name="Device">Template with the content for one device of the dropdown, "Alles" has its own content</param>
        /// <param name="Templates">Templates in Static, they are copied for each picture or url</param>
        private record HardwarePage(XmlNode Everything, XmlNode Device, XmlNode Script, List<XmlElement> Templates)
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
                return lEverything == null || lDropDown == null || lDevice == null || lScript == null ? null : new(lEverything, lDevice, lScript, FindParts(lScript.ParentNode));
            }
        }

        /// <param name="Name">Name of the file in the baggages. All applications of a manufacturer share them in ETS, so it just depends on the content</param>
        /// <param name="Source">Path in the build JSON</param>
        private record Picture(string Name, string Source, byte[] Content);

        /// <summary>
        /// Has to be called after HardwareParameters.Collect and before the Ids are numbered
        /// </summary>
        public static void Generate(ProcessInclude iInclude)
        {
            sUserTexts.Clear();
            if (!HardwareConfig.HasFile) return;
            CheckTexts();
            Dictionary<HardwareEntry, Picture> lPictures = ReadPictures();
            int lDeviceCount = HardwareConfig.ActiveEntries.Count();
            if (lDeviceCount > cMaxDevices)
                HardwareConfig.Fail("The hardware page supports at most {0} devices, but there are {1}", cMaxDevices, lDeviceCount);
            // with errors there is no knxprod, a page with wrong data would just lead to further messages
            if (!HardwareConfig.HasErrors)
            {
                HardwarePage lPage = HardwarePage.Find(iInclude);
                if (lPage == null)
                    HardwareConfig.Fail("The hardware page is missing. Update OGM-Common or include //Dynamic/Channel/* of Common.share.xml in your application");
                else
                    FillPage(iInclude, lPage, lPictures);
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

        /// <summary>
        /// Texts of the build JSON are complete, so there is nothing to replace or to check
        /// </summary>
        public static bool IsUserText(XmlAttribute iAttribute)
        {
            return sUserTexts.Contains(iAttribute);
        }

        /// <summary>
        /// Splits a text at a line break or at a blank, if it is too long for one ParameterSeparator.
        /// White space around the split and at the end of the text is removed
        /// </summary>
        /// <returns>one or two parts, none if the text is just white space, null if it does not fit</returns>
        public static string[] SplitText(string iText)
        {
            string lText = iText.Replace("\r\n", "\n").TrimEnd();
            if (lText == "") return [];
            if (lText.Length <= cMaxTextLength) return [lText];
            foreach (char lSeparator in "\n ")
            {
                // the separator itself may follow directly after the longest possible part
                int lPos = lText.LastIndexOf(lSeparator, cMaxTextLength);
                if (lPos < 0) continue;
                string lFirst = lText[..lPos].TrimEnd();
                string lSecond = lText[lPos..].TrimStart();
                if (lFirst != "" && lSecond.Length <= cMaxTextLength) return [lFirst, lSecond];
            }
            return null;
        }

        private static void CheckTexts()
        {
            foreach (HardwareEntry lEntry in HardwareConfig.Entries)
                if (SplitText(lEntry.Text) == null)
                    HardwareConfig.Fail("Device '{0}': text does not fit into two parts of {1} characters", lEntry.Label, cMaxTextLength);
        }

        /// <returns>valid pictures of all devices, the same object for the same content</returns>
        private static Dictionary<HardwareEntry, Picture> ReadPictures()
        {
            Dictionary<HardwareEntry, Picture> lResult = [];
            Dictionary<string, Picture> lPictures = [];
            foreach (HardwareEntry lEntry in HardwareConfig.Entries.Where(lEntry => lEntry.Image != ""))
            {
                string lFileName = Path.Combine(HardwareConfig.CurrentDir, lEntry.Image);
                if (!File.Exists(lFileName))
                {
                    HardwareConfig.Fail("Device '{0}': image {1} does not exist", lEntry.Label, lEntry.Image);
                    continue;
                }
                int lWidth = ImageSize.GetWidth(lFileName);
                if (lWidth < 0)
                {
                    HardwareConfig.Fail("Device '{0}': image {1} has to be a PNG or JPEG file", lEntry.Label, lEntry.Image);
                    continue;
                }
                if (lWidth > cMaxPictureWidth)
                    HardwareConfig.Warn(18, lEntry, "Image {0} is {1} pixels wide, ETS shows just the first {2} pixels", lEntry.Image, lWidth, cMaxPictureWidth);

                byte[] lContent = File.ReadAllBytes(lFileName);
                // the extension also depends on the content, each JPEG file starts with FF
                string lName = $"{HardwareFile.Fnv1a(lContent):X8}{(lContent[0] == 0xFF ? ".jpg" : ".png")}";
                if (lPictures.TryAdd(lName, new(lName, lEntry.Image, lContent)) || lPictures[lName].Content.AsSpan().SequenceEqual(lContent))
                    lResult[lEntry] = lPictures[lName];
                else
                    HardwareConfig.Fail("Device '{0}': images {1} and {2} have the same check number, change one of them", lEntry.Label, lPictures[lName].Source, lEntry.Image);
            }
            return lResult;
        }

        private static void FillPage(ProcessInclude iInclude, HardwarePage iPage, Dictionary<HardwareEntry, Picture> iPictures)
        {
            // "Alles" is a device without any values, so the script sets all defaults
            List<string> lDevices = [GetScriptDevice(0, 0, "", iPage.Everything.NodeAttr("Text"), 0, new())];
            XmlNode lLast = iPage.Everything;
            int lNumber = 0;
            Dictionary<Picture, string> lPictureNumbers = [];
            foreach (HardwareEntry lEntry in HardwareConfig.ActiveEntries)
            {
                XmlNode lEnumeration = lLast.ParentNode.InsertAfter(iPage.Everything.CloneNode(true), lLast);
                lEnumeration.Attributes["Text"].Value = lEntry.Title;
                sUserTexts.Add(lEnumeration.Attributes["Text"]);
                lEnumeration.Attributes["Value"].Value = lEntry.Key.ToString();
                lLast = lEnumeration;

                // optional parts of the page: number of the device or the picture, text
                Dictionary<string, string> lParts = [];
                string lDeviceNumber = $"{++lNumber:D3}";
                if (iPictures.TryGetValue(lEntry, out Picture lPicture))
                {
                    // devices with the same picture use the one of the first device
                    if (lPictureNumbers.TryAdd(lPicture, lDeviceNumber)) AddPicture(iInclude, iPage.Templates, lDeviceNumber, lPicture);
                    lParts[cPartImage] = lPictureNumbers[lPicture];
                }
                string[] lTexts = SplitText(lEntry.Text);
                if (lTexts.Length > 0) lParts[cPartText1] = lTexts[0];
                if (lTexts.Length > 1) lParts[cPartText2] = lTexts[1];
                if (lEntry.Url != "")
                {
                    AddUrl(iPage.Templates, lDeviceNumber, lEntry.Url);
                    lParts[cPartUrl] = lDeviceNumber;
                }

                int lState = State(lEntry);
                AddDevice(iPage.Device, lEntry, lState, lParts);
                lDevices.Add(GetScriptDevice(lEntry.Key, lEntry.Number, lEntry.Info, lEntry.Title, lState, HardwareParameters.Values(lEntry)));
            }
            string lDefaults = GetScriptValues(HardwareParameters.All.Select(lParameter => (lParameter.Name, lParameter.Default)));
            iPage.Script.InnerText = $"\nvar {cPrefix}hwDefaults = {lDefaults};\nvar {cPrefix}hwDevices = {{\n{string.Join(",\n", lDevices)}\n}};\n" + iPage.Script.InnerText;
        }

        /// <param name="iParts">Value for each optional part of the device, all others are removed</param>
        private static void AddDevice(XmlNode iTemplate, HardwareEntry iEntry, int iState, Dictionary<string, string> iParts)
        {
            // copies are inserted in front of the template, so they have the same order as the dropdown
            XmlNode lDevice = iTemplate.ParentNode.InsertBefore(iTemplate.CloneNode(true), iTemplate);
            Replace(lDevice, cKey, iEntry.Key.ToString());
            Replace(lDevice, cState, iState.ToString());
            foreach (XmlElement lPart in FindParts(lDevice))
            {
                string lName = RemovePartAttribute(lPart);
                if (!iParts.TryGetValue(lName, out string lValue)) lPart.ParentNode.RemoveChild(lPart);
                else if (lName == cPartImage) Replace(lPart, cPicture, lValue);
                else if (lName == cPartUrl) Replace(lPart, cNumber, lValue);
                else InsertText(lPart, lName == cPartText1 ? cText1 : cText2, lValue);
            }
            InsertText(lDevice, cName, iEntry.Title);
        }

        // ParameterType, Parameter and ParameterRef for a picture, the Ids of the baggage are calculated later on
        private static void AddPicture(ProcessInclude iInclude, List<XmlElement> iTemplates, string iNumber, Picture iPicture)
        {
            string lBaggageId = $"%FILE-HW{iNumber}%";
            foreach (XmlElement lCopy in CopyTemplates(iTemplates, cPartImage, iNumber))
                Replace(lCopy, cPictureFile, lBaggageId);

            string lTargetPath = Path.Combine(iInclude.BaggagesBaseDir, cPictureDir);
            string lTargetDir = Path.Combine(iInclude.CurrentDir, iInclude.BaggagesName, lTargetPath);
            Directory.CreateDirectory(lTargetDir);
            File.WriteAllBytes(Path.Combine(lTargetDir, iPicture.Name), iPicture.Content);
            XmlNode lBaggage = iInclude.CreateElement("Baggage", "TargetPath", lTargetPath.Replace('/', '\\'), "Name", iPicture.Name, "Id", lBaggageId);
            lBaggage.AppendChild(iInclude.CreateElement("FileInfo", "TimeInfo", "%DATETIME%"));
            XmlNode lManufacturer = iInclude.SelectSingleNode("//Manufacturer");
            XmlNode lBaggages = lManufacturer.SelectSingleNode("Baggages")
                ?? lManufacturer.InsertAfter(iInclude.CreateElement("Baggages"), lManufacturer.SelectSingleNode("ApplicationPrograms"));
            lBaggages.AppendChild(lBaggage);
        }

        // Parameter with ParameterRef and the ParameterCalculation which reverts each change
        private static void AddUrl(List<XmlElement> iTemplates, string iNumber, string iUrl)
        {
            foreach (XmlElement lCopy in CopyTemplates(iTemplates, cPartUrl, iNumber))
            {
                InsertText(lCopy, cUrl, iUrl);
                InsertText(lCopy, cUrlJson, JavaScriptEncoder.UnsafeRelaxedJsonEscaping.Encode(iUrl));
            }
        }

        private static List<XmlElement> CopyTemplates(List<XmlElement> iTemplates, string iPart, string iNumber)
        {
            List<XmlElement> lResult = [];
            foreach (XmlElement lTemplate in iTemplates.Where(lTemplate => lTemplate.GetAttribute(cPartAttribute, ProcessInclude.cOwnNamespace) == iPart))
            {
                XmlElement lCopy = (XmlElement)lTemplate.ParentNode.InsertBefore(lTemplate.CloneNode(true), lTemplate);
                RemovePartAttribute(lCopy);
                Replace(lCopy, cNumber, iNumber);
                lResult.Add(lCopy);
            }
            return lResult;
        }

        private static string RemovePartAttribute(XmlElement iPart)
        {
            string lResult = iPart.GetAttribute(cPartAttribute, ProcessInclude.cOwnNamespace);
            iPart.RemoveAttribute(cPartAttribute, ProcessInclude.cOwnNamespace);
            return lResult;
        }

        private static void Replace(XmlNode iNode, string iPlaceholder, string iValue)
        {
            foreach (XmlAttribute lAttribute in iNode.AttributesWith(iPlaceholder))
                lAttribute.Value = lAttribute.Value.Replace(iPlaceholder, iValue);
        }

        // has to be done after all other placeholders are replaced, because the text might also contain placeholders
        private static void InsertText(XmlNode iNode, string iPlaceholder, string iText)
        {
            foreach (XmlAttribute lAttribute in iNode.AttributesWith(iPlaceholder))
                if (sUserTexts.Add(lAttribute)) lAttribute.Value = lAttribute.Value.Replace(iPlaceholder, iText);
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
