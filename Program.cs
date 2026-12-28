using System.Reflection;
using System.Security;
using System.Text;
using System.Text.RegularExpressions;
using CommandLine;
using System.Xml;
using System.Xml.Linq;
using System.Xml.Schema;

namespace OpenKNXproducer
{

    class Program
    {
        public static string WorkingDir = "";

        public static readonly Dictionary<string, Version> additionalMessages = [];

#nullable enable
        public static void Message(bool iIsError, string iFormat, params object?[] args)
        {
            AddMessage(iIsError ? new Version(0,0) : new Version(999,999), CheckHelper.FormatMessage(iFormat, args));
        }
        public static void Message(string iMinVersion, string iFormat, params object?[] args)
        {
            AddMessage(new Version(iMinVersion), CheckHelper.FormatMessage(iFormat, args));
        }
        private static void AddMessage(Version iVersion, string iMessage)
        {
            // the same message might come from different places, an error is more important than a warning
            if (!additionalMessages.TryGetValue(iMessage, out Version? lVersion) || iVersion < lVersion)
                additionalMessages[iMessage] = iVersion;
        }
#nullable disable

        private static bool EnsureEtsNamingConventionForKO(ProcessInclude iInclude)
        {
            bool lSuccess = true;
            Console.Write("Converting KO-Ids to Ets naming convention... ");
            // OpenKNX naming convention for KO: %AID%_O-%TT%%CC%nnn, where nnn is a user defined number
            // ETS naming convention for KO: %AID%_O-n, where n is the KO-Number (the Number-Attribute of ComObject-Tag)
            // This coding converts OpenKNX naming convention to ETS naming convention
            XmlNodeList lComObjects = iInclude.SelectNodes("//ApplicationProgram/Static/ComObjectTable/ComObject");
            Dictionary<string, string> lComObjectsMap = [];
            // first we replace all ComObject-Ids and create a mapping table
            foreach (XmlNode lComObject in lComObjects)
            {
                string lId = lComObject.NodeAttr("Id");
                string lNumber = lComObject.NodeAttr("Number");
                string lNewId = lId[..(lId.LastIndexOf("_O-", StringComparison.Ordinal) + 3)] + lNumber;
                lComObject.Attributes.GetNamedItem("Id").Value = lNewId;
                lComObjectsMap.Add(lId, lNewId);
            }
            XmlNodeList lComObjectRefs = iInclude.SelectNodes("//ApplicationProgram/Static/ComObjectRefs/ComObjectRef");
            Dictionary<string, string> lComObjectRefsMap = new();
            // now we replace all ComObjectRefs
            foreach (XmlNode lComObjectRef in lComObjectRefs)
            {
                string lId = lComObjectRef.NodeAttr("Id");
                string lRefId = lComObjectRef.NodeAttr("RefId");
                string lNewRefId = lComObjectsMap[lRefId];
                string lNewId = lId.Replace(lRefId, lNewRefId);
                lComObjectRef.Attributes.GetNamedItem("Id").Value = lNewId;
                lComObjectRef.Attributes.GetNamedItem("RefId").Value = lNewRefId;
                lComObjectRefsMap.Add(lId, lNewId);
            }
            XmlNodeList lComObjectRefRefs = iInclude.SelectNodes("//ApplicationProgram/Dynamic//ComObjectRefRef");
            // now we replace all ComObjectRefRefs
            foreach (XmlNode lComObjectRefRef in lComObjectRefRefs)
            {
                string lRefId = lComObjectRefRef.NodeAttr("RefId");
                string lNewRefId = lComObjectRefsMap[lRefId];
                lComObjectRefRef.Attributes.GetNamedItem("RefId").Value = lNewRefId;
            }
            Console.WriteLine("OK");
            if (lSuccess)
            {
                Console.Write("Removing Read-On-Init-Flag for all KO... ");
                foreach (XmlNode lComObject in lComObjects)
                {
                    XmlNode lAttribute = lComObject.Attributes.GetNamedItem("ReadOnInitFlagLocked");
                    if (lAttribute == null)
                    {
                        lAttribute = iInclude.GetDocument().CreateAttribute("ReadOnInitFlagLocked");
                        lAttribute.Value = "true";
                        XmlNode lPositionAttribute = lComObject.Attributes.GetNamedItem("ReadOnInitFlag");
                        lComObject.Attributes.InsertAfter((XmlAttribute)lAttribute, (XmlAttribute)lPositionAttribute);
                    }
                }
                Console.WriteLine("OK");
            }
            
            return lSuccess;
        }

