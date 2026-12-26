#pragma once


#define paramDelay(time) (uint32_t)( \
            (time & 0xC000) == 0xC000 ? (time & 0x3FFF) * 100 : \
            (time & 0xC000) == 0x0000 ? (time & 0x3FFF) * 1000 : \
            (time & 0xC000) == 0x4000 ? (time & 0x3FFF) * 60000 : \
            (time & 0xC000) == 0x8000 ? ((time & 0x3FFF) > 1000 ? 3600000000U : \
                                         (time & 0x3FFF) * 3600000U ) : 0 )
                                             
#define TST_ModuleVersion 32
#define MOD_ModuleVersion 32
#define TST_ChannelCount 2

// Parameter per channel
#define TST_ParamBlockOffset 61
#define TST_ParamBlockSize 22
#define TST_ParamCalcIndex(index) (index + TST_ParamBlockOffset + _channelIndex * TST_ParamBlockSize)

#define TST_CByte                                0      // uint8_t
#define TST_CBit                                 1      // 1 Bit, Bit 7
#define     TST_CBitMask 0x80
#define     TST_CBitShift 7
#define TST_CExport2                             2      // 2 Bits, Bit 7-6
#define     TST_CExport2Mask 0xC0
#define     TST_CExport2Shift 6
#define TST_CS31                                 4      // int32_t, 31 Bits, Bit 31-1
#define     TST_CS31Mask 0xFFFFFFFE
#define     TST_CS31Shift 1
#define     TST_CS31LShift 0
#define     TST_CS31RShift 1
#define TST_CDelayTime                           8      // uint16_t
#define TST_CText                               10      // char*, 10 Byte
#define     TST_CTextLength 10
#define TST_CFloat9                             20      // float (2 Byte)

// C%C%Byte
#define ParamTST_CByte                               (knx.paramByte(TST_ParamCalcIndex(TST_CByte)))
// C%C%Bit
#define ParamTST_CBit                                ((bool)(knx.paramByte(TST_ParamCalcIndex(TST_CBit)) & TST_CBitMask))
// C%C%Export2
#define ParamTST_CExport2                            (PT_Export2)((knx.paramByte(TST_ParamCalcIndex(TST_CExport2)) & TST_CExport2Mask) >> TST_CExport2Shift)
// C%C%S31
#define ParamTST_CS31                                ((int32_t)(knx.paramInt(TST_ParamCalcIndex(TST_CS31)) << TST_CS31LShift) >> TST_CS31RShift)
// C%C%DelayTime
#define ParamTST_CDelayTime                          (knx.paramWord(TST_ParamCalcIndex(TST_CDelayTime)))
// C%C%Text
#define ParamTST_CText                               (knx.paramData(TST_ParamCalcIndex(TST_CText)))
#define ParamTST_CTextStr                            (knx.paramString(TST_ParamCalcIndex(TST_CText), TST_CTextLength))
// C%C%Float9
#define ParamTST_CFloat9                             (knx.paramFloat(TST_ParamCalcIndex(TST_CFloat9), Float_Enc_DPT9))

