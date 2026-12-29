using System.Text.Json.Nodes;

namespace OpenKNXproducer
{
    /// <summary>
    /// Hardware configuration of an OAM, described by <OAM>.build.json next to the main XML.
    /// Without this file nothing happens and there are no messages. Messages are collected and written with the sanity checks.
    /// </summary>
    static class HardwareConfig
    {
        private static readonly List<Action<CheckHelper>> sMessages = [];

        public static bool HasFile => FileName != "";
        /// <summary>Path of the build JSON, empty if there is none</summary>
        public static string FileName { get; private set; } = "";
        /// <summary>Content of the build JSON as it is written there</summary>
        public static JsonNode Document { get; private set; }

        public static bool HasDevices => Entries.Count > 0;
        public static bool HasErrors { get; private set; }
        public static string OamName { get; private set; } = "";
        public static string BuildKind { get; private set; } = "";
        public static string CurrentDir { get; private set; } = "";
        public static List<HardwareEntry> Entries { get; } = [];

        /// <summary>Devices which are part of the hardware page</summary>
        public static IEnumerable<HardwareEntry> ActiveEntries => Entries.Where(IsActive);

        /// <summary>
        /// The device is meant for the current build kind. hwConfig of all others belongs to another application, so it is not checked
        /// </summary>
        public static bool IsActive(HardwareEntry iEntry)
        {
            return iEntry.OnlyFor.Length == 0 || iEntry.OnlyFor.Contains(BuildKind, StringComparer.OrdinalIgnoreCase);
        }

        public static void Load(string iXmlFileName)
        {
            sMessages.Clear();
            Entries.Clear();
            HasErrors = false;
            FileName = "";
            Document = null;
            OamName = HardwareFile.FindOamName(iXmlFileName, out string lBuildKind);
            BuildKind = lBuildKind;
            CurrentDir = Path.GetDirectoryName(Path.GetFullPath(iXmlFileName));
            // relative like the XML file name, so messages are as short as the call
            string lFileName = Path.Combine(Path.GetDirectoryName(iXmlFileName), OamName + ".build.json");
            if (!File.Exists(lFileName)) return;
            FileName = lFileName;
            var lEntries = HardwareFile.ReadEntries(lFileName, out JsonNode lDocument);
            Document = lDocument;
            CheckDevices(lEntries, HardwareFile.ReadRegistry(CurrentDir));
            Entries.AddRange(lEntries);
            if (HasDevices && !ActiveEntries.Any())
                Warn(19, null, "No device in {0} is meant for build kind '{1}', the hardware page just contains 'Alles'", Path.GetFileName(lFileName), BuildKind);
        }