        private static string GetAbsWorkingDir(string iFilename)
        {
            string lResult = Path.GetFullPath(iFilename);
            lResult = Path.GetDirectoryName(lResult);
            return lResult;
        }

        private static bool ValidateXsd(string iWorkingDir, string iTempFileName, string iXmlFileName, string iXsdFileName, bool iAutoXsd)
        {
            return ValidateXsd(iWorkingDir, iTempFileName, iXmlFileName, iXsdFileName, iAutoXsd, out _);
        }

        // oDocument is the parsed file, it can be used instead of reading the file again, null if it differs from the file
        private static bool ValidateXsd(string iWorkingDir, string iTempFileName, string iXmlFileName, string iXsdFileName, bool iAutoXsd, out XDocument oDocument)
        {
            string lContent = File.ReadAllText(iTempFileName);
            XDocument lDocument = XDocument.Parse(lContent, LoadOptions.SetLineInfo);
            XAttribute lOldXmlns = lDocument.Root.Attribute("oldxmlns");
            lOldXmlns?.Remove();
            oDocument = lOldXmlns == null ? lDocument : null;

            string lXmlFileName = Path.GetFullPath(iXmlFileName);
            bool lError = false;
            if (string.IsNullOrEmpty(iXsdFileName) && iAutoXsd)
            {
                // we try to find a schema in the xml document
                Regex lRegex = FastRegex.XmlSchema();
                Match lMatch = lRegex.Match(lContent);
                iXsdFileName = lMatch.Groups[1].Value;
                // in case of an -editor.xsd, we use the original xsd
                iXsdFileName = iXsdFileName.Replace("-editor.xsd", ".xsd");
                if (!Path.IsPathFullyQualified(iXsdFileName))
                {
                    iXsdFileName = Path.Combine(iWorkingDir, iXsdFileName);
                    iXsdFileName = Path.GetRelativePath(Directory.GetCurrentDirectory(), iXsdFileName);
                }
            }
            if (!string.IsNullOrEmpty(iXsdFileName))
            {
                Console.Write("Validation against {0}... ", iXsdFileName);
                if (File.Exists(iXsdFileName))
                {
                    XmlSchemaSet schemas = new XmlSchemaSet();
                    schemas.Add(null, iXsdFileName);

                    lDocument.Validate(schemas, (o, e) =>
                    {
                        if (!lError) Console.WriteLine();
                        Console.ForegroundColor = ConsoleColor.Yellow;
                        Console.Write($"XML {e.Severity} in {lXmlFileName}({e.Exception.LineNumber},{e.Exception.LinePosition}): ");
                        Console.ResetColor();
                        Console.WriteLine($"{e.Message}");
                        lError = true;
                    });
                    Console.ForegroundColor = ConsoleColor.Green;
                    Console.WriteLine(lError ? "" : "OK");
                    Console.ResetColor();
                }
                else
                {
                    Console.WriteLine("Xsd-File not found!");
                }
            }
            return lError;
        }