// Parameter with single occurrence
#define Byte                                 0      // uint8_t
#define Bit                                  1      // 1 Bit, Bit 7
#define     BitMask 0x80
#define     BitShift 7
#define U31                                  2      // 31 Bits, Bit 30-0
#define     U31Mask 0x7FFFFFFF
#define     U31Shift 0
#define S31                                  6      // int32_t, 31 Bits, Bit 31-1
#define     S31Mask 0xFFFFFFFE
#define     S31Shift 1
#define     S31LShift 0
#define     S31RShift 1
#define S8                                  10      // int8_t
#define Enum1                               11      // 1 Bit, Bit 7
#define     Enum1Mask 0x80
#define     Enum1Shift 7
#define Enum2                               12      // 2 Bits, Bit 7-6
#define     Enum2Mask 0xC0
#define     Enum2Shift 6
#define Enum8                               13      // 8 Bits, Bit 7-0
#define Export1                             14      // 1 Bit, Bit 7
#define     Export1Mask 0x80
#define     Export1Shift 7
#define Export2                             15      // 2 Bits, Bit 7-6
#define     Export2Mask 0xC0
#define     Export2Shift 6
#define Export8                             16      // 8 Bits, Bit 7-0
#define Time                                17      // 16 Bits, Bit 15-0
#define DelayTime                           19      // uint16_t
#define DelayTimeShort                      21      // 14 Bits, Bit 15-2
#define     DelayTimeShortMask 0xFFFC
#define     DelayTimeShortShift 2
#define Text                                23      // char*, 10 Byte
#define     TextLength 10
#define Float9                              33      // float (2 Byte)
#define FloatSingle                         35      // float (4 Byte)
#define FloatDouble                         39      // double (8 Byte)
#define FloatDefault                        47      // float (2 Byte)
#define Color                               49      // 24 Bits, Bit 31-8
#define     ColorMask 0xFFFFFF00
#define     ColorShift 8
#define Date                                52      // 24 Bits, Bit 31-8
#define     DateMask 0xFFFFFF00
#define     DateShift 8
#define Address                             55      // IP address, 4 Byte
#define UnionBit                            60      // 1 Bit, Bit 4
#define     UnionBitMask 0x10
#define     UnionBitShift 4
#define UnionS8                             59      // int8_t
#define TST_C1Byte                          61      // uint8_t
#define TST_C1Bit                           62      // 1 Bit, Bit 7
#define     TST_C1BitMask 0x80
#define     TST_C1BitShift 7
#define TST_C1Export2                       63      // 2 Bits, Bit 7-6
#define     TST_C1Export2Mask 0xC0
#define     TST_C1Export2Shift 6
#define TST_C1S31                           65      // int32_t, 31 Bits, Bit 31-1
#define     TST_C1S31Mask 0xFFFFFFFE
#define     TST_C1S31Shift 1
#define     TST_C1S31LShift 0
#define     TST_C1S31RShift 1
#define TST_C1DelayTime                     69      // uint16_t
#define TST_C1Text                          71      // char*, 10 Byte
#define     TST_C1TextLength 10
#define TST_C1Float9                        81      // float (2 Byte)
#define TST_C2Byte                          83      // uint8_t
#define TST_C2Bit                           84      // 1 Bit, Bit 7
#define     TST_C2BitMask 0x80
#define     TST_C2BitShift 7
#define TST_C2Export2                       85      // 2 Bits, Bit 7-6
#define     TST_C2Export2Mask 0xC0
#define     TST_C2Export2Shift 6
#define TST_C2S31                           87      // int32_t, 31 Bits, Bit 31-1
#define     TST_C2S31Mask 0xFFFFFFFE
#define     TST_C2S31Shift 1
#define     TST_C2S31LShift 0
#define     TST_C2S31RShift 1
#define TST_C2DelayTime                     91      // uint16_t
#define TST_C2Text                          93      // char*, 10 Byte
#define     TST_C2TextLength 10
#define TST_C2Float9                        103      // float (2 Byte)