        // matches all entries with the device registry (null, if there is none) and checks that they are unique
        private static void CheckDevices(List<HardwareEntry> iEntries, List<HardwareDevice> iRegistry)
        {
            List<HardwareDevice> lRegistry = iRegistry ?? [];
            Dictionary<string, string> lPioEnvs = new(StringComparer.Ordinal);
            // unregistered devices by number
            Dictionary<int, string> lOwnNumbers = [];
            List<HardwareEntry> lPrevious = [];
            // texts of the dropdown
            Dictionary<string, string> lTitles = new(StringComparer.Ordinal);
            foreach (HardwareEntry lEntry in iEntries)
            {
                // messages about the device as such are the same for all its firmwares
                string lDeviceName = lEntry.DeviceName;
                HardwareDevice lDevice = lEntry.Id != ""
                    ? lRegistry.FirstOrDefault(lItem => lItem.Id == lEntry.Id)
                    : lRegistry.FirstOrDefault(lItem => lItem.Number == lEntry.Number);
                if (lDevice != null)
                {
                    if (lEntry.Number != 0 && lEntry.Number != lDevice.Number)
                        Fail("Device '{0}': id belongs to 0x{1:X4}, but no is 0x{2:X4}", lDeviceName, lDevice.Number, lEntry.Number);
                    lEntry.Id = lDevice.Id;
                    lEntry.Name = lDevice.Name;
                    lEntry.Number = lDevice.Number;
                }
                else if (!lEntry.Json.ContainsKey("id") || !lEntry.Json.ContainsKey("no") || !lEntry.Json.ContainsKey("name"))
                {
                    // without id and a valid number there is already a message
                    if (lEntry.Id != "" || lEntry.Number != 0)
                        Fail(iRegistry == null
                            ? "Device registry {1} not found, it is necessary for devices without id, no and name" // the same for all devices, so it appears once
                            : "Device '{0}' is not part of the device registry, it needs id, no and name", lDeviceName, HardwareFile.cRegistryDir);
                }
                else
                {
                    Warn(15, lEntry, "Device '{0}' is not part of the device registry", lDeviceName);
                    if (lEntry.Number != 0)
                    {
                        string lOwner = lRegistry.FirstOrDefault(lItem => lItem.Number == lEntry.Number)?.Id;
                        if (lOwner == null && !lOwnNumbers.TryAdd(lEntry.Number, lEntry.Id) && lOwnNumbers[lEntry.Number] != lEntry.Id)
                            lOwner = lOwnNumbers[lEntry.Number];
                        if (lOwner != null)
                            Fail("Device '{0}': no 0x{1:X4} is already used by '{2}'", lDeviceName, lEntry.Number, lOwner);
                    }
                }

                if (lEntry.Id != "" || lEntry.Number != 0)
                {
                    var lSameDevice = lPrevious.Where(lItem => lItem.Id == lEntry.Id && (lEntry.Id != "" || lItem.Number == lEntry.Number)).ToList();
                    if (lSameDevice.Any(lItem => lItem.Info == lEntry.Info))
                        Fail("Device '{0}' is defined more than once, use info to distinguish several firmwares", lDeviceName);
                    else if (lSameDevice.FirstOrDefault(lItem => lItem.Key == lEntry.Key) is HardwareEntry lOther)
                        Fail("Device '{0}': info '{1}' and '{2}' have the same check number, choose a different info", lDeviceName, lOther.Info, lEntry.Info);
                    // the user cannot distinguish equal texts of the dropdown
                    if (lEntry.Name != "" && IsActive(lEntry) && !lTitles.TryAdd(lEntry.Title, lEntry.Label) && !lSameDevice.Any(lItem => lItem.Info == lEntry.Info))
                        Fail("Device '{0}': name '{1}' is already used by '{2}'", lEntry.Label, lEntry.Title, lTitles[lEntry.Title]);
                    // one device has just one DEVICE_NO, for registered devices it is the one of the registry
                    if (lEntry.Number != 0 && lSameDevice.FirstOrDefault(lItem => lItem.Number != 0 && lItem.Number != lEntry.Number) is HardwareEntry lFirst)
                        Fail("Device '{0}': no 0x{1:X4} differs from 0x{2:X4} in a previous entry", lDeviceName, lEntry.Number, lFirst.Number);
                    lPrevious.Add(lEntry);
                }

                if (lEntry.PioEnv != "" && !lPioEnvs.TryAdd(lEntry.PioEnv, lEntry.Label))
                    Fail("Device '{0}': pioEnv '{1}' is already used by '{2}'", lEntry.Label, lEntry.PioEnv, lPioEnvs[lEntry.PioEnv]);
            }
        }

        public static void Fail(string iFormat, params object[] iParams)
        {
            if (!HasFile) return;
            string lMessage = CheckHelper.FormatMessage(iFormat, iParams);
            HasErrors = true;
            sMessages.Add(lCheck => lCheck.WriteFail(lMessage));
        }

        /// <param name="iEntry">device whose nowarn applies, null for general warnings</param>
        public static void Warn(uint iWarnId, HardwareEntry iEntry, string iFormat, params object[] iParams)
        {
            if (!HasFile) return;
            string lMessage = CheckHelper.FormatMessage(iFormat, iParams);
            if (iEntry != null && iEntry.IsSuppressed(iWarnId, lMessage)) return;
            sMessages.Add(lCheck => lCheck.WriteWarn(iWarnId, lMessage));
        }

        public static void WriteMessages(CheckHelper iCheck)
        {
            if (!HasFile) return;
            iCheck.Start("- Hardware configuration...");
            // onlyFor is compared with the name of the main XML, so a typo there or in onlyFor removes devices without an error
            if (HasDevices) iCheck.WriteInfo($"Hardware page for build kind '{BuildKind}': {ActiveEntries.Count()} of {Entries.Count} devices");
            foreach (var lMessage in sMessages)
                lMessage(iCheck);
            iCheck.Finish();
        }
    }
}