        private static int ExportKnxprod(string iWorkingDir, string iKnxprodFileName, string iTempXmlFileName, string iXsdFileName, bool iIsDebug, bool iAutoXsd, string iBaggagesDirName = "", bool iIsOwnFile = false)
        {
            // a file which we have just written is valid XML, so we read it again just for the validation against a xsd
            bool lWithXsd = iAutoXsd || !string.IsNullOrEmpty(iXsdFileName);
            // the signer needs the same document, parsing it once saves about a second for big applications
            XDocument lDocument = null;
            if ((lWithXsd || !iIsOwnFile) && ValidateXsd(iWorkingDir, iTempXmlFileName, iTempXmlFileName, iXsdFileName, iAutoXsd, out lDocument)) return 1;
            // delete output in case it exists
            File.Delete(iKnxprodFileName);
            int lResult = 0;
            if (OpenKNX.Toolbox.Sign.SignHelper.FindEtsPath(20) == "")
            {
                Console.WriteLine("No ETS found, skipped knxprod creation!");
                return 0;
            }
            try
            {
                var lTask = OpenKNX.Toolbox.Sign.SignHelper.ExportKnxprodAsync(iWorkingDir, iKnxprodFileName, iTempXmlFileName, iXsdFileName, iIsDebug, iAutoXsd, iBaggagesDirName, iDocument: lDocument);
                Console.WriteLine();
                Console.Write("Generating knxprod file...");
                // a dot each 0.5 seconds, but we continue as soon as the task is finished
                // no time limit, big applications might need some minutes on slow computers
                while (Task.WaitAny([lTask], 500) < 0)
                    Console.Write(".");
                Console.WriteLine();
                Console.WriteLine();
                lResult = lTask.IsCompletedSuccessfully ? 0 : 1;
                if (lResult == 1)
                {
                    Console.WriteLine();
                    Console.WriteLine();
                    Console.WriteLine("Error during knxprod file generation:");
                    Console.WriteLine(lTask.Exception.ToString());
                }
            }
            catch (System.Exception e)
            {
                Console.WriteLine();
                Console.WriteLine();
                Console.WriteLine("Error during knxprod file generation:");
                Console.WriteLine(e.ToString());
                lResult = 1;
            }

            if (lResult == 0) {
                Console.ForegroundColor = ConsoleColor.Green;
                // derive version from appId
                // the id is at the beginning of the file, so we do not read all of it
                Regex rs = FastRegex.ApplicationId();
                Match match = File.ReadLines(iTempXmlFileName).Select(lLine => rs.Match(lLine)).FirstOrDefault(lMatch => lMatch.Success, Match.Empty);
                var appId = match.Groups[1].Value;
                int lVersion = int.Parse(appId.Substring(0, 1), System.Globalization.NumberStyles.HexNumber);
                int lRevision = int.Parse(appId.Substring(1, 1), System.Globalization.NumberStyles.HexNumber);
                Console.WriteLine("Output of {0} (version {1}.{2}) successful", iKnxprodFileName, lVersion, lRevision);
                Console.ResetColor();
            }
            return lResult;
        }

        class EtsOptions
        {
            private string mXmlFileName;
            [Value(0, MetaName = "xml file name", Required = true, HelpText = "Xml file name", MetaValue = "FILE")]
            public string XmlFileName
            {
                get { return mXmlFileName; }
                set { mXmlFileName = Path.ChangeExtension(value, "xml"); }
            }
            [Option('V', "Xsd", Required = false, HelpText = "Validation file name (xsd)", MetaValue = "FILE")]
            public string XsdFileName { get; set; } = "";
            [Option('N', "NoXsd", Required = false, HelpText = "Prevent automatic search for validation file (xsd) ")]
            public bool NoXsd { get; set; } = false;
        }

        [Verb("new", HelpText = "Create new xml file with a fully commented and working mini exaple")]
        class NewOptions : CreateOptions
        {
            [Option("ProductName", Required = true, HelpText = "Product name - appears in catalog and in property dialog", MetaValue = "STRING")]
            public string ProductName { get; set; }
            [Option('n', "AppName", Required = false, HelpText = "(Default: Product name) Application name - appears in catalog and necessary for application upgrades", MetaValue = "STRING")]
            public string ApplicationName { get; set; } = "";
            [Option('a', "AppNumber", Required = true, HelpText = "Application number - has to be unique per manufacturer", MetaValue = "INT")]
            public int? ApplicationNumber { get; set; }
            [Option('y', "AppVersion", Required = false, Default = 1, HelpText = "Application version - necessary for application upgrades", MetaValue = "INT")]
            public int? ApplicationVersion { get; set; } = 1;
            [Option('w', "HardwareName", Required = false, HelpText = "(Default: Product name) Hardware name - not visible in ETS", MetaValue = "STRING")]
            public string HardwareName { get; set; } = "";
            [Option('v', "HardwareVersion", Required = false, Default = 1, HelpText = "Hardware version - not visible in ETS, required for registration", MetaValue = "INT")]
            public int? HardwareVersion { get; set; } = 1;
            [Option('s', "SerialNumber", Required = false, HelpText = "(Default: Application number) Hardware serial number - not visible in ETS, requered for hardware-id", MetaValue = "STRING")]
            public string SerialNumber { get; set; } = "";
            [Option('m', "MediumType", Required = false, Default = "TP", HelpText = "Medium type", MetaValue = "TP,IP,both")]
            public string MediumType { get; set; } = "TP";
            [Option('#', "OrderNumber", Required = false, HelpText = "(Default: Application number) Order number - appears in catalog and in property info tab", MetaValue = "STRING")]
            public string OrderNumber { get; set; } = "";