// Byte
#define ParamByte                                (knx.paramByte(Byte))
// Bit
#define ParamBit                                 ((bool)(knx.paramByte(Bit) & BitMask))
// U31
#define ParamU31                                 (knx.paramInt(U31) & U31Mask)
// S31
#define ParamS31                                 ((int32_t)(knx.paramInt(S31) << S31LShift) >> S31RShift)
// S8
#define ParamS8                                  ((int8_t)knx.paramByte(S8))
// Enum1
#define ParamEnum1                               ((bool)(knx.paramByte(Enum1) & Enum1Mask))
// Enum2
#define ParamEnum2                               ((knx.paramByte(Enum2) & Enum2Mask) >> Enum2Shift)
// Enum8
#define ParamEnum8                               (knx.paramByte(Enum8))
// Export1
#define ParamExport1                             (PT_Export1)((knx.paramByte(Export1) & Export1Mask) >> Export1Shift)
// Export2
#define ParamExport2                             (PT_Export2)((knx.paramByte(Export2) & Export2Mask) >> Export2Shift)
// Export8
#define ParamExport8                             (PT_Export8)(knx.paramByte(Export8))
// Time
#define ParamTime                                (knx.paramWord(Time))
// DelayTime
#define ParamDelayTime                           (knx.paramWord(DelayTime))
// DelayTimeShort
#define ParamDelayTimeShort                      ((knx.paramWord(DelayTimeShort) & DelayTimeShortMask) >> DelayTimeShortShift)
// DelayTimeShort (in Millisekunden)
#define ParamDelayTimeShortMS                    (paramDelay(knx.paramWord(DelayTimeShort)))
// Text
#define ParamText                                (knx.paramData(Text))
#define ParamTextStr                             (knx.paramString(Text, TextLength))
// Float9
#define ParamFloat9                              (knx.paramFloat(Float9, Float_Enc_DPT9))
// FloatSingle
#define ParamFloatSingle                         (knx.paramFloat(FloatSingle, Float_Enc_IEEE754Single))
// FloatDouble
#define ParamFloatDouble                         (knx.paramFloat(FloatDouble, Float_Enc_IEEE754Double))
// FloatDefault
#define ParamFloatDefault                        (knx.paramFloat(FloatDefault, Float_Enc_DPT9))
// Color
#define ParamColor                               ((knx.paramInt(Color) & ColorMask) >> ColorShift)
// Date
#define ParamDate                                ((knx.paramInt(Date) & DateMask) >> DateShift)
// Address
#define ParamAddress                             (knx.paramInt(Address))
// UnionBit
#define ParamUnionBit                            ((bool)(knx.paramByte(UnionBit) & UnionBitMask))
// UnionS8
#define ParamUnionS8                             ((int8_t)knx.paramByte(UnionS8))
// C1Byte
#define ParamTST_C1Byte                          (knx.paramByte(TST_C1Byte))
// C1Bit
#define ParamTST_C1Bit                           ((bool)(knx.paramByte(TST_C1Bit) & TST_C1BitMask))
// C1Export2
#define ParamTST_C1Export2                       (PT_Export2)((knx.paramByte(TST_C1Export2) & TST_C1Export2Mask) >> TST_C1Export2Shift)
// C1S31
#define ParamTST_C1S31                           ((int32_t)(knx.paramInt(TST_C1S31) << TST_C1S31LShift) >> TST_C1S31RShift)
// C1DelayTime
#define ParamTST_C1DelayTime                     (knx.paramWord(TST_C1DelayTime))
// C1Text
#define ParamTST_C1Text                          (knx.paramData(TST_C1Text))
#define ParamTST_C1TextStr                       (knx.paramString(TST_C1Text, TST_C1TextLength))
// C1Float9
#define ParamTST_C1Float9                        (knx.paramFloat(TST_C1Float9, Float_Enc_DPT9))
// C2Byte
#define ParamTST_C2Byte                          (knx.paramByte(TST_C2Byte))
// C2Bit
#define ParamTST_C2Bit                           ((bool)(knx.paramByte(TST_C2Bit) & TST_C2BitMask))
// C2Export2
#define ParamTST_C2Export2                       (PT_Export2)((knx.paramByte(TST_C2Export2) & TST_C2Export2Mask) >> TST_C2Export2Shift)
// C2S31
#define ParamTST_C2S31                           ((int32_t)(knx.paramInt(TST_C2S31) << TST_C2S31LShift) >> TST_C2S31RShift)
// C2DelayTime
#define ParamTST_C2DelayTime                     (knx.paramWord(TST_C2DelayTime))
// C2Text
#define ParamTST_C2Text                          (knx.paramData(TST_C2Text))
#define ParamTST_C2TextStr                       (knx.paramString(TST_C2Text, TST_C2TextLength))
// C2Float9
#define ParamTST_C2Float9                        (knx.paramFloat(TST_C2Float9, Float_Enc_DPT9))



