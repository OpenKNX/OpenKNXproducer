using System.Xml;

namespace OpenKNXproducer
{
    /// <summary>
    /// Describes for one ParameterType, how the firmware reads a value of this type from memory
    /// </summary>
    class HeaderType
    {
        // expression which reads the value, {0} is the address
        readonly string mReadMethod = "";

        // used size of the value
        public int Bits { get; }
        // number of bits which are read at once
        public int BaseSize { get; }
        // type name for comments
        public string Name { get; } = "";
        public bool IsEnum { get; }
        public bool IsSigned { get; }
        public bool IsText { get; }
        // Name is already the full description of the type
        public bool HasFullName { get; }
        // cast to an exported enumeration type
        public string EnumCast { get; } = "";
        // cast which is necessary to get negative values
        public string SignedCast { get { return IsSigned ? $"(int{BaseSize}_t)" : ""; } }
        // the value does not fill all bits which are read at once
        public bool IsBitField { get { return Bits < BaseSize || IsEnum; } }

        /// <param name="iType">Child of ParameterType, might be null if the ParameterType is unknown (this is reported elsewhere)</param>
        public HeaderType(XmlNode iType)
        {
            if (iType == null) return;
            Bits = SizeInBit(iType);
            switch (iType.Name)
            {
                case "TypeNumber":
                case "TypeRestriction":
                case "TypeTime":
                    (BaseSize, mReadMethod) = Bits switch
                    {
                        <= 8 => (8, "knx.paramByte({0})"),
                        <= 16 => (16, "knx.paramWord({0})"),
                        <= 32 => (32, "knx.paramInt({0})"),
                        _ => (0, "")
                    };
                    string lType = iType.NodeAttr("Type");
                    IsSigned = lType == "signedInt";
                    IsEnum = !IsSigned && lType != "unsignedInt";
                    Name = IsSigned ? "int" : IsEnum ? "enum" : "uint";
                    if (IsEnum && GenerateHeaderTypes.CheckExport(iType.ParentNode))
                        EnumCast = "(PT_" + GenerateHeaderTypes.GetNormalizedName(iType.ParentNode, "Name") + ")";
                    break;
                case "TypeText":
                    Name = $"char*, {Bits / 8} Byte";
                    mReadMethod = "knx.paramData({0})";
                    IsText = true;
                    HasFullName = true;
                    break;
                case "TypeFloat":
                    (BaseSize, Name, mReadMethod) = iType.NodeAttr("Encoding", "DPT 9") switch
                    {
                        "DPT 9" => (16, "float (2 Byte)", "knx.paramFloat({0}, Float_Enc_DPT9)"),
                        "IEEE-754 Single" => (32, "float (4 Byte)", "knx.paramFloat({0}, Float_Enc_IEEE754Single)"),
                        "IEEE-754 Double" => (64, "double (8 Byte)", "knx.paramFloat({0}, Float_Enc_IEEE754Double)"),
                        _ => (0, "", "")
                    };
                    HasFullName = true;
                    break;
                case "TypeColor":
                case "TypeDate":
                    // 3 bytes, they are read like a bit field
                    BaseSize = 32;
                    mReadMethod = "knx.paramInt({0})";
                    break;
                case "TypeIPAddress":
                    BaseSize = 32;
                    Name = "IP address, 4 Byte";
                    mReadMethod = "knx.paramInt({0})";
                    HasFullName = true;
                    break;
            }
        }

        /// <summary>
        /// Expression which reads the value as it is in memory
        /// </summary>
        public string ReadRaw(string iAddress)
        {
            return string.Format(mReadMethod, iAddress);
        }

        /// <summary>
        /// Expression which reads the value, negative values are considered
        /// </summary>
        public string Read(string iAddress)
        {
            return SignedCast + ReadRaw(iAddress);
        }

        /// <summary>
        /// Size of a value in memory. Just some types have a SizeInBit attribute, the size of all others is fixed
        /// </summary>
        public static int SizeInBit(XmlNode iType)
        {
            return iType.Name switch
            {
                "TypeFloat" => iType.NodeAttr("Encoding", "DPT 9") switch
                {
                    "DPT 9" => 16,
                    "IEEE-754 Double" => 64,
                    _ => 32
                },
                "TypeColor" or "TypeDate" => 24,
                "TypeIPAddress" => 32,
                _ => iType.Attributes["SizeInBit"] == null ? 0 : iType.NumberAttr("SizeInBit")
            };
        }
    }
}