            public string MediumTypes
            {
                get
                {
                    string lResult = "MT-0";
                    if (MediumType == "IP")
                    {
                        lResult = "MT-5";
                    }
                    else if (MediumType == "both")
                    {
                        lResult = "MT-0 MT-5";
                    }
                    return lResult;
                }
            }
            public string MaskVersion
            {
                get
                {
                    string lResult = "MV-07B0";
                    if (MediumType == "IP") lResult = "MV-57B0";
                    return lResult;
                }
            }
        }

        [Verb("knxprod", HelpText = "Create knxprod file from given xml file")]
        class KnxprodOptions : EtsOptions
        {
            [Option('o', "Output", Required = false, HelpText = "Output file name", MetaValue = "FILE")]
            public string OutputFile { get; set; } = "";
            [Option('x', "ExchangeKoTexts", Required = false, HelpText = "Exchange KO Text and FunctionText. Do not use it for knxprod, if the xml file was already created with this option, this would exchange the texts back")]
            public bool ExchangeKoTexts { get; set; } = false;
        }

        [Verb("baggages", HelpText = "Create baggages files from given documentation file")]
        class BaggagesOptions
        {
            [Option('b', "BaggagesDir", Required = true, HelpText = "Baggages directory", MetaValue = "DIR")]
            public string BaggagesDir { get; set; } = "";
            [Option('d', "DocFileName", Required = true, HelpText = "Documentation file name", MetaValue = "FILE")]
            public string DocFileName { get; set; } = "";
            [Option('p', "Prefix", Required = false, HelpText = "Module Prefix", MetaValue = "STRING")]
            public string Prefix { get; set; } = "";
        }

        [Verb("create", HelpText = "Process given xml file with all includes and create knxprod")]
        class CreateOptions : KnxprodOptions
        {
            [Option('h', "HeaderFileName", Required = false, HelpText = "Header file name", MetaValue = "FILE")]
            public string HeaderFileName { get; set; } = "";
            [Option('p', "Prefix", Required = false, HelpText = "Prefix for generated constant names in header file", MetaValue = "STRING")]
            public string Prefix { get; set; } = "";
            [Option('d', "Debug", Required = false, HelpText = "Additional output of <xmlfile>.debug.xml, this file is the input file for knxprod converter")]
            public bool Debug { get; set; } = false;
            [Option('C', "CommentDebug", Required = false, Default = "auto", MetaValue = "auto,no,yes", HelpText = "Add comments with names of parameters and communication objects to <xmlfile>.debug.xml, auto adds them in combination with --Debug")]
            public string CommentDebug { get; set; } = "auto";
            [Option('R', "NoRenumber", Required = false, HelpText = "Don't renumber ParameterSeparator- and ParameterBlock-Id's")]
            public bool NoRenumber { get; set; } = false;
            [Option('A', "AbsoluteSingleParameters", Required = false, HelpText = "Compatibility with 1.5.x: Parameters with single occurrence have an absolute address in xml")]
            public bool AbsoluteSingleParameters { get; set; } = false;
            [Option('c', "ConfigFileName", Required = false, HelpText = "File containing additional configuration", MetaValue = "FILE")]
            public string ConfigFileName { get; set; } = "";
        }

        [Verb("check", HelpText = "execute sanity checks on given xml file")]
        class CheckOptions : EtsOptions
        {
            [Option('d', "Debug", Required = false, HelpText = "Additional output of <xmlfile>.debug.xml, this file is the input file for knxprod converter")]
            public bool Debug { get; set; } = false;
            [Option('C', "CommentDebug", Required = false, Default = "auto", MetaValue = "auto,no,yes", HelpText = "Add comments with names of parameters and communication objects to <xmlfile>.debug.xml, auto adds them in combination with --Debug")]
            public string CommentDebug { get; set; } = "auto";
        }

