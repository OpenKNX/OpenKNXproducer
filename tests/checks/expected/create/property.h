#pragma once


#define paramDelay(time) (uint32_t)( \
            (time & 0xC000) == 0xC000 ? (time & 0x3FFF) * 100 : \
            (time & 0xC000) == 0x0000 ? (time & 0x3FFF) * 1000 : \
            (time & 0xC000) == 0x4000 ? (time & 0x3FFF) * 60000 : \
            (time & 0xC000) == 0x8000 ? ((time & 0x3FFF) > 1000 ? 3600000000U : \
                                         (time & 0x3FFF) * 3600000U ) : 0 )
                                             
#define MOD_ModuleVersion 32
#define MOD_ChannelCount 2

// Parameter per channel
#define MOD_ParamBlockOffset 0
#define MOD_ParamBlockSize 1
#define MOD_ParamCalcIndex(index) (index + MOD_ParamBlockOffset + _channelIndex * MOD_ParamBlockSize)

#define MOD_ChNumber                             0      // uint8_t
#define MOD_ChSecond                             0      // uint8_t
#define MOD_ChThird                              0      // uint8_t
#define MOD_ChCalculated                         0      // uint8_t
#define MOD_ChWrong                              0      // uint8_t

// Number
#define ParamMOD_ChNumber                            (knx.paramByte(MOD_ParamCalcIndex(MOD_ChNumber)))
// Second
#define ParamMOD_ChSecond                            (knx.paramByte(MOD_ParamCalcIndex(MOD_ChSecond)))
// Third
#define ParamMOD_ChThird                             (knx.paramByte(MOD_ParamCalcIndex(MOD_ChThird)))
// Calculated
#define ParamMOD_ChCalculated                        (knx.paramByte(MOD_ParamCalcIndex(MOD_ChCalculated)))
// Wrong
#define ParamMOD_ChWrong                             (knx.paramByte(MOD_ParamCalcIndex(MOD_ChWrong)))

// Parameter with single occurrence
#define MOD_Ch1Number                        0      // uint8_t
#define MOD_Ch1Second                        0      // uint8_t
#define MOD_Ch1Third                         0      // uint8_t
#define MOD_Ch1Calculated                    0      // uint8_t
#define MOD_Ch1Wrong                         0      // uint8_t
#define MOD_Ch2Number                        0      // uint8_t
#define MOD_Ch2Second                        0      // uint8_t
#define MOD_Ch2Third                         1      // uint8_t
#define MOD_Ch2Calculated                    4      // uint8_t
#define MOD_Ch2Wrong                         0      // uint8_t

// Number
#define ParamMOD_Ch1Number                       (knx.paramByte(MOD_Ch1Number))
// Second
#define ParamMOD_Ch1Second                       (knx.paramByte(MOD_Ch1Second))
// Third
#define ParamMOD_Ch1Third                        (knx.paramByte(MOD_Ch1Third))
// Calculated
#define ParamMOD_Ch1Calculated                   (knx.paramByte(MOD_Ch1Calculated))
// Wrong
#define ParamMOD_Ch1Wrong                        (knx.paramByte(MOD_Ch1Wrong))
// Number
#define ParamMOD_Ch2Number                       (knx.paramByte(MOD_Ch2Number))
// Second
#define ParamMOD_Ch2Second                       (knx.paramByte(MOD_Ch2Second))
// Third
#define ParamMOD_Ch2Third                        (knx.paramByte(MOD_Ch2Third))
// Calculated
#define ParamMOD_Ch2Calculated                   (knx.paramByte(MOD_Ch2Calculated))
// Wrong
#define ParamMOD_Ch2Wrong                        (knx.paramByte(MOD_Ch2Wrong))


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
