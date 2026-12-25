#pragma once


#define paramDelay(time) (uint32_t)( \
            (time & 0xC000) == 0xC000 ? (time & 0x3FFF) * 100 : \
            (time & 0xC000) == 0x0000 ? (time & 0x3FFF) * 1000 : \
            (time & 0xC000) == 0x4000 ? (time & 0x3FFF) * 60000 : \
            (time & 0xC000) == 0x8000 ? ((time & 0x3FFF) > 1000 ? 3600000000U : \
                                         (time & 0x3FFF) * 3600000U ) : 0 )
                                             
// Parameter with single occurrence
#define Signed3At0                           0      // int8_t, 3 Bits, Bit 7-5
#define     Signed3At0Mask 0xE0
#define     Signed3At0Shift 5
#define     Signed3At0LShift 0
#define     Signed3At0RShift 5
#define Signed3At3                           0      // int8_t, 3 Bits, Bit 4-2
#define     Signed3At3Mask 0x1C
#define     Signed3At3Shift 2
#define     Signed3At3LShift 3
#define     Signed3At3RShift 5
#define Signed3At5                           1      // int8_t, 3 Bits, Bit 2-0
#define     Signed3At5Mask 0x07
#define     Signed3At5Shift 0
#define     Signed3At5LShift 5
#define     Signed3At5RShift 5
#define Signed10At0                          2      // int16_t, 10 Bits, Bit 15-6
#define     Signed10At0Mask 0xFFC0
#define     Signed10At0Shift 6
#define     Signed10At0LShift 0
#define     Signed10At0RShift 6
#define Signed10At3                          4      // int16_t, 10 Bits, Bit 12-3
#define     Signed10At3Mask 0x1FF8
#define     Signed10At3Shift 3
#define     Signed10At3LShift 3
#define     Signed10At3RShift 6
#define Signed10At6                          6      // int16_t, 10 Bits, Bit 9-0
#define     Signed10At6Mask 0x3FF
#define     Signed10At6Shift 0
#define     Signed10At6LShift 6
#define     Signed10At6RShift 6
#define Signed20At0                          8      // int32_t, 20 Bits, Bit 31-12
#define     Signed20At0Mask 0xFFFFF000
#define     Signed20At0Shift 12
#define     Signed20At0LShift 0
#define     Signed20At0RShift 12
#define Signed20At12                        12      // int32_t, 20 Bits, Bit 19-0
#define     Signed20At12Mask 0xFFFFF
#define     Signed20At12Shift 0
#define     Signed20At12LShift 12
#define     Signed20At12RShift 12
#define Signed8At0                          16      // int8_t
#define Signed16At0                         18      // int16_t
#define Signed32At0                         20      // int32_t
#define Unsigned3At2                        24      // 3 Bits, Bit 5-3
#define     Unsigned3At2Mask 0x38
#define     Unsigned3At2Shift 3
#define Unsigned10At0                       26      // 10 Bits, Bit 15-6
#define     Unsigned10At0Mask 0xFFC0
#define     Unsigned10At0Shift 6
#define BitAt4                              28      // 1 Bit, Bit 3
#define     BitAt4Mask 0x08
#define     BitAt4Shift 3

// Signed3At0
#define ParamSigned3At0                          ((int8_t)(knx.paramByte(Signed3At0) << Signed3At0LShift) >> Signed3At0RShift)
// Signed3At3
#define ParamSigned3At3                          ((int8_t)(knx.paramByte(Signed3At3) << Signed3At3LShift) >> Signed3At3RShift)
// Signed3At5
#define ParamSigned3At5                          ((int8_t)(knx.paramByte(Signed3At5) << Signed3At5LShift) >> Signed3At5RShift)
// Signed10At0
#define ParamSigned10At0                         ((int16_t)(knx.paramWord(Signed10At0) << Signed10At0LShift) >> Signed10At0RShift)
// Signed10At3
#define ParamSigned10At3                         ((int16_t)(knx.paramWord(Signed10At3) << Signed10At3LShift) >> Signed10At3RShift)
// Signed10At6
#define ParamSigned10At6                         ((int16_t)(knx.paramWord(Signed10At6) << Signed10At6LShift) >> Signed10At6RShift)
// Signed20At0
#define ParamSigned20At0                         ((int32_t)(knx.paramInt(Signed20At0) << Signed20At0LShift) >> Signed20At0RShift)
// Signed20At12
#define ParamSigned20At12                        ((int32_t)(knx.paramInt(Signed20At12) << Signed20At12LShift) >> Signed20At12RShift)
// Signed8At0
#define ParamSigned8At0                          ((int8_t)knx.paramByte(Signed8At0))
// Signed16At0
#define ParamSigned16At0                         ((int16_t)knx.paramWord(Signed16At0))
// Signed32At0
#define ParamSigned32At0                         ((int32_t)knx.paramInt(Signed32At0))
// Unsigned3At2
#define ParamUnsigned3At2                        ((knx.paramByte(Unsigned3At2) & Unsigned3At2Mask) >> Unsigned3At2Shift)
// Unsigned10At0
#define ParamUnsigned10At0                       ((knx.paramWord(Unsigned10At0) & Unsigned10At0Mask) >> Unsigned10At0Shift)
// BitAt4
#define ParamBitAt4                              ((bool)(knx.paramByte(BitAt4) & BitAt4Mask))


// enumeration types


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