        // without --Debug the debug file is just temporary, so nobody would read the comments
        private static bool WithComments(string iCommentDebug, bool iDebug)
        {
            return iCommentDebug == "auto" ? iDebug : iCommentDebug != "no";
        }

        // exit code if processing was aborted, has to differ from 0 and 1, which are the results of the verbs
        const int cExitCodeAborted = 2;

        static int Main(string[] args)
        {
            try
            {
                return ProcessVerb(args);
            }
            catch (DocumentException e)
            {
                return Abort(e.Message);
            }
            catch (Exception e)
            {
                // unexpected error, we need the details to find the reason
                return Abort($"Unexpected error: {e.Message}", e.ToString());
            }
        }

        private static int Abort(string iMessage, string iDetails = "")
        {
            Console.WriteLine();
            Console.ForegroundColor = ConsoleColor.Red;
            Console.WriteLine("--> {0}", iMessage);
            Console.ResetColor();
            if (iDetails != "") Console.WriteLine(iDetails);
            return cExitCodeAborted;
        }

        private static int ProcessVerb(string[] args)
        {
            return new CommandLine.Parser(settings => settings.HelpWriter = Console.Out)
              .ParseArguments<CreateOptions, CheckOptions, KnxprodOptions, NewOptions, BaggagesOptions>(args)
              .MapResult(
                (NewOptions opts) => VerbNew(opts),
                (CreateOptions opts) => VerbCreate(opts),
                (KnxprodOptions opts) => VerbKnxprod(opts),
                (CheckOptions opts) => VerbCheck(opts),
                (BaggagesOptions opts) => VerbBaggages(opts),
                errs => 1);
        }

        static private void WriteVersion()
        {
            // Prefer the InformationalVersion (can carry a suffix like "4.3.10-beta",
            // set via -p:Version=4.3.10-beta); fall back to the numeric AssemblyVersion.
            string lVersion = typeof(Program).Assembly
                .GetCustomAttribute<AssemblyInformationalVersionAttribute>()?.InformationalVersion;
            if (string.IsNullOrEmpty(lVersion))
                lVersion = typeof(Program).Assembly.GetName().Version.ToString();
            Console.WriteLine("{0} {1}", typeof(Program).Assembly.GetName().Name, lVersion);
        }

        static public string GetEncoded(string iInput)
        {
            char[] lExtraChars = new char[] { '.', '%', ' ', '!', '\"', '#', '$', '&', '(', ')', '+', '-', '/', ':', ';', '<', '>', '=', '?', '@', '[', '\\', ']', '^', '_', '{', '|', '}' };

            foreach (char lChar in lExtraChars)
            {
                iInput = iInput.Replace(lChar.ToString(), string.Format(".{0:X2}", (byte)lChar));
            }
            return iInput;
        }