// Header generation for Module 'MOD_Outer'

#define MOD_OuterCount 1
#define MOD_OuterModuleParamSize 16
#define MOD_OuterSubmodulesParamSize 6
#define MOD_OuterParamSize 22
#define MOD_OuterParamOffset 105
#define MOD_OuterCalcIndex(index, m1) (index + MOD_OuterParamOffset + _channelIndex * MOD_OuterCount * MOD_OuterParamSize + m1 * MOD_OuterParamSize)

#define MOD_OuterBit                         0      // 1 Bit, Bit 7
#define     MOD_OuterBitMask 0x80
#define     MOD_OuterBitShift 7
#define MOD_OuterText                        4      // char*, 10 Byte
#define     MOD_OuterTextLength 10
#define MOD_OuterS31                        12      // int32_t, 31 Bits, Bit 31-1
#define     MOD_OuterS31Mask 0xFFFFFFFE
#define     MOD_OuterS31Shift 1
#define     MOD_OuterS31LShift 0
#define     MOD_OuterS31RShift 1

// OuterBit
#define ParamMOD_OuterBit(m1)                    ((bool)(knx.paramByte(MOD_OuterCalcIndex(MOD_OuterBit, m1)) & MOD_OuterBitMask))
// OuterText
#define ParamMOD_OuterText(m1)                   (knx.paramData(MOD_OuterCalcIndex(MOD_OuterText, m1)))
#define ParamMOD_OuterTextStr(m1)                (knx.paramString(MOD_OuterCalcIndex(MOD_OuterText, m1), MOD_OuterTextLength))
// OuterS31
#define ParamMOD_OuterS31(m1)                    ((int32_t)(knx.paramInt(MOD_OuterCalcIndex(MOD_OuterS31, m1)) << MOD_OuterS31LShift) >> MOD_OuterS31RShift)



// Header generation for Module 'MOD_Inner'

#define MOD_InnerCount 1
#define MOD_InnerModuleParamSize 6
#define MOD_InnerSubmodulesParamSize 0
#define MOD_InnerParamSize 6
#define MOD_InnerCalcIndex(index, m1, m2) (MOD_OuterCalcIndex(index, m1) + MOD_OuterModuleParamSize + m2 * MOD_InnerParamSize)

#define MOD_InnerExport2                     0      // 2 Bits, Bit 7-6
#define     MOD_InnerExport2Mask 0xC0
#define     MOD_InnerExport2Shift 6
#define MOD_InnerFloat9                      4      // float (2 Byte)

// InnerExport2
#define ParamMOD_InnerExport2(m1, m2)            (PT_Export2)((knx.paramByte(MOD_InnerCalcIndex(MOD_InnerExport2, m1, m2)) & MOD_InnerExport2Mask) >> MOD_InnerExport2Shift)
// InnerFloat9
#define ParamMOD_InnerFloat9(m1, m2)             (knx.paramFloat(MOD_InnerCalcIndex(MOD_InnerFloat9, m1, m2), Float_Enc_DPT9))


// enumeration types
enum class PT_Export1
{
    Off = 0,
    On = 1
};

enum class PT_Export2
{
    Off = 0,
    On = 1
};



#ifdef MAIN_FirmwareRevision
#ifndef FIRMWARE_REVISION
#define FIRMWARE_REVISION MAIN_FirmwareRevision
#endif
#endif
#ifdef MAIN_FirmwareName
#ifndef FIRMWARE_NAME
#define FIRMWARE_NAME MAIN_FirmwareName
#endif
#endif