        static private int VerbNew(NewOptions opts)
        {
            WriteVersion();
            // Handle defaults
            if (opts.ApplicationName == "") opts.ApplicationName = opts.ProductName;
            if (opts.HardwareName == "") opts.HardwareName = opts.ProductName;
            if (opts.SerialNumber == "") opts.SerialNumber = opts.ApplicationNumber.ToString();
            if (opts.OrderNumber == "") opts.OrderNumber = opts.ApplicationNumber.ToString();

            // checks
            bool lFail = false;
            if (opts.ApplicationNumber > 65535)
            {
                Console.WriteLine("ApplicationNumber has to be less than 65536!");
                lFail = true;
            }
            if (opts.ApplicationNumber >= 0xA000 && opts.ApplicationNumber < 0xB000)
            {
                Console.WriteLine("ApplicationNumber {0} is reserved for OpenKNX applications!", opts.ApplicationNumber);
                lFail = true;
            }
            if (File.Exists(opts.XmlFileName))
            {
                Console.WriteLine("File {0} already exists and will not be overwritten! Choose an other name or delete the file first.", opts.XmlFileName);
                lFail = true;
            }
            if (lFail) return 1;

            // create initial xml file
            string lXmlFile = "";
            var assembly = Assembly.GetEntryAssembly();
            var resourceStream = assembly.GetManifestResourceStream("OpenKNXproducer.xml.NewDevice.xml");
            using (var reader = new StreamReader(resourceStream, Encoding.UTF8))
            {
                lXmlFile = reader.ReadToEnd();
            }
            // values are plain text and have to be escaped for xml
            lXmlFile = lXmlFile.Replace("%ApplicationName%", SecurityElement.Escape(opts.ApplicationName.Trim()));
            lXmlFile = lXmlFile.Replace("%ApplicationNumber%", opts.ApplicationNumber.ToString().Trim());
            lXmlFile = lXmlFile.Replace("%ApplicationVersion%", opts.ApplicationVersion.ToString().Trim());
            lXmlFile = lXmlFile.Replace("%HardwareName%", SecurityElement.Escape(opts.HardwareName.Trim()));
            lXmlFile = lXmlFile.Replace("%HardwareVersion%", opts.HardwareVersion.ToString().Trim());
            lXmlFile = lXmlFile.Replace("%SerialNumber%", SecurityElement.Escape(opts.SerialNumber.Trim()));
            lXmlFile = lXmlFile.Replace("%OrderNumber%", SecurityElement.Escape(opts.OrderNumber.Trim()));
            lXmlFile = lXmlFile.Replace("%ProductName%", SecurityElement.Escape(opts.ProductName.Trim()));
            lXmlFile = lXmlFile.Replace("%MaskVersion%", SecurityElement.Escape(opts.MaskVersion.Trim()));
            lXmlFile = lXmlFile.Replace("%MediumTypes%", SecurityElement.Escape(opts.MediumTypes.Trim()));
            Console.WriteLine("Creating xml file {0}", opts.XmlFileName);
            File.WriteAllText(opts.XmlFileName, lXmlFile);
            return VerbCreate(opts);
        }

        static private int VerbCreate(CreateOptions opts)
        {
            int lResult = 0;
            WriteVersion();
            WorkingDir = GetAbsWorkingDir(opts.XmlFileName);
            string lHeaderFileName = Path.ChangeExtension(opts.XmlFileName, "h");
            if (opts.HeaderFileName != "") lHeaderFileName = opts.HeaderFileName;
            Console.WriteLine("Processing xml file {0}", opts.XmlFileName);
            ProcessInclude lInclude = ProcessInclude.Factory(opts.XmlFileName, opts.Prefix);
            ProcessInclude.Renumber = !opts.NoRenumber;
            ProcessInclude.AbsoluteSingleParameters = opts.AbsoluteSingleParameters;
            // additional configuration
            if (opts.ConfigFileName != "") ProcessInclude.LoadConfig(opts.ConfigFileName, WorkingDir);
            string lBaggageDirName = Path.Combine(WorkingDir, lInclude.BaggagesName);
            if (Directory.Exists(lBaggageDirName)) Directory.Delete(lBaggageDirName, true);
            if (opts.Debug) TemplateApplication.IsDebugMode = true;
            HardwareConfig.Load(opts.XmlFileName);
            bool lWithVersions = lInclude.Expand();
            // We restore the original namespace in File
            lInclude.SetNamespace();
            lInclude.ResetXsd();
            lInclude.SetToolAndVersion();
            // check here for cmdline parameter supporting module copy (based on an included module)
            // if (true) lInclude.AddEtsExtensions();
            XmlDocument lXml = lInclude.GetDocument();
            bool lSuccess = new SanityChecks(lInclude, lWithVersions, WithComments(opts.CommentDebug, opts.Debug)).Run();
            // also with errors, the proposal helps to correct them
            HardwareProposal.Write();
            if (lSuccess) lSuccess = EnsureEtsNamingConventionForKO(lInclude);
            if (lSuccess) lSuccess = PushUpdateChannelToFirstPosition(lXml);
            if (lSuccess && opts.ExchangeKoTexts) ExchangeKoTextAndFunctionText(lXml);
            string lTempXmlFileName = Path.GetTempFileName();
            File.Delete(lTempXmlFileName);
            if (opts.Debug) lTempXmlFileName = opts.XmlFileName;
            lTempXmlFileName = Path.ChangeExtension(lTempXmlFileName, "debug.xml");
            if (opts.Debug) Console.WriteLine("Writing debug file to {0}", lTempXmlFileName);
            else DeleteTempFileOnCancel(lTempXmlFileName);
            lXml.Save(lTempXmlFileName);
            HardwareSupportCustom.Save(opts.XmlFileName);
            // we check against old file content
            bool lIsEqual = false;
            string lHeaderGenerated = lInclude.HeaderGenerated;
            if (File.Exists(lHeaderFileName))
            {
                string lOldHeaderGenerated = File.ReadAllText(lHeaderFileName);
                lIsEqual = (lOldHeaderGenerated == lHeaderGenerated);
            }
            if (lIsEqual)
            {
                Console.WriteLine("Unchanged header file {0}, not written to disk", lHeaderFileName);
            }
            else
            {
                Console.WriteLine("Writing header file to {0}", lHeaderFileName);
                File.WriteAllText(lHeaderFileName, lHeaderGenerated);
            }
            string lOutputFileName = Path.ChangeExtension(opts.OutputFile, "knxprod");
            if (opts.OutputFile == "") lOutputFileName = Path.ChangeExtension(opts.XmlFileName, "knxprod");
            if (lSuccess)
            {
                lResult = ExportKnxprod(WorkingDir, lOutputFileName, lTempXmlFileName, opts.XsdFileName, opts.Debug, !opts.NoXsd, lBaggageDirName, true);
            }
            else
                lResult = 1;
            if (lResult > 0)
            {
                Console.ForegroundColor = ConsoleColor.Red;
                Console.WriteLine("--> Skipping creation of {0} due to check errors! <--", lOutputFileName);
                Console.ResetColor();
            }
            // in case of errors we keep the file, messages of the xsd validation contain its line numbers
            if (lResult == 0 && !opts.Debug) DeleteTempFile(lTempXmlFileName);
            return lResult;
        }

        // Processing is just stopped by Ctrl+C, there is no exception and finally is not executed
        private static void DeleteTempFileOnCancel(string iFileName)
        {
            Console.CancelKeyPress += (_, _) => DeleteTempFile(iFileName);
        }

        private static void DeleteTempFile(string iFileName)
        {
            // after Ctrl+C the file might still be in use, so we try it for about 2 seconds
            for (int lAttempt = 0; lAttempt < 20 && File.Exists(iFileName); lAttempt++)
            {
                try
                {
                    File.Delete(iFileName);
                }
                catch (Exception e) when (e is IOException or UnauthorizedAccessException)
                {
                    // a remaining temporary file is no reason to fail
                    Thread.Sleep(100);
                }
            }
        }

        private static bool PushUpdateChannelToFirstPosition(XmlDocument iXml)
        {
            // is there an update node
            XmlNode lUpdateNode = iXml.SelectSingleNode("//Channel[@Number='UPDATE']");
            if (lUpdateNode == null) return true;
            lUpdateNode = lUpdateNode.ParentNode.ParentNode; // Channel -> test -> choose
            XmlNode lFirstChannel = iXml.SelectSingleNode("//Channel[1]");
            if (lFirstChannel == null) return true;
            lFirstChannel.ParentNode.InsertBefore(lUpdateNode, lFirstChannel);
            return true;
        }

        private static void ExchangeKoTextAndFunctionText(XmlDocument iXml)
        {
            // XPath: alle Elemente mit Attribut Text oder FunctionText
            // local-name() is necessary, because with knxprod the document still has its default namespace
            XmlNodeList lNodes = iXml.SelectNodes("//*[local-name()='ComObject' or local-name()='ComObjectRef'][@Text or @FunctionText]");
            foreach (XmlNode lNode in lNodes)
            {
                bool lWithText = lNode.Attributes["Text"] != null;
                bool lWithFunctionText = lNode.Attributes["FunctionText"] != null;
                if (lWithText && lWithFunctionText)
                {
                    (lNode.Attributes["FunctionText"].Value, lNode.Attributes["Text"].Value) = (lNode.Attributes["Text"].Value, lNode.Attributes["FunctionText"].Value);
                }
                else if (lWithText)
                {
                    lNode.Attributes.Append(iXml.CreateAttribute("FunctionText"));
                    lNode.Attributes["FunctionText"].Value = lNode.Attributes["Text"].Value;
                    lNode.Attributes.RemoveNamedItem("Text");
                }
                else if (lWithFunctionText)
                {
                    lNode.Attributes.Append(iXml.CreateAttribute("Text"));
                    lNode.Attributes["Text"].Value = lNode.Attributes["FunctionText"].Value;
                    lNode.Attributes.RemoveNamedItem("FunctionText");
                }
            }
        }

        static private int VerbCheck(CheckOptions opts)
        {
            WriteVersion();
            string lWorkingDir = GetAbsWorkingDir(opts.XmlFileName);
            string lFileName = Path.ChangeExtension(opts.XmlFileName, "xml");
            Console.WriteLine("Reading and resolving xml file {0}", lFileName);
            ProcessInclude lInclude = ProcessInclude.Factory(opts.XmlFileName, "");
            lInclude.LoadAdvanced(lFileName);
            // there are no devices, this just removes op:hardwareDefault
            HardwareParameters.Collect(lInclude);
            lInclude.SetNamespace();
            XmlDocument lXml = lInclude.GetDocument();
            bool lSuccess = new SanityChecks(lInclude, false, WithComments(opts.CommentDebug, opts.Debug)).Run();
            string lTempXmlFileName = Path.GetTempFileName();
            File.Delete(lTempXmlFileName);
            if (opts.Debug) lTempXmlFileName = opts.XmlFileName;
            lTempXmlFileName = Path.ChangeExtension(lTempXmlFileName, "debug.xml");
            if (opts.Debug) Console.WriteLine("Writing debug file to {0}", lTempXmlFileName);
            else DeleteTempFileOnCancel(lTempXmlFileName);
            lXml.Save(lTempXmlFileName);
            bool lXsdError = ValidateXsd(lWorkingDir, lTempXmlFileName, opts.XmlFileName, opts.XsdFileName, !opts.NoXsd);
            // in case of errors we keep the file, messages of the xsd validation contain its line numbers
            if (lSuccess && !lXsdError && !opts.Debug) DeleteTempFile(lTempXmlFileName);
            lSuccess = lXsdError || lSuccess;
            return lSuccess ? 1 : 0;
        }

        static private int VerbKnxprod(KnxprodOptions opts)
        {
            WriteVersion();
            string lOutputFileName = Path.ChangeExtension(opts.OutputFile, "knxprod");
            if (opts.OutputFile == "") lOutputFileName = Path.ChangeExtension(opts.XmlFileName, "knxprod");
            Console.WriteLine("Reading xml file {0} writing to {1}", opts.XmlFileName, lOutputFileName);

            try
            {
                return ExportXmlFile(opts, lOutputFileName);
            }
            catch (XmlException e)
            {
                throw new DocumentException($"File {opts.XmlFileName} is not valid XML: {e.Message}", e);
            }
            catch (IOException e) when (e is FileNotFoundException or DirectoryNotFoundException)
            {
                throw new DocumentException(e.Message, e);
            }
        }

        private static int ExportXmlFile(KnxprodOptions opts, string iOutputFileName)
        {
            string lWorkingDir = GetAbsWorkingDir(opts.XmlFileName);
            if (!opts.ExchangeKoTexts)
                return ExportKnxprod(lWorkingDir, iOutputFileName, opts.XmlFileName, opts.XsdFileName, false, !opts.NoXsd);

            // we never change the input file, a second call would exchange the texts back
            string lTempXmlFileName = Path.GetTempFileName();
            DeleteTempFileOnCancel(lTempXmlFileName);
            try
            {
                XmlDocument lXml = new XmlDocument();
                lXml.Load(opts.XmlFileName);
                ExchangeKoTextAndFunctionText(lXml);
                lXml.Save(lTempXmlFileName);
                return ExportKnxprod(lWorkingDir, iOutputFileName, lTempXmlFileName, opts.XsdFileName, false, !opts.NoXsd);
            }
            finally
            {
                File.Delete(lTempXmlFileName);
            }
        }

        static private int VerbBaggages(BaggagesOptions opts)
        {
            WriteVersion();
            return ParseDocumentation.ExportBaggages(opts.BaggagesDir, opts.DocFileName, opts.Prefix);
        }
    }
}
