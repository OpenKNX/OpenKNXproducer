#pragma once


#define paramDelay(time) (uint32_t)( \
            (time & 0xC000) == 0xC000 ? (time & 0x3FFF) * 100 : \
            (time & 0xC000) == 0x0000 ? (time & 0x3FFF) * 1000 : \
            (time & 0xC000) == 0x4000 ? (time & 0x3FFF) * 60000 : \
            (time & 0xC000) == 0x8000 ? ((time & 0x3FFF) > 1000 ? 3600000000U : \
                                         (time & 0x3FFF) * 3600000U ) : 0 )
                                             
#define ETS_ModuleId_NONE 0
#define ETS_ModuleId_BASE 1
#define ETS_ModuleId_NET 2
#define ETS_ModuleId_UCT 3
#define ETS_ModuleId_SENS 4
#define ETS_ModuleId_WIRE 5
#define ETS_ModuleId_PM 6
#define ETS_ModuleId_SHC 7
#define ETS_ModuleId_BTN 8
#define ETS_ModuleId_BI 9
#define ETS_ModuleId_ADC 10
#define ETS_ModuleId_BUZZ 11
#define ETS_ModuleId_SLED 12
#define ETS_ModuleId_MTR 13
#define ETS_ModuleId_DFA 14
#define ETS_ModuleId_LOG 15
#define ETS_ModuleId_FCB 16
#define MAIN_FirmwareName "RaumController"
#define MAIN_OpenKnxId 0xA0
#define MAIN_ApplicationNumber 18
#define MAIN_ApplicationVersion 85
#define MAIN_FirmwareRevision 1
#define MAIN_ApplicationEncoding iso-8859-15
#define MAIN_ParameterSize 21601
#define MAIN_MaxKoNumber 1359
#define MAIN_OrderNumber "OpenKnxRaumController"
#define BASE_ModuleVersion 24
#define NET_ModuleVersion 6
#define UCT_ModuleVersion 5
#define SENS_ModuleVersion 75
#define WIRE_ModuleVersion 34
#define PM_ModuleVersion 58
#define SHC_ModuleVersion 8
#define BTN_ModuleVersion 6
#define BI_ModuleVersion 3
#define ADC_ModuleVersion 1
#define BUZZ_ModuleVersion 3
#define SLED_ModuleVersion 2
#define MTR_ModuleVersion 6
#define DFA_ModuleVersion 8
#define LOG_ModuleVersion 67
#define FCB_ModuleVersion 10
// Parameter with single occurrence


#define BASE_StartupDelayBase                     0      // 2 Bits, Bit 7-6
#define     BASE_StartupDelayBaseMask 0xC0
#define     BASE_StartupDelayBaseShift 6
#define BASE_StartupDelayTime                     0      // 14 Bits, Bit 13-0
#define     BASE_StartupDelayTimeMask 0x3FFF
#define     BASE_StartupDelayTimeShift 0
#define BASE_HeartbeatDelayBase                   2      // 2 Bits, Bit 7-6
#define     BASE_HeartbeatDelayBaseMask 0xC0
#define     BASE_HeartbeatDelayBaseShift 6
#define BASE_HeartbeatDelayTime                   2      // 14 Bits, Bit 13-0
#define     BASE_HeartbeatDelayTimeMask 0x3FFF
#define     BASE_HeartbeatDelayTimeShift 0
#define BASE_Timezone                             4      // 5 Bits, Bit 7-3
#define     BASE_TimezoneMask 0xF8
#define     BASE_TimezoneShift 3
#define BASE_CombinedTimeDate                     4      // 1 Bit, Bit 2
#define     BASE_CombinedTimeDateMask 0x04
#define     BASE_CombinedTimeDateShift 2
#define BASE_SummertimeAll                        4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeAllMask 0x03
#define     BASE_SummertimeAllShift 0
#define BASE_SummertimeDE                         4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeDEMask 0x03
#define     BASE_SummertimeDEShift 0
#define BASE_SummertimeWorld                      4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeWorldMask 0x03
#define     BASE_SummertimeWorldShift 0
#define BASE_SummertimeKO                         4      // 2 Bits, Bit 1-0
#define     BASE_SummertimeKOMask 0x03
#define     BASE_SummertimeKOShift 0
#define BASE_TimezoneCustom                       5      // char*, 63 Byte
#define     BASE_TimezoneCustomLength 63
#define BASE_Latitude                            69      // float (4 Byte)
#define BASE_Longitude                           73      // float (4 Byte)
#define BASE_Diagnose                            78      // 1 Bit, Bit 7
#define     BASE_DiagnoseMask 0x80
#define     BASE_DiagnoseShift 7
#define BASE_Watchdog                            78      // 1 Bit, Bit 6
#define     BASE_WatchdogMask 0x40
#define     BASE_WatchdogShift 6
#define BASE_ReadTimeDate                        78      // 1 Bit, Bit 5
#define     BASE_ReadTimeDateMask 0x20
#define     BASE_ReadTimeDateShift 5
#define BASE_HeartbeatExtended                   78      // 1 Bit, Bit 4
#define     BASE_HeartbeatExtendedMask 0x10
#define     BASE_HeartbeatExtendedShift 4
#define BASE_InternalTime                        78      // 1 Bit, Bit 3
#define     BASE_InternalTimeMask 0x08
#define     BASE_InternalTimeShift 3
#define BASE_ManualSave                          78      // 3 Bits, Bit 2-0
#define     BASE_ManualSaveMask 0x07
#define     BASE_ManualSaveShift 0
#define BASE_PeriodicSave                        79      // 8 Bits, Bit 7-0
#define BASE_Info1LedFunc                        80      // 16 Bits, Bit 15-0
#define BASE_Info2LedFunc                        82      // 16 Bits, Bit 15-0
#define BASE_Info3LedFunc                        84      // 16 Bits, Bit 15-0
#define BASE_DefaultLedFunc                      86      // 1 Bit, Bit 7
#define     BASE_DefaultLedFuncMask 0x80
#define     BASE_DefaultLedFuncShift 7
#define BASE_Dummy                               109      // uint8_t
#define BASE_ModuleEnabled_NET                   110      // 1 Bit, Bit 6
#define     BASE_ModuleEnabled_NETMask 0x40
#define     BASE_ModuleEnabled_NETShift 6
#define BASE_ModuleEnabled_UCT                   110      // 1 Bit, Bit 5
#define     BASE_ModuleEnabled_UCTMask 0x20
#define     BASE_ModuleEnabled_UCTShift 5
#define BASE_ModuleEnabled_SENS                  110      // 1 Bit, Bit 4
#define     BASE_ModuleEnabled_SENSMask 0x10
#define     BASE_ModuleEnabled_SENSShift 4
#define BASE_ModuleEnabled_WIRE                  110      // 1 Bit, Bit 3
#define     BASE_ModuleEnabled_WIREMask 0x08
#define     BASE_ModuleEnabled_WIREShift 3
#define BASE_ModuleEnabled_PM                    110      // 1 Bit, Bit 2
#define     BASE_ModuleEnabled_PMMask 0x04
#define     BASE_ModuleEnabled_PMShift 2
#define BASE_ModuleEnabled_SHC                   110      // 1 Bit, Bit 1
#define     BASE_ModuleEnabled_SHCMask 0x02
#define     BASE_ModuleEnabled_SHCShift 1
#define BASE_ModuleEnabled_BTN                   110      // 1 Bit, Bit 0
#define     BASE_ModuleEnabled_BTNMask 0x01
#define     BASE_ModuleEnabled_BTNShift 0
#define BASE_ModuleEnabled_BI                    111      // 1 Bit, Bit 7
#define     BASE_ModuleEnabled_BIMask 0x80
#define     BASE_ModuleEnabled_BIShift 7
#define BASE_ModuleEnabled_ADC                   111      // 1 Bit, Bit 6
#define     BASE_ModuleEnabled_ADCMask 0x40
#define     BASE_ModuleEnabled_ADCShift 6
#define BASE_ModuleEnabled_BUZZ                  111      // 1 Bit, Bit 5
#define     BASE_ModuleEnabled_BUZZMask 0x20
#define     BASE_ModuleEnabled_BUZZShift 5
#define BASE_ModuleEnabled_SLED                  111      // 1 Bit, Bit 4
#define     BASE_ModuleEnabled_SLEDMask 0x10
#define     BASE_ModuleEnabled_SLEDShift 4
#define BASE_ModuleEnabled_MTR                   111      // 1 Bit, Bit 3
#define     BASE_ModuleEnabled_MTRMask 0x08
#define     BASE_ModuleEnabled_MTRShift 3
#define BASE_ModuleEnabled_DFA                   111      // 1 Bit, Bit 2
#define     BASE_ModuleEnabled_DFAMask 0x04
#define     BASE_ModuleEnabled_DFAShift 2
#define BASE_ModuleEnabled_LOG                   111      // 1 Bit, Bit 1
#define     BASE_ModuleEnabled_LOGMask 0x02
#define     BASE_ModuleEnabled_LOGShift 1
#define BASE_ModuleEnabled_FCB                   111      // 1 Bit, Bit 0
#define     BASE_ModuleEnabled_FCBMask 0x01
#define     BASE_ModuleEnabled_FCBShift 0

// Zeitbasis
#define ParamBASE_StartupDelayBase                    ((knx.paramByte(BASE_StartupDelayBase) & BASE_StartupDelayBaseMask) >> BASE_StartupDelayBaseShift)
// Zeit
#define ParamBASE_StartupDelayTime                    (knx.paramWord(BASE_StartupDelayTime) & BASE_StartupDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamBASE_StartupDelayTimeMS                  (paramDelay(knx.paramWord(BASE_StartupDelayTime)))
// Zeitbasis
#define ParamBASE_HeartbeatDelayBase                  ((knx.paramByte(BASE_HeartbeatDelayBase) & BASE_HeartbeatDelayBaseMask) >> BASE_HeartbeatDelayBaseShift)
// Zeit
#define ParamBASE_HeartbeatDelayTime                  (knx.paramWord(BASE_HeartbeatDelayTime) & BASE_HeartbeatDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamBASE_HeartbeatDelayTimeMS                (paramDelay(knx.paramWord(BASE_HeartbeatDelayTime)))
// Zeitzone
#define ParamBASE_Timezone                            ((knx.paramByte(BASE_Timezone) & BASE_TimezoneMask) >> BASE_TimezoneShift)
// Empfangen über
#define ParamBASE_CombinedTimeDate                    ((bool)(knx.paramByte(BASE_CombinedTimeDate) & BASE_CombinedTimeDateMask))
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeAll                       (knx.paramByte(BASE_SummertimeAll) & BASE_SummertimeAllMask)
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeDE                        (knx.paramByte(BASE_SummertimeDE) & BASE_SummertimeDEMask)
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeWorld                     (knx.paramByte(BASE_SummertimeWorld) & BASE_SummertimeWorldMask)
// Sommerzeit ermitteln durch
#define ParamBASE_SummertimeKO                        (knx.paramByte(BASE_SummertimeKO) & BASE_SummertimeKOMask)
// POSIX TZ-String
#define ParamBASE_TimezoneCustom                      (knx.paramData(BASE_TimezoneCustom))
#define ParamBASE_TimezoneCustomStr                   (knx.paramString(BASE_TimezoneCustom, BASE_TimezoneCustomLength))
// Breitengrad
#define ParamBASE_Latitude                            (knx.paramFloat(BASE_Latitude, Float_Enc_IEEE754Single))
// Längengrad
#define ParamBASE_Longitude                           (knx.paramFloat(BASE_Longitude, Float_Enc_IEEE754Single))
// Diagnoseobjekt anzeigen
#define ParamBASE_Diagnose                            ((bool)(knx.paramByte(BASE_Diagnose) & BASE_DiagnoseMask))
// Watchdog aktivieren
#define ParamBASE_Watchdog                            ((bool)(knx.paramByte(BASE_Watchdog) & BASE_WatchdogMask))
// Bei Neustart vom Bus lesen
#define ParamBASE_ReadTimeDate                        ((bool)(knx.paramByte(BASE_ReadTimeDate) & BASE_ReadTimeDateMask))
// Erweitertes "In Betrieb"
#define ParamBASE_HeartbeatExtended                   ((bool)(knx.paramByte(BASE_HeartbeatExtended) & BASE_HeartbeatExtendedMask))
// InternalTime
#define ParamBASE_InternalTime                        ((bool)(knx.paramByte(BASE_InternalTime) & BASE_InternalTimeMask))
// Manuelles speichern
#define ParamBASE_ManualSave                          (knx.paramByte(BASE_ManualSave) & BASE_ManualSaveMask)
// Zyklisches speichern
#define ParamBASE_PeriodicSave                        (knx.paramByte(BASE_PeriodicSave))
// Info1
#define ParamBASE_Info1LedFunc                        (knx.paramWord(BASE_Info1LedFunc))
// Info2
#define ParamBASE_Info2LedFunc                        (knx.paramWord(BASE_Info2LedFunc))
// Info3
#define ParamBASE_Info3LedFunc                        (knx.paramWord(BASE_Info3LedFunc))
// 
#define ParamBASE_DefaultLedFunc                      ((bool)(knx.paramByte(BASE_DefaultLedFunc) & BASE_DefaultLedFuncMask))
// 
#define ParamBASE_Dummy                               (knx.paramByte(BASE_Dummy))
// NET
#define ParamBASE_ModuleEnabled_NET                   ((bool)(knx.paramByte(BASE_ModuleEnabled_NET) & BASE_ModuleEnabled_NETMask))
// UCT
#define ParamBASE_ModuleEnabled_UCT                   ((bool)(knx.paramByte(BASE_ModuleEnabled_UCT) & BASE_ModuleEnabled_UCTMask))
// SENS
#define ParamBASE_ModuleEnabled_SENS                  ((bool)(knx.paramByte(BASE_ModuleEnabled_SENS) & BASE_ModuleEnabled_SENSMask))
// WIRE
#define ParamBASE_ModuleEnabled_WIRE                  ((bool)(knx.paramByte(BASE_ModuleEnabled_WIRE) & BASE_ModuleEnabled_WIREMask))
// PM
#define ParamBASE_ModuleEnabled_PM                    ((bool)(knx.paramByte(BASE_ModuleEnabled_PM) & BASE_ModuleEnabled_PMMask))
// SHC
#define ParamBASE_ModuleEnabled_SHC                   ((bool)(knx.paramByte(BASE_ModuleEnabled_SHC) & BASE_ModuleEnabled_SHCMask))
// BTN
#define ParamBASE_ModuleEnabled_BTN                   ((bool)(knx.paramByte(BASE_ModuleEnabled_BTN) & BASE_ModuleEnabled_BTNMask))
// BI
#define ParamBASE_ModuleEnabled_BI                    ((bool)(knx.paramByte(BASE_ModuleEnabled_BI) & BASE_ModuleEnabled_BIMask))
// ADC
#define ParamBASE_ModuleEnabled_ADC                   ((bool)(knx.paramByte(BASE_ModuleEnabled_ADC) & BASE_ModuleEnabled_ADCMask))
// BUZZ
#define ParamBASE_ModuleEnabled_BUZZ                  ((bool)(knx.paramByte(BASE_ModuleEnabled_BUZZ) & BASE_ModuleEnabled_BUZZMask))
// SLED
#define ParamBASE_ModuleEnabled_SLED                  ((bool)(knx.paramByte(BASE_ModuleEnabled_SLED) & BASE_ModuleEnabled_SLEDMask))
// MTR
#define ParamBASE_ModuleEnabled_MTR                   ((bool)(knx.paramByte(BASE_ModuleEnabled_MTR) & BASE_ModuleEnabled_MTRMask))
// DFA
#define ParamBASE_ModuleEnabled_DFA                   ((bool)(knx.paramByte(BASE_ModuleEnabled_DFA) & BASE_ModuleEnabled_DFAMask))
// LOG
#define ParamBASE_ModuleEnabled_LOG                   ((bool)(knx.paramByte(BASE_ModuleEnabled_LOG) & BASE_ModuleEnabled_LOGMask))
// FCB
#define ParamBASE_ModuleEnabled_FCB                   ((bool)(knx.paramByte(BASE_ModuleEnabled_FCB) & BASE_ModuleEnabled_FCBMask))

#define BASE_KoHeartbeat 1
#define BASE_KoTime 2
#define BASE_KoDate 3
#define BASE_KoDateTime 4
#define BASE_KoIsSummertime 5
#define BASE_KoManualSave 6
#define BASE_KoDiagnose 7

// In Betrieb
#define KoBASE_Heartbeat                           (knx.getGroupObject(BASE_KoHeartbeat))
// Uhrzeit
#define KoBASE_Time                                (knx.getGroupObject(BASE_KoTime))
// Datum
#define KoBASE_Date                                (knx.getGroupObject(BASE_KoDate))
// Uhrzeit/Datum
#define KoBASE_DateTime                            (knx.getGroupObject(BASE_KoDateTime))
// Sommerzeit aktiv
#define KoBASE_IsSummertime                        (knx.getGroupObject(BASE_KoIsSummertime))
// Speichern
#define KoBASE_ManualSave                          (knx.getGroupObject(BASE_KoManualSave))
// Diagnose
#define KoBASE_Diagnose                            (knx.getGroupObject(BASE_KoDiagnose))

#define NET_HostAddress                         114      // IP address, 4 Byte
#define NET_SubnetMask                          118      // IP address, 4 Byte
#define NET_GatewayAddress                      122      // IP address, 4 Byte
#define NET_NameserverAddress                   126      // IP address, 4 Byte
#define NET_CustomHostname                      130      // 1 Bit, Bit 7
#define     NET_CustomHostnameMask 0x80
#define     NET_CustomHostnameShift 7
#define NET_StaticIP                            130      // 1 Bit, Bit 6
#define     NET_StaticIPMask 0x40
#define     NET_StaticIPShift 6
#define NET_mDNS                                131      // 1 Bit, Bit 7
#define     NET_mDNSMask 0x80
#define     NET_mDNSShift 7
#define NET_HTTP                                131      // 1 Bit, Bit 6
#define     NET_HTTPMask 0x40
#define     NET_HTTPShift 6
#define NET_NTP                                 131      // 1 Bit, Bit 5
#define     NET_NTPMask 0x20
#define     NET_NTPShift 5
#define NET_OTAUpdate                           131      // 2 Bits, Bit 4-3
#define     NET_OTAUpdateMask 0x18
#define     NET_OTAUpdateShift 3
#define NET_HostName                            132      // char*, 24 Byte
#define     NET_HostNameLength 24
#define NET_LanMode                             173      // 4 Bits, Bit 7-4
#define     NET_LanModeMask 0xF0
#define     NET_LanModeShift 4
#define NET_NTPServer                           174      // char*, 50 Byte
#define     NET_NTPServerLength 50

// IP-Adresse
#define ParamNET_HostAddress                         (knx.paramInt(NET_HostAddress))
// Subnetzsmaske
#define ParamNET_SubnetMask                          (knx.paramInt(NET_SubnetMask))
// Standardgateway
#define ParamNET_GatewayAddress                      (knx.paramInt(NET_GatewayAddress))
// Nameserver
#define ParamNET_NameserverAddress                   (knx.paramInt(NET_NameserverAddress))
// Hostname anpassen
#define ParamNET_CustomHostname                      ((bool)(knx.paramByte(NET_CustomHostname) & NET_CustomHostnameMask))
// DHCP
#define ParamNET_StaticIP                            ((bool)(knx.paramByte(NET_StaticIP) & NET_StaticIPMask))
// mDNS
#define ParamNET_mDNS                                ((bool)(knx.paramByte(NET_mDNS) & NET_mDNSMask))
// Weberver
#define ParamNET_HTTP                                ((bool)(knx.paramByte(NET_HTTP) & NET_HTTPMask))
// NTP-Client
#define ParamNET_NTP                                 ((bool)(knx.paramByte(NET_NTP) & NET_NTPMask))
// OTA-Update
#define ParamNET_OTAUpdate                           ((knx.paramByte(NET_OTAUpdate) & NET_OTAUpdateMask) >> NET_OTAUpdateShift)
// Hostname
#define ParamNET_HostName                            (knx.paramData(NET_HostName))
#define ParamNET_HostNameStr                         (knx.paramString(NET_HostName, NET_HostNameLength))
// LAN-Modus
#define ParamNET_LanMode                             ((knx.paramByte(NET_LanMode) & NET_LanModeMask) >> NET_LanModeShift)
// Zeitserver
#define ParamNET_NTPServer                           (knx.paramData(NET_NTPServer))
#define ParamNET_NTPServerStr                        (knx.paramString(NET_NTPServer, NET_NTPServerLength))



#define SENS_Error                               225      // 1 Bit, Bit 7
#define     SENS_ErrorMask 0x80
#define     SENS_ErrorShift 7
#define SENS_Dewpoint                            225      // 1 Bit, Bit 6
#define     SENS_DewpointMask 0x40
#define     SENS_DewpointShift 6
#define SENS_Comfort                             225      // 1 Bit, Bit 5
#define     SENS_ComfortMask 0x20
#define     SENS_ComfortShift 5
#define SENS_Airquality                          225      // 1 Bit, Bit 4
#define     SENS_AirqualityMask 0x10
#define     SENS_AirqualityShift 4
#define SENS_Accuracy                            225      // 1 Bit, Bit 3
#define     SENS_AccuracyMask 0x08
#define     SENS_AccuracyShift 3
#define SENS_DeleteData                          225      // 1 Bit, Bit 2
#define     SENS_DeleteDataMask 0x04
#define     SENS_DeleteDataShift 2
#define SENS_TempOffset                          226      // int8_t
#define SENS_TempCycleBase                       227      // 2 Bits, Bit 7-6
#define     SENS_TempCycleBaseMask 0xC0
#define     SENS_TempCycleBaseShift 6
#define SENS_TempCycleTime                       227      // 14 Bits, Bit 13-0
#define     SENS_TempCycleTimeMask 0x3FFF
#define     SENS_TempCycleTimeShift 0
#define SENS_TempDeltaAbs                        229      // uint16_t
#define SENS_TempDeltaPercent                    231      // uint8_t
#define SENS_TempSmooth                          232      // uint8_t
#define SENS_TempExtCount                        233      // 2 Bits, Bit 1-0
#define     SENS_TempExtCountMask 0x03
#define     SENS_TempExtCountShift 0
#define SENS_TempExtRead                         233      // 1 Bit, Bit 2
#define     SENS_TempExtReadMask 0x04
#define     SENS_TempExtReadShift 2
#define SENS_TempIntPercent                      234      // uint8_t
#define SENS_TempExt1Percent                     235      // uint8_t
#define SENS_TempExt2Percent                     236      // uint8_t
#define SENS_HumOffset                           237      // int8_t
#define SENS_HumCycleBase                        238      // 2 Bits, Bit 7-6
#define     SENS_HumCycleBaseMask 0xC0
#define     SENS_HumCycleBaseShift 6
#define SENS_HumCycleTime                        238      // 14 Bits, Bit 13-0
#define     SENS_HumCycleTimeMask 0x3FFF
#define     SENS_HumCycleTimeShift 0
#define SENS_HumDeltaAbs                         240      // uint16_t
#define SENS_HumDeltaPercent                     242      // uint8_t
#define SENS_HumSmooth                           243      // uint8_t
#define SENS_HumExtCount                         244      // 2 Bits, Bit 1-0
#define     SENS_HumExtCountMask 0x03
#define     SENS_HumExtCountShift 0
#define SENS_HumExtRead                          244      // 1 Bit, Bit 2
#define     SENS_HumExtReadMask 0x04
#define     SENS_HumExtReadShift 2
#define SENS_HumIntPercent                       245      // uint8_t
#define SENS_HumExt1Percent                      246      // uint8_t
#define SENS_HumExt2Percent                      247      // uint8_t
#define SENS_PreOffset                           248      // int8_t
#define SENS_PreCycleBase                        249      // 2 Bits, Bit 7-6
#define     SENS_PreCycleBaseMask 0xC0
#define     SENS_PreCycleBaseShift 6
#define SENS_PreCycleTime                        249      // 14 Bits, Bit 13-0
#define     SENS_PreCycleTimeMask 0x3FFF
#define     SENS_PreCycleTimeShift 0
#define SENS_PreDeltaAbs                         251      // uint16_t
#define SENS_PreDeltaPercent                     253      // uint8_t
#define SENS_PreSmooth                           254      // uint8_t
#define SENS_PreExtCount                         255      // 2 Bits, Bit 1-0
#define     SENS_PreExtCountMask 0x03
#define     SENS_PreExtCountShift 0
#define SENS_PreExtRead                          255      // 1 Bit, Bit 2
#define     SENS_PreExtReadMask 0x04
#define     SENS_PreExtReadShift 2
#define SENS_PreIntPercent                       256      // uint8_t
#define SENS_PreExt1Percent                      257      // uint8_t
#define SENS_PreExt2Percent                      258      // uint8_t
#define SENS_VocOffset                           259      // int8_t
#define SENS_VocCycleBase                        260      // 2 Bits, Bit 7-6
#define     SENS_VocCycleBaseMask 0xC0
#define     SENS_VocCycleBaseShift 6
#define SENS_VocCycleTime                        260      // 14 Bits, Bit 13-0
#define     SENS_VocCycleTimeMask 0x3FFF
#define     SENS_VocCycleTimeShift 0
#define SENS_VocDeltaAbs                         262      // uint16_t
#define SENS_VocDeltaPercent                     264      // uint8_t
#define SENS_VocSmooth                           265      // uint8_t
#define SENS_VocExtCount                         266      // 2 Bits, Bit 1-0
#define     SENS_VocExtCountMask 0x03
#define     SENS_VocExtCountShift 0
#define SENS_VocExtRead                          266      // 1 Bit, Bit 2
#define     SENS_VocExtReadMask 0x04
#define     SENS_VocExtReadShift 2
#define SENS_VocIntPercent                       267      // uint8_t
#define SENS_VocExt1Percent                      268      // uint8_t
#define SENS_VocExt2Percent                      269      // uint8_t
#define SENS_Co2Offset                           270      // int8_t
#define SENS_Co2CycleBase                        271      // 2 Bits, Bit 7-6
#define     SENS_Co2CycleBaseMask 0xC0
#define     SENS_Co2CycleBaseShift 6
#define SENS_Co2CycleTime                        271      // 14 Bits, Bit 13-0
#define     SENS_Co2CycleTimeMask 0x3FFF
#define     SENS_Co2CycleTimeShift 0
#define SENS_Co2DeltaAbs                         273      // uint16_t
#define SENS_Co2DeltaPercent                     275      // uint8_t
#define SENS_Co2Smooth                           276      // uint8_t
#define SENS_Co2ExtCount                         277      // 2 Bits, Bit 1-0
#define     SENS_Co2ExtCountMask 0x03
#define     SENS_Co2ExtCountShift 0
#define SENS_Co2ExtRead                          277      // 1 Bit, Bit 2
#define     SENS_Co2ExtReadMask 0x04
#define     SENS_Co2ExtReadShift 2
#define SENS_Co2IntPercent                       278      // uint8_t
#define SENS_Co2Ext1Percent                      279      // uint8_t
#define SENS_Co2Ext2Percent                      280      // uint8_t
#define SENS_DewOffset                           282      // int8_t
#define SENS_DewCycleBase                        283      // 2 Bits, Bit 7-6
#define     SENS_DewCycleBaseMask 0xC0
#define     SENS_DewCycleBaseShift 6
#define SENS_DewCycleTime                        283      // 14 Bits, Bit 13-0
#define     SENS_DewCycleTimeMask 0x3FFF
#define     SENS_DewCycleTimeShift 0
#define SENS_DewDeltaAbs                         285      // uint16_t
#define SENS_DewDeltaPercent                     287      // uint8_t
#define SENS_DewSmooth                           288      // uint8_t
#define SENS_LuxOffset                           289      // int8_t
#define SENS_LuxCycleBase                        290      // 2 Bits, Bit 7-6
#define     SENS_LuxCycleBaseMask 0xC0
#define     SENS_LuxCycleBaseShift 6
#define SENS_LuxCycleTime                        290      // 14 Bits, Bit 13-0
#define     SENS_LuxCycleTimeMask 0x3FFF
#define     SENS_LuxCycleTimeShift 0
#define SENS_LuxDeltaAbs                         292      // uint16_t
#define SENS_LuxDeltaPercent                     294      // uint8_t
#define SENS_LuxSmooth                           295      // uint8_t
#define SENS_LuxExtCount                         296      // 2 Bits, Bit 1-0
#define     SENS_LuxExtCountMask 0x03
#define     SENS_LuxExtCountShift 0
#define SENS_LuxExtRead                          296      // 1 Bit, Bit 2
#define     SENS_LuxExtReadMask 0x04
#define     SENS_LuxExtReadShift 2
#define SENS_LuxIntPercent                       297      // uint8_t
#define SENS_LuxExt1Percent                      298      // uint8_t
#define SENS_LuxExt2Percent                      299      // uint8_t
#define SENS_TofOffset                           300      // int8_t
#define SENS_TofCycleBase                        301      // 2 Bits, Bit 7-6
#define     SENS_TofCycleBaseMask 0xC0
#define     SENS_TofCycleBaseShift 6
#define SENS_TofCycleTime                        301      // 14 Bits, Bit 13-0
#define     SENS_TofCycleTimeMask 0x3FFF
#define     SENS_TofCycleTimeShift 0
#define SENS_TofDeltaAbs                         303      // uint16_t
#define SENS_TofDeltaPercent                     305      // uint8_t
#define SENS_TofSmooth                           306      // uint8_t
#define SENS_TofExtCount                         307      // 2 Bits, Bit 1-0
#define     SENS_TofExtCountMask 0x03
#define     SENS_TofExtCountShift 0
#define SENS_TofExtRead                          307      // 1 Bit, Bit 2
#define     SENS_TofExtReadMask 0x04
#define     SENS_TofExtReadShift 2
#define SENS_TofIntPercent                       308      // uint8_t
#define SENS_TofExt1Percent                      309      // uint8_t
#define SENS_TofExt2Percent                      310      // uint8_t
#define SENS_TempSensor                          311      // 4 Bits, Bit 7-4
#define     SENS_TempSensorMask 0xF0
#define     SENS_TempSensorShift 4
#define SENS_HumSensor                           311      // 4 Bits, Bit 3-0
#define     SENS_HumSensorMask 0x0F
#define     SENS_HumSensorShift 0
#define SENS_PreSensor                           312      // 4 Bits, Bit 7-4
#define     SENS_PreSensorMask 0xF0
#define     SENS_PreSensorShift 4
#define SENS_VocSensor                           312      // 4 Bits, Bit 3-0
#define     SENS_VocSensorMask 0x0F
#define     SENS_VocSensorShift 0
#define SENS_Co2Sensor                           313      // 4 Bits, Bit 7-4
#define     SENS_Co2SensorMask 0xF0
#define     SENS_Co2SensorShift 4
#define SENS_LuxSensor                           313      // 4 Bits, Bit 3-0
#define     SENS_LuxSensorMask 0x0F
#define     SENS_LuxSensorShift 0
#define SENS_TofSensor                           314      // 4 Bits, Bit 7-4
#define     SENS_TofSensorMask 0xF0
#define     SENS_TofSensorShift 4
#define SENS_SCD41MeasureIntervalDelayBase       315      // 2 Bits, Bit 7-6
#define     SENS_SCD41MeasureIntervalDelayBaseMask 0xC0
#define     SENS_SCD41MeasureIntervalDelayBaseShift 6
#define SENS_SCD41MeasureIntervalDelayTime       315      // 14 Bits, Bit 13-0
#define     SENS_SCD41MeasureIntervalDelayTimeMask 0x3FFF
#define     SENS_SCD41MeasureIntervalDelayTimeShift 0
#define SENS_PT1000NumWires                      317      // 2 Bits, Bit 7-6
#define     SENS_PT1000NumWiresMask 0xC0
#define     SENS_PT1000NumWiresShift 6
#define SENS_PT100PT1000                         317      // 1 Bit, Bit 5
#define     SENS_PT100PT1000Mask 0x20
#define     SENS_PT100PT1000Shift 5

// Fehlerobjekt für Standardmesswerte anzeigen
#define ParamSENS_Error                               ((bool)(knx.paramByte(SENS_Error) & SENS_ErrorMask))
// Taupunkt berechnen
#define ParamSENS_Dewpoint                            ((bool)(knx.paramByte(SENS_Dewpoint) & SENS_DewpointMask))
// Behaglichkeitszone ausgeben
#define ParamSENS_Comfort                             ((bool)(knx.paramByte(SENS_Comfort) & SENS_ComfortMask))
// Luftqualitätsampel ausgeben
#define ParamSENS_Airquality                          ((bool)(knx.paramByte(SENS_Airquality) & SENS_AirqualityMask))
// Kalibrierungsfortschritt ausgeben
#define ParamSENS_Accuracy                            ((bool)(knx.paramByte(SENS_Accuracy) & SENS_AccuracyMask))
// Kalibrierungsdaten löschen
#define ParamSENS_DeleteData                          ((bool)(knx.paramByte(SENS_DeleteData) & SENS_DeleteDataMask))
// Temperatur anpassen (interner Messwert)
#define ParamSENS_TempOffset                          ((int8_t)knx.paramByte(SENS_TempOffset))
// Zeitbasis
#define ParamSENS_TempCycleBase                       ((knx.paramByte(SENS_TempCycleBase) & SENS_TempCycleBaseMask) >> SENS_TempCycleBaseShift)
// Zeit
#define ParamSENS_TempCycleTime                       (knx.paramWord(SENS_TempCycleTime) & SENS_TempCycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_TempCycleTimeMS                     (paramDelay(knx.paramWord(SENS_TempCycleTime)))
// Temperatur bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_TempDeltaAbs                        (knx.paramWord(SENS_TempDeltaAbs))
// Temperatur bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_TempDeltaPercent                    (knx.paramByte(SENS_TempDeltaPercent))
// Temperatur glätten: P =
#define ParamSENS_TempSmooth                          (knx.paramByte(SENS_TempSmooth))
// Externe Messwerte berücksichtigen
#define ParamSENS_TempExtCount                        (knx.paramByte(SENS_TempExtCount) & SENS_TempExtCountMask)
//     Externe Messwerte beim Start lesen
#define ParamSENS_TempExtRead                         ((bool)(knx.paramByte(SENS_TempExtRead) & SENS_TempExtReadMask))
//     Anteil interner Messwert
#define ParamSENS_TempIntPercent                      (knx.paramByte(SENS_TempIntPercent))
//     Anteil externer Messwert 1
#define ParamSENS_TempExt1Percent                     (knx.paramByte(SENS_TempExt1Percent))
//     Anteil externer Messwert 2
#define ParamSENS_TempExt2Percent                     (knx.paramByte(SENS_TempExt2Percent))
// Luftfeuchte anpassen (interner Messwert)
#define ParamSENS_HumOffset                           ((int8_t)knx.paramByte(SENS_HumOffset))
// Zeitbasis
#define ParamSENS_HumCycleBase                        ((knx.paramByte(SENS_HumCycleBase) & SENS_HumCycleBaseMask) >> SENS_HumCycleBaseShift)
// Zeit
#define ParamSENS_HumCycleTime                        (knx.paramWord(SENS_HumCycleTime) & SENS_HumCycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_HumCycleTimeMS                      (paramDelay(knx.paramWord(SENS_HumCycleTime)))
// Luftfeuchte bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_HumDeltaAbs                         (knx.paramWord(SENS_HumDeltaAbs))
// Luftfeuchte bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_HumDeltaPercent                     (knx.paramByte(SENS_HumDeltaPercent))
// Luftfeuchte glätten: P =
#define ParamSENS_HumSmooth                           (knx.paramByte(SENS_HumSmooth))
// Externe Messwerte berücksichtigen
#define ParamSENS_HumExtCount                         (knx.paramByte(SENS_HumExtCount) & SENS_HumExtCountMask)
//     Externe Messwerte beim Start lesen
#define ParamSENS_HumExtRead                          ((bool)(knx.paramByte(SENS_HumExtRead) & SENS_HumExtReadMask))
//     Anteil interner Messwert
#define ParamSENS_HumIntPercent                       (knx.paramByte(SENS_HumIntPercent))
//     Anteil externer Messwert 1
#define ParamSENS_HumExt1Percent                      (knx.paramByte(SENS_HumExt1Percent))
//     Anteil externer Messwert 2
#define ParamSENS_HumExt2Percent                      (knx.paramByte(SENS_HumExt2Percent))
// Luftdruck anpassen (interner Messwert)
#define ParamSENS_PreOffset                           ((int8_t)knx.paramByte(SENS_PreOffset))
// Zeitbasis
#define ParamSENS_PreCycleBase                        ((knx.paramByte(SENS_PreCycleBase) & SENS_PreCycleBaseMask) >> SENS_PreCycleBaseShift)
// Zeit
#define ParamSENS_PreCycleTime                        (knx.paramWord(SENS_PreCycleTime) & SENS_PreCycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_PreCycleTimeMS                      (paramDelay(knx.paramWord(SENS_PreCycleTime)))
// Luftdruck bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_PreDeltaAbs                         (knx.paramWord(SENS_PreDeltaAbs))
// Luftdruck bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_PreDeltaPercent                     (knx.paramByte(SENS_PreDeltaPercent))
// Luftdruck glätten: P =
#define ParamSENS_PreSmooth                           (knx.paramByte(SENS_PreSmooth))
// Externe Messwerte berücksichtigen
#define ParamSENS_PreExtCount                         (knx.paramByte(SENS_PreExtCount) & SENS_PreExtCountMask)
//     Externe Messwerte beim Start lesen
#define ParamSENS_PreExtRead                          ((bool)(knx.paramByte(SENS_PreExtRead) & SENS_PreExtReadMask))
//     Anteil interner Messwert
#define ParamSENS_PreIntPercent                       (knx.paramByte(SENS_PreIntPercent))
//     Anteil externer Messwert 1
#define ParamSENS_PreExt1Percent                      (knx.paramByte(SENS_PreExt1Percent))
//     Anteil externer Messwert 2
#define ParamSENS_PreExt2Percent                      (knx.paramByte(SENS_PreExt2Percent))
// VOC anpassen (interner Messwert)
#define ParamSENS_VocOffset                           ((int8_t)knx.paramByte(SENS_VocOffset))
// Zeitbasis
#define ParamSENS_VocCycleBase                        ((knx.paramByte(SENS_VocCycleBase) & SENS_VocCycleBaseMask) >> SENS_VocCycleBaseShift)
// Zeit
#define ParamSENS_VocCycleTime                        (knx.paramWord(SENS_VocCycleTime) & SENS_VocCycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_VocCycleTimeMS                      (paramDelay(knx.paramWord(SENS_VocCycleTime)))
// VOC bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_VocDeltaAbs                         (knx.paramWord(SENS_VocDeltaAbs))
// VOC bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_VocDeltaPercent                     (knx.paramByte(SENS_VocDeltaPercent))
// VOC glätten: P =
#define ParamSENS_VocSmooth                           (knx.paramByte(SENS_VocSmooth))
// Externe Messwerte berücksichtigen
#define ParamSENS_VocExtCount                         (knx.paramByte(SENS_VocExtCount) & SENS_VocExtCountMask)
//     Externe Messwerte beim Start lesen
#define ParamSENS_VocExtRead                          ((bool)(knx.paramByte(SENS_VocExtRead) & SENS_VocExtReadMask))
//     Anteil interner Messwert
#define ParamSENS_VocIntPercent                       (knx.paramByte(SENS_VocIntPercent))
//     Anteil externer Messwert 1
#define ParamSENS_VocExt1Percent                      (knx.paramByte(SENS_VocExt1Percent))
//     Anteil externer Messwert 2
#define ParamSENS_VocExt2Percent                      (knx.paramByte(SENS_VocExt2Percent))
// CO2 anpassen (interner Messwert)
#define ParamSENS_Co2Offset                           ((int8_t)knx.paramByte(SENS_Co2Offset))
// Zeitbasis
#define ParamSENS_Co2CycleBase                        ((knx.paramByte(SENS_Co2CycleBase) & SENS_Co2CycleBaseMask) >> SENS_Co2CycleBaseShift)
// Zeit
#define ParamSENS_Co2CycleTime                        (knx.paramWord(SENS_Co2CycleTime) & SENS_Co2CycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_Co2CycleTimeMS                      (paramDelay(knx.paramWord(SENS_Co2CycleTime)))
// CO2 bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_Co2DeltaAbs                         (knx.paramWord(SENS_Co2DeltaAbs))
// CO2 bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_Co2DeltaPercent                     (knx.paramByte(SENS_Co2DeltaPercent))
// CO2 glätten: P =
#define ParamSENS_Co2Smooth                           (knx.paramByte(SENS_Co2Smooth))
// Externe Messwerte berücksichtigen
#define ParamSENS_Co2ExtCount                         (knx.paramByte(SENS_Co2ExtCount) & SENS_Co2ExtCountMask)
//     Externe Messwerte beim Start lesen
#define ParamSENS_Co2ExtRead                          ((bool)(knx.paramByte(SENS_Co2ExtRead) & SENS_Co2ExtReadMask))
//     Anteil interner Messwert
#define ParamSENS_Co2IntPercent                       (knx.paramByte(SENS_Co2IntPercent))
//     Anteil externer Messwert 1
#define ParamSENS_Co2Ext1Percent                      (knx.paramByte(SENS_Co2Ext1Percent))
//     Anteil externer Messwert 2
#define ParamSENS_Co2Ext2Percent                      (knx.paramByte(SENS_Co2Ext2Percent))
// Taupunkt anpassen
#define ParamSENS_DewOffset                           ((int8_t)knx.paramByte(SENS_DewOffset))
// Zeitbasis
#define ParamSENS_DewCycleBase                        ((knx.paramByte(SENS_DewCycleBase) & SENS_DewCycleBaseMask) >> SENS_DewCycleBaseShift)
// Zeit
#define ParamSENS_DewCycleTime                        (knx.paramWord(SENS_DewCycleTime) & SENS_DewCycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_DewCycleTimeMS                      (paramDelay(knx.paramWord(SENS_DewCycleTime)))
// Taupunkt bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_DewDeltaAbs                         (knx.paramWord(SENS_DewDeltaAbs))
// Taupunkt bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_DewDeltaPercent                     (knx.paramByte(SENS_DewDeltaPercent))
// Taupunkt glätten: P =
#define ParamSENS_DewSmooth                           (knx.paramByte(SENS_DewSmooth))
// Helligkeit anpassen (interner Messwert)
#define ParamSENS_LuxOffset                           ((int8_t)knx.paramByte(SENS_LuxOffset))
// Zeitbasis
#define ParamSENS_LuxCycleBase                        ((knx.paramByte(SENS_LuxCycleBase) & SENS_LuxCycleBaseMask) >> SENS_LuxCycleBaseShift)
// Zeit
#define ParamSENS_LuxCycleTime                        (knx.paramWord(SENS_LuxCycleTime) & SENS_LuxCycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_LuxCycleTimeMS                      (paramDelay(knx.paramWord(SENS_LuxCycleTime)))
// Helligkeit bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_LuxDeltaAbs                         (knx.paramWord(SENS_LuxDeltaAbs))
// Helligkeit bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_LuxDeltaPercent                     (knx.paramByte(SENS_LuxDeltaPercent))
// Helligkeit glätten: P =
#define ParamSENS_LuxSmooth                           (knx.paramByte(SENS_LuxSmooth))
// Externe Messwerte berücksichtigen
#define ParamSENS_LuxExtCount                         (knx.paramByte(SENS_LuxExtCount) & SENS_LuxExtCountMask)
//     Externe Messwerte beim Start lesen
#define ParamSENS_LuxExtRead                          ((bool)(knx.paramByte(SENS_LuxExtRead) & SENS_LuxExtReadMask))
//     Anteil interner Messwert
#define ParamSENS_LuxIntPercent                       (knx.paramByte(SENS_LuxIntPercent))
//     Anteil externer Messwert 1
#define ParamSENS_LuxExt1Percent                      (knx.paramByte(SENS_LuxExt1Percent))
//     Anteil externer Messwert 2
#define ParamSENS_LuxExt2Percent                      (knx.paramByte(SENS_LuxExt2Percent))
// Entfernung anpassen (interner Messwert)
#define ParamSENS_TofOffset                           ((int8_t)knx.paramByte(SENS_TofOffset))
// Zeitbasis
#define ParamSENS_TofCycleBase                        ((knx.paramByte(SENS_TofCycleBase) & SENS_TofCycleBaseMask) >> SENS_TofCycleBaseShift)
// Zeit
#define ParamSENS_TofCycleTime                        (knx.paramWord(SENS_TofCycleTime) & SENS_TofCycleTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_TofCycleTimeMS                      (paramDelay(knx.paramWord(SENS_TofCycleTime)))
// Entfernung bei absoluter Abweichung senden(0=nicht senden)
#define ParamSENS_TofDeltaAbs                         (knx.paramWord(SENS_TofDeltaAbs))
// Entfernung bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamSENS_TofDeltaPercent                     (knx.paramByte(SENS_TofDeltaPercent))
// Entfernung glätten: P =
#define ParamSENS_TofSmooth                           (knx.paramByte(SENS_TofSmooth))
// Externe Messwerte berücksichtigen
#define ParamSENS_TofExtCount                         (knx.paramByte(SENS_TofExtCount) & SENS_TofExtCountMask)
//     Externe Messwerte beim Start lesen
#define ParamSENS_TofExtRead                          ((bool)(knx.paramByte(SENS_TofExtRead) & SENS_TofExtReadMask))
//     Anteil interner Messwert
#define ParamSENS_TofIntPercent                       (knx.paramByte(SENS_TofIntPercent))
//     Anteil externer Messwert 1
#define ParamSENS_TofExt1Percent                      (knx.paramByte(SENS_TofExt1Percent))
//     Anteil externer Messwert 2
#define ParamSENS_TofExt2Percent                      (knx.paramByte(SENS_TofExt2Percent))
// Temperatursensor
#define ParamSENS_TempSensor                          ((knx.paramByte(SENS_TempSensor) & SENS_TempSensorMask) >> SENS_TempSensorShift)
// Luftfeuchtesensor
#define ParamSENS_HumSensor                           (knx.paramByte(SENS_HumSensor) & SENS_HumSensorMask)
// Luftdrucksensor
#define ParamSENS_PreSensor                           ((knx.paramByte(SENS_PreSensor) & SENS_PreSensorMask) >> SENS_PreSensorShift)
// Voc-Sensor
#define ParamSENS_VocSensor                           (knx.paramByte(SENS_VocSensor) & SENS_VocSensorMask)
// Co2-Sensor
#define ParamSENS_Co2Sensor                           ((knx.paramByte(SENS_Co2Sensor) & SENS_Co2SensorMask) >> SENS_Co2SensorShift)
// Helligkeitssensor
#define ParamSENS_LuxSensor                           (knx.paramByte(SENS_LuxSensor) & SENS_LuxSensorMask)
// Füllstands- und Näherungssensor
#define ParamSENS_TofSensor                           ((knx.paramByte(SENS_TofSensor) & SENS_TofSensorMask) >> SENS_TofSensorShift)
// Zeitbasis
#define ParamSENS_SCD41MeasureIntervalDelayBase       ((knx.paramByte(SENS_SCD41MeasureIntervalDelayBase) & SENS_SCD41MeasureIntervalDelayBaseMask) >> SENS_SCD41MeasureIntervalDelayBaseShift)
// Zeit
#define ParamSENS_SCD41MeasureIntervalDelayTime       (knx.paramWord(SENS_SCD41MeasureIntervalDelayTime) & SENS_SCD41MeasureIntervalDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamSENS_SCD41MeasureIntervalDelayTimeMS     (paramDelay(knx.paramWord(SENS_SCD41MeasureIntervalDelayTime)))
// Anzahl Anschlussadern
#define ParamSENS_PT1000NumWires                      ((knx.paramByte(SENS_PT1000NumWires) & SENS_PT1000NumWiresMask) >> SENS_PT1000NumWiresShift)
// Art des Analogsensors
#define ParamSENS_PT100PT1000                         ((bool)(knx.paramByte(SENS_PT100PT1000) & SENS_PT100PT1000Mask))

#define SENS_KoRequestValues 43
#define SENS_KoError 44
#define SENS_KoTemp 45
#define SENS_KoExt1Temp 46
#define SENS_KoExt2Temp 47
#define SENS_KoHum 48
#define SENS_KoExt1Hum 49
#define SENS_KoExt2Hum 50
#define SENS_KoPre 51
#define SENS_KoExt1Pre 52
#define SENS_KoExt2Pre 53
#define SENS_KoVoc 54
#define SENS_KoExt1Voc 55
#define SENS_KoExt2Voc 56
#define SENS_KoCo2 57
#define SENS_KoExt1Co2 59
#define SENS_KoExt2Co2 60
#define SENS_KoLux 61
#define SENS_KoExt1Lux 62
#define SENS_KoExt2Lux 63
#define SENS_KoTof 64
#define SENS_KoExt1Tof 65
#define SENS_KoExt2Tof 66
#define SENS_KoCo2b 58
#define SENS_KoDewpoint 85
#define SENS_KoComfort 86
#define SENS_KoAirquality 87
#define SENS_KoSensorAccuracy 88

// Sensorwerte anfordern
#define KoSENS_RequestValues                       (knx.getGroupObject(SENS_KoRequestValues))
// Sensorfehler
#define KoSENS_Error                               (knx.getGroupObject(SENS_KoError))
// Temperatur
#define KoSENS_Temp                                (knx.getGroupObject(SENS_KoTemp))
// Externer Temperatur 1
#define KoSENS_Ext1Temp                            (knx.getGroupObject(SENS_KoExt1Temp))
// Externer Temperatur 2
#define KoSENS_Ext2Temp                            (knx.getGroupObject(SENS_KoExt2Temp))
// Luftfeuchte
#define KoSENS_Hum                                 (knx.getGroupObject(SENS_KoHum))
// Externer Luftfeuchte 1
#define KoSENS_Ext1Hum                             (knx.getGroupObject(SENS_KoExt1Hum))
// Externer Luftfeuchte 2
#define KoSENS_Ext2Hum                             (knx.getGroupObject(SENS_KoExt2Hum))
// Luftdruck
#define KoSENS_Pre                                 (knx.getGroupObject(SENS_KoPre))
// Externer Luftdruck 1
#define KoSENS_Ext1Pre                             (knx.getGroupObject(SENS_KoExt1Pre))
// Externer Luftdruck 2
#define KoSENS_Ext2Pre                             (knx.getGroupObject(SENS_KoExt2Pre))
// VOC
#define KoSENS_Voc                                 (knx.getGroupObject(SENS_KoVoc))
// Externer VOC 1
#define KoSENS_Ext1Voc                             (knx.getGroupObject(SENS_KoExt1Voc))
// Externer VOC 2
#define KoSENS_Ext2Voc                             (knx.getGroupObject(SENS_KoExt2Voc))
// CO2
#define KoSENS_Co2                                 (knx.getGroupObject(SENS_KoCo2))
// Externer CO2 1
#define KoSENS_Ext1Co2                             (knx.getGroupObject(SENS_KoExt1Co2))
// Externer CO2 2
#define KoSENS_Ext2Co2                             (knx.getGroupObject(SENS_KoExt2Co2))
// Helligkeit
#define KoSENS_Lux                                 (knx.getGroupObject(SENS_KoLux))
// Externer Helligkeit 1
#define KoSENS_Ext1Lux                             (knx.getGroupObject(SENS_KoExt1Lux))
// Externer Helligkeit 2
#define KoSENS_Ext2Lux                             (knx.getGroupObject(SENS_KoExt2Lux))
// Entfernung
#define KoSENS_Tof                                 (knx.getGroupObject(SENS_KoTof))
// Externer Entfernung 1
#define KoSENS_Ext1Tof                             (knx.getGroupObject(SENS_KoExt1Tof))
// Externer Entfernung 2
#define KoSENS_Ext2Tof                             (knx.getGroupObject(SENS_KoExt2Tof))
// CO2-VOC
#define KoSENS_Co2b                                (knx.getGroupObject(SENS_KoCo2b))
// Taupunkt
#define KoSENS_Dewpoint                            (knx.getGroupObject(SENS_KoDewpoint))
// Behaglichkeit (2=behaglich, 1=geht noch, 0=unbehaglich)
#define KoSENS_Comfort                             (knx.getGroupObject(SENS_KoComfort))
// Luftqualitätsampel (1-6)
#define KoSENS_Airquality                          (knx.getGroupObject(SENS_KoAirquality))
// Kalibrierungfortschritt
#define KoSENS_SensorAccuracy                      (knx.getGroupObject(SENS_KoSensorAccuracy))

#define WIRE_WireError                           318      // 1 Bit, Bit 7
#define     WIRE_WireErrorMask 0x80
#define     WIRE_WireErrorShift 7
#define WIRE_IdSearch                            318      // 1 Bit, Bit 4
#define     WIRE_IdSearchMask 0x10
#define     WIRE_IdSearchShift 4
#define WIRE_IButton1                            318      // 1 Bit, Bit 3
#define     WIRE_IButton1Mask 0x08
#define     WIRE_IButton1Shift 3
#define WIRE_IButton2                            318      // 1 Bit, Bit 2
#define     WIRE_IButton2Mask 0x04
#define     WIRE_IButton2Shift 2
#define WIRE_IButton3                            318      // 1 Bit, Bit 1
#define     WIRE_IButton3Mask 0x02
#define     WIRE_IButton3Shift 1
#define WIRE_Group1                              319      // 1 Bit, Bit 7
#define     WIRE_Group1Mask 0x80
#define     WIRE_Group1Shift 7
#define WIRE_Group2                              319      // 1 Bit, Bit 6
#define     WIRE_Group2Mask 0x40
#define     WIRE_Group2Shift 6
#define WIRE_Group3                              319      // 1 Bit, Bit 5
#define     WIRE_Group3Mask 0x20
#define     WIRE_Group3Shift 5
#define WIRE_Group4                              319      // 1 Bit, Bit 4
#define     WIRE_Group4Mask 0x10
#define     WIRE_Group4Shift 4
#define WIRE_Group5                              319      // 1 Bit, Bit 3
#define     WIRE_Group5Mask 0x08
#define     WIRE_Group5Shift 3
#define WIRE_Group6                              319      // 1 Bit, Bit 2
#define     WIRE_Group6Mask 0x04
#define     WIRE_Group6Shift 2
#define WIRE_Group7                              319      // 1 Bit, Bit 1
#define     WIRE_Group7Mask 0x02
#define     WIRE_Group7Shift 1
#define WIRE_Group8                              319      // 1 Bit, Bit 0
#define     WIRE_Group8Mask 0x01
#define     WIRE_Group8Shift 0
#define WIRE_Busmaster1RSTL                      320      // 4 Bits, Bit 7-4
#define     WIRE_Busmaster1RSTLMask 0xF0
#define     WIRE_Busmaster1RSTLShift 4
#define WIRE_Busmaster1MSP                       320      // 4 Bits, Bit 3-0
#define     WIRE_Busmaster1MSPMask 0x0F
#define     WIRE_Busmaster1MSPShift 0
#define WIRE_Busmaster1W0L                       321      // 4 Bits, Bit 7-4
#define     WIRE_Busmaster1W0LMask 0xF0
#define     WIRE_Busmaster1W0LShift 4
#define WIRE_Busmaster1REC0                      321      // 4 Bits, Bit 3-0
#define     WIRE_Busmaster1REC0Mask 0x0F
#define     WIRE_Busmaster1REC0Shift 0
#define WIRE_Busmaster1WPU                       322      // 4 Bits, Bit 7-4
#define     WIRE_Busmaster1WPUMask 0xF0
#define     WIRE_Busmaster1WPUShift 4
#define WIRE_VisibleChannels                     323      // uint8_t
#define WIRE_BusMasterCount                      324      // 2 Bits, Bit 7-6
#define     WIRE_BusMasterCountMask 0xC0
#define     WIRE_BusMasterCountShift 6

// Fehlerobjekt(e) anzeigen
#define ParamWIRE_WireError                           ((bool)(knx.paramByte(WIRE_WireError) & WIRE_WireErrorMask))
// Sucheinstellung
#define ParamWIRE_IdSearch                            ((bool)(knx.paramByte(WIRE_IdSearch) & WIRE_IdSearchMask))
// iButton auf Busmaster 1 auswerten?
#define ParamWIRE_IButton1                            ((bool)(knx.paramByte(WIRE_IButton1) & WIRE_IButton1Mask))
// iButton auf Busmaster 2 auswerten?
#define ParamWIRE_IButton2                            ((bool)(knx.paramByte(WIRE_IButton2) & WIRE_IButton2Mask))
// iButton auf Busmaster 3 auswerten?
#define ParamWIRE_IButton3                            ((bool)(knx.paramByte(WIRE_IButton3) & WIRE_IButton3Mask))
//                   Typ
#define ParamWIRE_Group1                              ((bool)(knx.paramByte(WIRE_Group1) & WIRE_Group1Mask))
//                   Typ
#define ParamWIRE_Group2                              ((bool)(knx.paramByte(WIRE_Group2) & WIRE_Group2Mask))
//                   Typ
#define ParamWIRE_Group3                              ((bool)(knx.paramByte(WIRE_Group3) & WIRE_Group3Mask))
//                   Typ
#define ParamWIRE_Group4                              ((bool)(knx.paramByte(WIRE_Group4) & WIRE_Group4Mask))
//                   Typ
#define ParamWIRE_Group5                              ((bool)(knx.paramByte(WIRE_Group5) & WIRE_Group5Mask))
//                   Typ
#define ParamWIRE_Group6                              ((bool)(knx.paramByte(WIRE_Group6) & WIRE_Group6Mask))
//                   Typ
#define ParamWIRE_Group7                              ((bool)(knx.paramByte(WIRE_Group7) & WIRE_Group7Mask))
//                   Typ
#define ParamWIRE_Group8                              ((bool)(knx.paramByte(WIRE_Group8) & WIRE_Group8Mask))
// tRSTL (in Mikrosekunden)
#define ParamWIRE_Busmaster1RSTL                      ((knx.paramByte(WIRE_Busmaster1RSTL) & WIRE_Busmaster1RSTLMask) >> WIRE_Busmaster1RSTLShift)
// tMSP (in Mikrosekunden)
#define ParamWIRE_Busmaster1MSP                       (knx.paramByte(WIRE_Busmaster1MSP) & WIRE_Busmaster1MSPMask)
// tW0L (in Mikrosekunden)
#define ParamWIRE_Busmaster1W0L                       ((knx.paramByte(WIRE_Busmaster1W0L) & WIRE_Busmaster1W0LMask) >> WIRE_Busmaster1W0LShift)
// tREC0 (in Mikrosekunden)
#define ParamWIRE_Busmaster1REC0                      (knx.paramByte(WIRE_Busmaster1REC0) & WIRE_Busmaster1REC0Mask)
// RWPU (in Ohm)
#define ParamWIRE_Busmaster1WPU                       ((knx.paramByte(WIRE_Busmaster1WPU) & WIRE_Busmaster1WPUMask) >> WIRE_Busmaster1WPUShift)
// Verfügbare Kanäle
#define ParamWIRE_VisibleChannels                     (knx.paramByte(WIRE_VisibleChannels))
// Installierte Busmaster
#define ParamWIRE_BusMasterCount                      ((knx.paramByte(WIRE_BusMasterCount) & WIRE_BusMasterCountMask) >> WIRE_BusMasterCountShift)

#define WIRE_KoNewId 30
#define WIRE_KoErrorBusmaster1 31
#define WIRE_KoErrorBusmaster2 32
#define WIRE_KoErrorBusmaster3 33
#define WIRE_KoGroup1 34
#define WIRE_KoGroup2 35
#define WIRE_KoGroup3 36
#define WIRE_KoGroup4 37
#define WIRE_KoGroup5 38
#define WIRE_KoGroup6 39
#define WIRE_KoGroup7 40
#define WIRE_KoGroup8 41

// IDs unbekannter Geräte
#define KoWIRE_NewId                               (knx.getGroupObject(WIRE_KoNewId))
// Gerätefehler Busmaster 1
#define KoWIRE_ErrorBusmaster1                     (knx.getGroupObject(WIRE_KoErrorBusmaster1))
// Gerätefehler Busmaster 2
#define KoWIRE_ErrorBusmaster2                     (knx.getGroupObject(WIRE_KoErrorBusmaster2))
// Gerätefehler Busmaster 3
#define KoWIRE_ErrorBusmaster3                     (knx.getGroupObject(WIRE_KoErrorBusmaster3))
// Gruppe 1
#define KoWIRE_Group1                              (knx.getGroupObject(WIRE_KoGroup1))
// Gruppe 2
#define KoWIRE_Group2                              (knx.getGroupObject(WIRE_KoGroup2))
// Gruppe 3
#define KoWIRE_Group3                              (knx.getGroupObject(WIRE_KoGroup3))
// Gruppe 4
#define KoWIRE_Group4                              (knx.getGroupObject(WIRE_KoGroup4))
// Gruppe 5
#define KoWIRE_Group5                              (knx.getGroupObject(WIRE_KoGroup5))
// Gruppe 6
#define KoWIRE_Group6                              (knx.getGroupObject(WIRE_KoGroup6))
// Gruppe 7
#define KoWIRE_Group7                              (knx.getGroupObject(WIRE_KoGroup7))
// Gruppe 8
#define KoWIRE_Group8                              (knx.getGroupObject(WIRE_KoGroup8))

#define WIRE_ChannelCount 30

// Parameter per channel
#define WIRE_ParamBlockOffset 325
#define WIRE_ParamBlockSize 18
#define WIRE_ParamCalcIndex(index) (index + WIRE_ParamBlockOffset + _channelIndex * WIRE_ParamBlockSize)

#define WIRE_sDeviceId                            0      // char*, 7 Byte
#define     WIRE_sDeviceIdLength 7
#define WIRE_sFamilyCode                          0      // 8 Bits, Bit 7-0
#define WIRE_sId0                                 1      // 4 Bits, Bit 7-4
#define     WIRE_sId0Mask 0xF0
#define     WIRE_sId0Shift 4
#define WIRE_sId1                                 1      // 4 Bits, Bit 3-0
#define     WIRE_sId1Mask 0x0F
#define     WIRE_sId1Shift 0
#define WIRE_sId2                                 2      // 4 Bits, Bit 7-4
#define     WIRE_sId2Mask 0xF0
#define     WIRE_sId2Shift 4
#define WIRE_sId3                                 2      // 4 Bits, Bit 3-0
#define     WIRE_sId3Mask 0x0F
#define     WIRE_sId3Shift 0
#define WIRE_sId4                                 3      // 4 Bits, Bit 7-4
#define     WIRE_sId4Mask 0xF0
#define     WIRE_sId4Shift 4
#define WIRE_sId5                                 3      // 4 Bits, Bit 3-0
#define     WIRE_sId5Mask 0x0F
#define     WIRE_sId5Shift 0
#define WIRE_sId6                                 4      // 4 Bits, Bit 7-4
#define     WIRE_sId6Mask 0xF0
#define     WIRE_sId6Shift 4
#define WIRE_sId7                                 4      // 4 Bits, Bit 3-0
#define     WIRE_sId7Mask 0x0F
#define     WIRE_sId7Shift 0
#define WIRE_sId8                                 5      // 4 Bits, Bit 7-4
#define     WIRE_sId8Mask 0xF0
#define     WIRE_sId8Shift 4
#define WIRE_sId9                                 5      // 4 Bits, Bit 3-0
#define     WIRE_sId9Mask 0x0F
#define     WIRE_sId9Shift 0
#define WIRE_sIdA                                 6      // 4 Bits, Bit 7-4
#define     WIRE_sIdAMask 0xF0
#define     WIRE_sIdAShift 4
#define WIRE_sIdB                                 6      // 4 Bits, Bit 3-0
#define     WIRE_sIdBMask 0x0F
#define     WIRE_sIdBShift 0
#define WIRE_sModelFunction                       7      // 8 Bits, Bit 7-0
#define WIRE_sModelFunctionDS18B20                7      // 8 Bits, Bit 7-0
#define WIRE_sModelFunctionDS2408                 7      // 8 Bits, Bit 7-0
#define WIRE_sModelFunctionDS2413                 7      // 8 Bits, Bit 7-0
#define WIRE_sModelFunctionDS2438                 7      // 8 Bits, Bit 7-0
#define WIRE_sBusMasterSelect1                    8      // 2 Bits, Bit 7-6
#define     WIRE_sBusMasterSelect1Mask 0xC0
#define     WIRE_sBusMasterSelect1Shift 6
#define WIRE_sBusMasterSelect2                    8      // 2 Bits, Bit 7-6
#define     WIRE_sBusMasterSelect2Mask 0xC0
#define     WIRE_sBusMasterSelect2Shift 6
#define WIRE_sBusMasterSelect3                    8      // 2 Bits, Bit 7-6
#define     WIRE_sBusMasterSelect3Mask 0xC0
#define     WIRE_sBusMasterSelect3Shift 6
#define WIRE_siButtonSendStatus                   9      // 1 Bit, Bit 7
#define     WIRE_siButtonSendStatusMask 0x80
#define     WIRE_siButtonSendStatusShift 7
#define WIRE_sGroup1                             10      // 1 Bit, Bit 7
#define     WIRE_sGroup1Mask 0x80
#define     WIRE_sGroup1Shift 7
#define WIRE_sGroup2                             10      // 1 Bit, Bit 6
#define     WIRE_sGroup2Mask 0x40
#define     WIRE_sGroup2Shift 6
#define WIRE_sGroup3                             10      // 1 Bit, Bit 5
#define     WIRE_sGroup3Mask 0x20
#define     WIRE_sGroup3Shift 5
#define WIRE_sGroup4                             10      // 1 Bit, Bit 4
#define     WIRE_sGroup4Mask 0x10
#define     WIRE_sGroup4Shift 4
#define WIRE_sGroup5                             10      // 1 Bit, Bit 3
#define     WIRE_sGroup5Mask 0x08
#define     WIRE_sGroup5Shift 3
#define WIRE_sGroup6                             10      // 1 Bit, Bit 2
#define     WIRE_sGroup6Mask 0x04
#define     WIRE_sGroup6Shift 2
#define WIRE_sGroup7                             10      // 1 Bit, Bit 1
#define     WIRE_sGroup7Mask 0x02
#define     WIRE_sGroup7Shift 1
#define WIRE_sGroup8                             10      // 1 Bit, Bit 0
#define     WIRE_sGroup8Mask 0x01
#define     WIRE_sGroup8Shift 0
#define WIRE_sIOSendStatus                        9      // 1 Bit, Bit 7
#define     WIRE_sIOSendStatusMask 0x80
#define     WIRE_sIOSendStatusShift 7
#define WIRE_sIOReadRequest                       9      // 1 Bit, Bit 6
#define     WIRE_sIOReadRequestMask 0x40
#define     WIRE_sIOReadRequestShift 6
#define WIRE_sIoBitmask0                         10      // 1 Bit, Bit 0
#define     WIRE_sIoBitmask0Mask 0x01
#define     WIRE_sIoBitmask0Shift 0
#define WIRE_sIoBitmask1                         10      // 1 Bit, Bit 1
#define     WIRE_sIoBitmask1Mask 0x02
#define     WIRE_sIoBitmask1Shift 1
#define WIRE_sIoBitmask2                         10      // 1 Bit, Bit 2
#define     WIRE_sIoBitmask2Mask 0x04
#define     WIRE_sIoBitmask2Shift 2
#define WIRE_sIoBitmask3                         10      // 1 Bit, Bit 3
#define     WIRE_sIoBitmask3Mask 0x08
#define     WIRE_sIoBitmask3Shift 3
#define WIRE_sIoBitmask4                         10      // 1 Bit, Bit 4
#define     WIRE_sIoBitmask4Mask 0x10
#define     WIRE_sIoBitmask4Shift 4
#define WIRE_sIoBitmask5                         10      // 1 Bit, Bit 5
#define     WIRE_sIoBitmask5Mask 0x20
#define     WIRE_sIoBitmask5Shift 5
#define WIRE_sIoBitmask6                         10      // 1 Bit, Bit 6
#define     WIRE_sIoBitmask6Mask 0x40
#define     WIRE_sIoBitmask6Shift 6
#define WIRE_sIoBitmask7                         10      // 1 Bit, Bit 7
#define     WIRE_sIoBitmask7Mask 0x80
#define     WIRE_sIoBitmask7Shift 7
#define WIRE_sIoInvertBitmask0                   11      // 1 Bit, Bit 0
#define     WIRE_sIoInvertBitmask0Mask 0x01
#define     WIRE_sIoInvertBitmask0Shift 0
#define WIRE_sIoInvertBitmask1                   11      // 1 Bit, Bit 1
#define     WIRE_sIoInvertBitmask1Mask 0x02
#define     WIRE_sIoInvertBitmask1Shift 1
#define WIRE_sIoInvertBitmask2                   11      // 1 Bit, Bit 2
#define     WIRE_sIoInvertBitmask2Mask 0x04
#define     WIRE_sIoInvertBitmask2Shift 2
#define WIRE_sIoInvertBitmask3                   11      // 1 Bit, Bit 3
#define     WIRE_sIoInvertBitmask3Mask 0x08
#define     WIRE_sIoInvertBitmask3Shift 3
#define WIRE_sIoInvertBitmask4                   11      // 1 Bit, Bit 4
#define     WIRE_sIoInvertBitmask4Mask 0x10
#define     WIRE_sIoInvertBitmask4Shift 4
#define WIRE_sIoInvertBitmask5                   11      // 1 Bit, Bit 5
#define     WIRE_sIoInvertBitmask5Mask 0x20
#define     WIRE_sIoInvertBitmask5Shift 5
#define WIRE_sIoInvertBitmask6                   11      // 1 Bit, Bit 6
#define     WIRE_sIoInvertBitmask6Mask 0x40
#define     WIRE_sIoInvertBitmask6Shift 6
#define WIRE_sIoInvertBitmask7                   11      // 1 Bit, Bit 7
#define     WIRE_sIoInvertBitmask7Mask 0x80
#define     WIRE_sIoInvertBitmask7Shift 7
#define WIRE_sSensorOffset                        9      // int8_t
#define WIRE_sSensorDelayBase                    10      // 2 Bits, Bit 7-6
#define     WIRE_sSensorDelayBaseMask 0xC0
#define     WIRE_sSensorDelayBaseShift 6
#define WIRE_sSensorDelayTime                    10      // 14 Bits, Bit 13-0
#define     WIRE_sSensorDelayTimeMask 0x3FFF
#define     WIRE_sSensorDelayTimeShift 0
#define WIRE_sSensorDeltaAbs                     14      // uint16_t
#define WIRE_sSensorDeltaPercent                 16      // uint8_t
#define WIRE_sSensorSmooth                       17      // uint8_t

// Geräte-Id
#define ParamWIRE_sDeviceId                           (knx.paramData(WIRE_ParamCalcIndex(WIRE_sDeviceId)))
#define ParamWIRE_sDeviceIdStr                        (knx.paramString(WIRE_ParamCalcIndex(WIRE_sDeviceId), WIRE_sDeviceIdLength))
// Familienkode
#define ParamWIRE_sFamilyCode                         (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sFamilyCode)))
// 
#define ParamWIRE_sId0                                ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId0)) & WIRE_sId0Mask) >> WIRE_sId0Shift)
// 
#define ParamWIRE_sId1                                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId1)) & WIRE_sId1Mask)
// 
#define ParamWIRE_sId2                                ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId2)) & WIRE_sId2Mask) >> WIRE_sId2Shift)
// 
#define ParamWIRE_sId3                                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId3)) & WIRE_sId3Mask)
// 
#define ParamWIRE_sId4                                ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId4)) & WIRE_sId4Mask) >> WIRE_sId4Shift)
// 
#define ParamWIRE_sId5                                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId5)) & WIRE_sId5Mask)
// 
#define ParamWIRE_sId6                                ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId6)) & WIRE_sId6Mask) >> WIRE_sId6Shift)
// 
#define ParamWIRE_sId7                                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId7)) & WIRE_sId7Mask)
// 
#define ParamWIRE_sId8                                ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId8)) & WIRE_sId8Mask) >> WIRE_sId8Shift)
// 
#define ParamWIRE_sId9                                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sId9)) & WIRE_sId9Mask)
// 
#define ParamWIRE_sIdA                                ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIdA)) & WIRE_sIdAMask) >> WIRE_sIdAShift)
// 
#define ParamWIRE_sIdB                                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIdB)) & WIRE_sIdBMask)
// Modellfunktion
#define ParamWIRE_sModelFunction                      (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sModelFunction)))
// Sensorgenauigkeit
#define ParamWIRE_sModelFunctionDS18B20               (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sModelFunctionDS18B20)))
// Modellfunktion
#define ParamWIRE_sModelFunctionDS2408                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sModelFunctionDS2408)))
// Modellfunktion
#define ParamWIRE_sModelFunctionDS2413                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sModelFunctionDS2413)))
// Modellfunktion
#define ParamWIRE_sModelFunctionDS2438                (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sModelFunctionDS2438)))
// Angeschlossen an
#define ParamWIRE_sBusMasterSelect1                   ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sBusMasterSelect1)) & WIRE_sBusMasterSelect1Mask) >> WIRE_sBusMasterSelect1Shift)
// Angeschlossen an
#define ParamWIRE_sBusMasterSelect2                   ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sBusMasterSelect2)) & WIRE_sBusMasterSelect2Mask) >> WIRE_sBusMasterSelect2Shift)
// Angeschlossen an
#define ParamWIRE_sBusMasterSelect3                   ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sBusMasterSelect3)) & WIRE_sBusMasterSelect3Mask) >> WIRE_sBusMasterSelect3Shift)
// Nach Neustart Zustand auf den Bus senden (auch für alle beteiligten Gruppen)?
#define ParamWIRE_siButtonSendStatus                  ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_siButtonSendStatus)) & WIRE_siButtonSendStatusMask))
// Gruppe 1
#define ParamWIRE_sGroup1                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup1)) & WIRE_sGroup1Mask))
// Gruppe 2
#define ParamWIRE_sGroup2                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup2)) & WIRE_sGroup2Mask))
// Gruppe 3
#define ParamWIRE_sGroup3                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup3)) & WIRE_sGroup3Mask))
// Gruppe 4
#define ParamWIRE_sGroup4                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup4)) & WIRE_sGroup4Mask))
// Gruppe 5
#define ParamWIRE_sGroup5                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup5)) & WIRE_sGroup5Mask))
// Gruppe 6
#define ParamWIRE_sGroup6                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup6)) & WIRE_sGroup6Mask))
// Gruppe 7
#define ParamWIRE_sGroup7                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup7)) & WIRE_sGroup7Mask))
// Gruppe 8
#define ParamWIRE_sGroup8                             ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sGroup8)) & WIRE_sGroup8Mask))
// Eingänge: Nach Neustart Zustand auf den Bus senden?
#define ParamWIRE_sIOSendStatus                       ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIOSendStatus)) & WIRE_sIOSendStatusMask))
// Ausgänge: Nach Neustart Wert vom Bus lesen und Ausgang passend setzen?
#define ParamWIRE_sIOReadRequest                      ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIOReadRequest)) & WIRE_sIOReadRequestMask))
// 
#define ParamWIRE_sIoBitmask0                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask0)) & WIRE_sIoBitmask0Mask))
// 
#define ParamWIRE_sIoBitmask1                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask1)) & WIRE_sIoBitmask1Mask))
// 
#define ParamWIRE_sIoBitmask2                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask2)) & WIRE_sIoBitmask2Mask))
// 
#define ParamWIRE_sIoBitmask3                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask3)) & WIRE_sIoBitmask3Mask))
// 
#define ParamWIRE_sIoBitmask4                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask4)) & WIRE_sIoBitmask4Mask))
// 
#define ParamWIRE_sIoBitmask5                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask5)) & WIRE_sIoBitmask5Mask))
// 
#define ParamWIRE_sIoBitmask6                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask6)) & WIRE_sIoBitmask6Mask))
// 
#define ParamWIRE_sIoBitmask7                         ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoBitmask7)) & WIRE_sIoBitmask7Mask))
// 
#define ParamWIRE_sIoInvertBitmask0                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask0)) & WIRE_sIoInvertBitmask0Mask))
// 
#define ParamWIRE_sIoInvertBitmask1                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask1)) & WIRE_sIoInvertBitmask1Mask))
// 
#define ParamWIRE_sIoInvertBitmask2                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask2)) & WIRE_sIoInvertBitmask2Mask))
// 
#define ParamWIRE_sIoInvertBitmask3                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask3)) & WIRE_sIoInvertBitmask3Mask))
// 
#define ParamWIRE_sIoInvertBitmask4                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask4)) & WIRE_sIoInvertBitmask4Mask))
// 
#define ParamWIRE_sIoInvertBitmask5                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask5)) & WIRE_sIoInvertBitmask5Mask))
// 
#define ParamWIRE_sIoInvertBitmask6                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask6)) & WIRE_sIoInvertBitmask6Mask))
// 
#define ParamWIRE_sIoInvertBitmask7                   ((bool)(knx.paramByte(WIRE_ParamCalcIndex(WIRE_sIoInvertBitmask7)) & WIRE_sIoInvertBitmask7Mask))
// Sensorwert anpassen
#define ParamWIRE_sSensorOffset                       ((int8_t)knx.paramByte(WIRE_ParamCalcIndex(WIRE_sSensorOffset)))
// Zeitbasis
#define ParamWIRE_sSensorDelayBase                    ((knx.paramByte(WIRE_ParamCalcIndex(WIRE_sSensorDelayBase)) & WIRE_sSensorDelayBaseMask) >> WIRE_sSensorDelayBaseShift)
// Zeit
#define ParamWIRE_sSensorDelayTime                    (knx.paramWord(WIRE_ParamCalcIndex(WIRE_sSensorDelayTime)) & WIRE_sSensorDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamWIRE_sSensorDelayTimeMS                  (paramDelay(knx.paramWord(WIRE_ParamCalcIndex(WIRE_sSensorDelayTime))))
// Bei absoluter Abweichung senden(0=nicht senden)
#define ParamWIRE_sSensorDeltaAbs                     (knx.paramWord(WIRE_ParamCalcIndex(WIRE_sSensorDeltaAbs)))
// Bei Abweichung vom vorherigen Wert senden(0=nicht senden)
#define ParamWIRE_sSensorDeltaPercent                 (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sSensorDeltaPercent)))
// Sensorwert glätten: P =
#define ParamWIRE_sSensorSmooth                       (knx.paramByte(WIRE_ParamCalcIndex(WIRE_sSensorSmooth)))

// deprecated
#define WIRE_KoOffset 90

// Communication objects per channel (multiple occurrence)
#define WIRE_KoBlockOffset 90
#define WIRE_KoBlockSize 1

#define WIRE_KoCalcNumber(index) (index + WIRE_KoBlockOffset + _channelIndex * WIRE_KoBlockSize)
#define WIRE_KoCalcIndex(number) ((number >= WIRE_KoCalcNumber(0) && number < WIRE_KoCalcNumber(WIRE_KoBlockSize)) ? (number - WIRE_KoBlockOffset) % WIRE_KoBlockSize : -1)
#define WIRE_KoCalcChannel(number) ((number >= WIRE_KoBlockOffset && number < WIRE_KoBlockOffset + WIRE_ChannelCount * WIRE_KoBlockSize) ? (number - WIRE_KoBlockOffset) / WIRE_KoBlockSize : -1)

#define WIRE_KoKOs 0

// Dynamic
#define KoWIRE_KOs                                 (knx.getGroupObject(WIRE_KoCalcNumber(WIRE_KoKOs)))

#define PM_VisibleChannels                     865      // uint8_t
#define PM_PirSensitivity                      866      // 4 Bits, Bit 3-0
#define     PM_PirSensitivityMask 0x0F
#define     PM_PirSensitivityShift 0
#define PM_HfPresence                          867      // 3 Bits, Bit 7-5
#define     PM_HfPresenceMask 0xE0
#define     PM_HfPresenceShift 5
#define PM_HfScenario                          867      // 3 Bits, Bit 4-2
#define     PM_HfScenarioMask 0x1C
#define     PM_HfScenarioShift 2
#define PM_HlkSettings                         867      // 1 Bit, Bit 4
#define     PM_HlkSettingsMask 0x10
#define     PM_HlkSettingsShift 4
#define PM_HWLux                               867      // 2 Bits, Bit 1-0
#define     PM_HWLuxMask 0x03
#define     PM_HWLuxShift 0
#define PM_HfSensitivity                       868      // 4 Bits, Bit 7-4
#define     PM_HfSensitivityMask 0xF0
#define     PM_HfSensitivityShift 4
#define PM_SendRAW                             868      // 1 Bit, Bit 3
#define     PM_SendRAWMask 0x08
#define     PM_SendRAWShift 3
#define PM_PirPresence                         868      // 2 Bits, Bit 1-0
#define     PM_PirPresenceMask 0x03
#define     PM_PirPresenceShift 0
#define PM_HfDelayTime                         869      // uint16_t
#define PM_HfRangeGateMin                      871      // 4 Bits, Bit 7-4
#define     PM_HfRangeGateMinMask 0xF0
#define     PM_HfRangeGateMinShift 4
#define PM_HfRangeGateMax                      871      // 4 Bits, Bit 3-0
#define     PM_HfRangeGateMaxMask 0x0F
#define     PM_HfRangeGateMaxShift 0
#define PM_LuxOffsetPM                         872      // int8_t
#define PM_LuxSendDeltaAbsRel                  873      // 1 Bit, Bit 7
#define     PM_LuxSendDeltaAbsRelMask 0x80
#define     PM_LuxSendDeltaAbsRelShift 7
#define PM_LuxSendDelta                        873      // 15 Bits, Bit 14-0
#define     PM_LuxSendDeltaMask 0x7FFF
#define     PM_LuxSendDeltaShift 0
#define PM_LuxSendCycleDelayBase               875      // 2 Bits, Bit 7-6
#define     PM_LuxSendCycleDelayBaseMask 0xC0
#define     PM_LuxSendCycleDelayBaseShift 6
#define PM_LuxSendCycleDelayTime               875      // 14 Bits, Bit 13-0
#define     PM_LuxSendCycleDelayTimeMask 0x3FFF
#define     PM_LuxSendCycleDelayTimeShift 0
#define PM_Trigger00                           877      // uint16_t
#define PM_Trigger01                           879      // uint16_t
#define PM_Trigger02                           881      // uint16_t
#define PM_Trigger03                           883      // uint16_t
#define PM_Trigger04                           885      // uint16_t
#define PM_Trigger05                           887      // uint16_t
#define PM_Trigger06                           889      // uint16_t
#define PM_Trigger07                           891      // uint16_t
#define PM_Trigger08                           893      // uint16_t
#define PM_Trigger09                           895      // uint16_t
#define PM_Trigger10                           897      // uint16_t
#define PM_Trigger11                           899      // uint16_t
#define PM_Trigger12                           901      // uint16_t
#define PM_Trigger13                           903      // uint16_t
#define PM_Trigger14                           905      // uint16_t
#define PM_Trigger15                           907      // uint16_t
#define PM_Hold00                              909      // uint16_t
#define PM_Hold01                              911      // uint16_t
#define PM_Hold02                              913      // uint16_t
#define PM_Hold03                              915      // uint16_t
#define PM_Hold04                              917      // uint16_t
#define PM_Hold05                              919      // uint16_t
#define PM_Hold06                              921      // uint16_t
#define PM_Hold07                              923      // uint16_t
#define PM_Hold08                              925      // uint16_t
#define PM_Hold09                              927      // uint16_t
#define PM_Hold10                              929      // uint16_t
#define PM_Hold11                              931      // uint16_t
#define PM_Hold12                              933      // uint16_t
#define PM_Hold13                              935      // uint16_t
#define PM_Hold14                              937      // uint16_t
#define PM_Hold15                              939      // uint16_t

// Verfügbare Kanäle
#define ParamPM_VisibleChannels                     (knx.paramByte(PM_VisibleChannels))
// PIR-Empfindlichkeit
#define ParamPM_PirSensitivity                      (knx.paramByte(PM_PirSensitivity) & PM_PirSensitivityMask)
// HF-Sensor
#define ParamPM_HfPresence                          ((knx.paramByte(PM_HfPresence) & PM_HfPresenceMask) >> PM_HfPresenceShift)
// Detektions-Szenario
#define ParamPM_HfScenario                          ((knx.paramByte(PM_HfScenario) & PM_HfScenarioMask) >> PM_HfScenarioShift)
// HF-Einstellungen
#define ParamPM_HlkSettings                         ((bool)(knx.paramByte(PM_HlkSettings) & PM_HlkSettingsMask))
// Helligkeits-Sensor
#define ParamPM_HWLux                               (knx.paramByte(PM_HWLux) & PM_HWLuxMask)
// HF-Empfindlichkeit
#define ParamPM_HfSensitivity                       ((knx.paramByte(PM_HfSensitivity) & PM_HfSensitivityMask) >> PM_HfSensitivityShift)
// Präsenz-Rohdaten auf den Bus senden?
#define ParamPM_SendRAW                             ((bool)(knx.paramByte(PM_SendRAW) & PM_SendRAWMask))
// PIR-Sensor
#define ParamPM_PirPresence                         (PT_PirSensor)(knx.paramByte(PM_PirPresence) & PM_PirPresenceMask)
// Haltedauer
#define ParamPM_HfDelayTime                         (knx.paramWord(PM_HfDelayTime))
// Minimale Entfernung
#define ParamPM_HfRangeGateMin                      ((knx.paramByte(PM_HfRangeGateMin) & PM_HfRangeGateMinMask) >> PM_HfRangeGateMinShift)
// Maximale Entfernung
#define ParamPM_HfRangeGateMax                      (knx.paramByte(PM_HfRangeGateMax) & PM_HfRangeGateMaxMask)
// Korrektur Luxwert
#define ParamPM_LuxOffsetPM                         ((int8_t)knx.paramByte(PM_LuxOffsetPM))
// Helligkeitsänderung wird angegeben in
#define ParamPM_LuxSendDeltaAbsRel                  ((bool)(knx.paramByte(PM_LuxSendDeltaAbsRel) & PM_LuxSendDeltaAbsRelMask))
// Senden der Helligkeit bei Änderung um
#define ParamPM_LuxSendDelta                        (knx.paramWord(PM_LuxSendDelta) & PM_LuxSendDeltaMask)
// Zeitbasis
#define ParamPM_LuxSendCycleDelayBase               ((knx.paramByte(PM_LuxSendCycleDelayBase) & PM_LuxSendCycleDelayBaseMask) >> PM_LuxSendCycleDelayBaseShift)
// Zeit
#define ParamPM_LuxSendCycleDelayTime               (knx.paramWord(PM_LuxSendCycleDelayTime) & PM_LuxSendCycleDelayTimeMask)
// Zeit (in Millisekunden)
#define ParamPM_LuxSendCycleDelayTimeMS             (paramDelay(knx.paramWord(PM_LuxSendCycleDelayTime)))
// Trigger
#define ParamPM_Trigger00                           (knx.paramWord(PM_Trigger00))
// Trigger
#define ParamPM_Trigger01                           (knx.paramWord(PM_Trigger01))
// Trigger
#define ParamPM_Trigger02                           (knx.paramWord(PM_Trigger02))
// Trigger
#define ParamPM_Trigger03                           (knx.paramWord(PM_Trigger03))
// Trigger
#define ParamPM_Trigger04                           (knx.paramWord(PM_Trigger04))
// Trigger
#define ParamPM_Trigger05                           (knx.paramWord(PM_Trigger05))
// Trigger
#define ParamPM_Trigger06                           (knx.paramWord(PM_Trigger06))
// Trigger
#define ParamPM_Trigger07                           (knx.paramWord(PM_Trigger07))
// Trigger
#define ParamPM_Trigger08                           (knx.paramWord(PM_Trigger08))
// Trigger
#define ParamPM_Trigger09                           (knx.paramWord(PM_Trigger09))
// Trigger
#define ParamPM_Trigger10                           (knx.paramWord(PM_Trigger10))
// Trigger
#define ParamPM_Trigger11                           (knx.paramWord(PM_Trigger11))
// Trigger
#define ParamPM_Trigger12                           (knx.paramWord(PM_Trigger12))
// Trigger
#define ParamPM_Trigger13                           (knx.paramWord(PM_Trigger13))
// Trigger
#define ParamPM_Trigger14                           (knx.paramWord(PM_Trigger14))
// Trigger
#define ParamPM_Trigger15                           (knx.paramWord(PM_Trigger15))
// Halten
#define ParamPM_Hold00                              (knx.paramWord(PM_Hold00))
// Halten
#define ParamPM_Hold01                              (knx.paramWord(PM_Hold01))
// Halten
#define ParamPM_Hold02                              (knx.paramWord(PM_Hold02))
// Halten
#define ParamPM_Hold03                              (knx.paramWord(PM_Hold03))
// Halten
#define ParamPM_Hold04                              (knx.paramWord(PM_Hold04))
// Halten
#define ParamPM_Hold05                              (knx.paramWord(PM_Hold05))
// Halten
#define ParamPM_Hold06                              (knx.paramWord(PM_Hold06))
// Halten
#define ParamPM_Hold07                              (knx.paramWord(PM_Hold07))
// Halten
#define ParamPM_Hold08                              (knx.paramWord(PM_Hold08))
// Halten
#define ParamPM_Hold09                              (knx.paramWord(PM_Hold09))
// Halten
#define ParamPM_Hold10                              (knx.paramWord(PM_Hold10))
// Halten
#define ParamPM_Hold11                              (knx.paramWord(PM_Hold11))
// Halten
#define ParamPM_Hold12                              (knx.paramWord(PM_Hold12))
// Halten
#define ParamPM_Hold13                              (knx.paramWord(PM_Hold13))
// Halten
#define ParamPM_Hold14                              (knx.paramWord(PM_Hold14))
// Halten
#define ParamPM_Hold15                              (knx.paramWord(PM_Hold15))

#define PM_KoLuxOut 20
#define PM_KoPresenceOut 21
#define PM_KoMoveOut 22
#define PM_KoMoveSpeedOut 23
#define PM_KoScenario 26
#define PM_KoHfSensitivity 27
#define PM_KoHfReset 28
#define PM_KoPirSensitivity 29

// Ausgang Helligkeitssensor
#define KoPM_LuxOut                              (knx.getGroupObject(PM_KoLuxOut))
// Ausgang Präsenz
#define KoPM_PresenceOut                         (knx.getGroupObject(PM_KoPresenceOut))
// Ausgang Bewegung (0=keine, 1=radial, 2=nähern, 3=entf.)
#define KoPM_MoveOut                             (knx.getGroupObject(PM_KoMoveOut))
// Ausgang Entfernung
#define KoPM_MoveSpeedOut                        (knx.getGroupObject(PM_KoMoveSpeedOut))
// Eingang Szenario
#define KoPM_Scenario                            (knx.getGroupObject(PM_KoScenario))
// Hf-Empfindlichkeit
#define KoPM_HfSensitivity                       (knx.getGroupObject(PM_KoHfSensitivity))
// Reset HF-Sensor
#define KoPM_HfReset                             (knx.getGroupObject(PM_KoHfReset))
// PIR-Empfindlichkeit
#define KoPM_PirSensitivity                      (knx.getGroupObject(PM_KoPirSensitivity))

#define PM_ChannelCount 16

// Parameter per channel
#define PM_ParamBlockOffset 941
#define PM_ParamBlockSize 139
#define PM_ParamCalcIndex(index) (index + PM_ParamBlockOffset + _channelIndex * PM_ParamBlockSize)

#define PM_pPresenceInputs                      0      // 3 Bits, Bit 7-5
#define     PM_pPresenceInputsMask 0xE0
#define     PM_pPresenceInputsShift 5
#define PM_pPresenceType                        0      // 1 Bit, Bit 4
#define     PM_pPresenceTypeMask 0x10
#define     PM_pPresenceTypeShift 4
#define PM_pMoveType                            0      // 1 Bit, Bit 3
#define     PM_pMoveTypeMask 0x08
#define     PM_pMoveTypeShift 3
#define PM_pPhaseBool                           0      // 1 Bit, Bit 2
#define     PM_pPhaseBoolMask 0x04
#define     PM_pPhaseBoolShift 2
#define PM_pPhaseCount                          0      // 2 Bits, Bit 1-0
#define     PM_pPhaseCountMask 0x03
#define     PM_pPhaseCountShift 0
#define PM_pOutput1Type                         1      // 3 Bits, Bit 7-5
#define     PM_pOutput1TypeMask 0xE0
#define     PM_pOutput1TypeShift 5
#define PM_pOutput2Type                         1      // 3 Bits, Bit 4-2
#define     PM_pOutput2TypeMask 0x1C
#define     PM_pOutput2TypeShift 2
#define PM_pChannelActive                       1      // 2 Bits, Bit 1-0
#define     PM_pChannelActiveMask 0x03
#define     PM_pChannelActiveShift 0
#define PM_pBrightnessIndependent               2      // 1 Bit, Bit 7
#define     PM_pBrightnessIndependentMask 0x80
#define     PM_pBrightnessIndependentShift 7
#define PM_pBrightnessIntern                    2      // 1 Bit, Bit 6
#define     PM_pBrightnessInternMask 0x40
#define     PM_pBrightnessInternShift 6
#define PM_pLockType                            2      // 2 Bits, Bit 4-3
#define     PM_pLockTypeMask 0x18
#define     PM_pLockTypeShift 3
#define PM_pLockActive                          2      // 1 Bit, Bit 2
#define     PM_pLockActiveMask 0x04
#define     PM_pLockActiveShift 2
#define PM_pLockOn                              2      // 2 Bits, Bit 1-0
#define     PM_pLockOnMask 0x03
#define     PM_pLockOnShift 0
#define PM_pLockOff                             3      // 2 Bits, Bit 7-6
#define     PM_pLockOffMask 0xC0
#define     PM_pLockOffShift 6
#define PM_pLockFallback                        3      // 1 Bit, Bit 5
#define     PM_pLockFallbackMask 0x20
#define     PM_pLockFallbackShift 5
#define PM_pPhaseChange                         3      // 1 Bit, Bit 4
#define     PM_pPhaseChangeMask 0x10
#define     PM_pPhaseChangeShift 4
#define PM_pPresenceUsage                       3      // 2 Bits, Bit 3-2
#define     PM_pPresenceUsageMask 0x0C
#define     PM_pPresenceUsageShift 2
#define PM_pPresenceUsagePIR                    3      // 2 Bits, Bit 3-2
#define     PM_pPresenceUsagePIRMask 0x0C
#define     PM_pPresenceUsagePIRShift 2
#define PM_pAutoOffIsLeave                      3      // 1 Bit, Bit 1
#define     PM_pAutoOffIsLeaveMask 0x02
#define     PM_pAutoOffIsLeaveShift 1
#define PM_pManualModeKeyCount                  3      // 1 Bit, Bit 0
#define     PM_pManualModeKeyCountMask 0x01
#define     PM_pManualModeKeyCountShift 0
#define PM_pBrightnessRead                      4      // 1 Bit, Bit 7
#define     PM_pBrightnessReadMask 0x80
#define     PM_pBrightnessReadShift 7
#define PM_pStartReadLux                        4      // 1 Bit, Bit 6
#define     PM_pStartReadLuxMask 0x40
#define     PM_pStartReadLuxShift 6
#define PM_pStartReadPresence1                  4      // 1 Bit, Bit 5
#define     PM_pStartReadPresence1Mask 0x20
#define     PM_pStartReadPresence1Shift 5
#define PM_pStartReadPresence2                  4      // 1 Bit, Bit 4
#define     PM_pStartReadPresence2Mask 0x10
#define     PM_pStartReadPresence2Shift 4
#define PM_pStartReadAktorState                 4      // 1 Bit, Bit 3
#define     PM_pStartReadAktorStateMask 0x08
#define     PM_pStartReadAktorStateShift 3
#define PM_pStartReadLock                       4      // 1 Bit, Bit 2
#define     PM_pStartReadLockMask 0x04
#define     PM_pStartReadLockShift 2
#define PM_pStartReadDayPhase                   4      // 1 Bit, Bit 1
#define     PM_pStartReadDayPhaseMask 0x02
#define     PM_pStartReadDayPhaseShift 1
#define PM_pStartReadScene                      4      // 1 Bit, Bit 0
#define     PM_pStartReadSceneMask 0x01
#define     PM_pStartReadSceneShift 0
#define PM_pLeaveRoomModeAll                    5      // 3 Bits, Bit 7-5
#define     PM_pLeaveRoomModeAllMask 0xE0
#define     PM_pLeaveRoomModeAllShift 5
#define PM_pLeaveRoomModeMove                   5      // 3 Bits, Bit 7-5
#define     PM_pLeaveRoomModeMoveMask 0xE0
#define     PM_pLeaveRoomModeMoveShift 5
#define PM_pLeaveRoomModeReset                  5      // 3 Bits, Bit 7-5
#define     PM_pLeaveRoomModeResetMask 0xE0
#define     PM_pLeaveRoomModeResetShift 5
#define PM_pExternalSupportsReset               5      // 2 Bits, Bit 4-3
#define     PM_pExternalSupportsResetMask 0x18
#define     PM_pExternalSupportsResetShift 3
#define PM_pPresenceKeepAlive                   5      // 1 Bit, Bit 2
#define     PM_pPresenceKeepAliveMask 0x04
#define     PM_pPresenceKeepAliveShift 2
#define PM_pMoveKeepAlive                       5      // 1 Bit, Bit 1
#define     PM_pMoveKeepAliveMask 0x02
#define     PM_pMoveKeepAliveShift 1
#define PM_pOutput1SendAdditional               6      // 2 Bits, Bit 7-6
#define     PM_pOutput1SendAdditionalMask 0xC0
#define     PM_pOutput1SendAdditionalShift 6
#define PM_pOutput2SendAdditional               6      // 2 Bits, Bit 5-4
#define     PM_pOutput2SendAdditionalMask 0x30
#define     PM_pOutput2SendAdditionalShift 4
#define PM_pActorState                          6      // 2 Bits, Bit 3-2
#define     PM_pActorStateMask 0x0C
#define     PM_pActorStateShift 2
#define PM_pMoveUsage                           6      // 2 Bits, Bit 1-0
#define     PM_pMoveUsageMask 0x03
#define     PM_pMoveUsageShift 0
#define PM_pChannelDelayBase                    7      // 2 Bits, Bit 7-6
#define     PM_pChannelDelayBaseMask 0xC0
#define     PM_pChannelDelayBaseShift 6
#define PM_pChannelDelayTime                    7      // 14 Bits, Bit 13-0
#define     PM_pChannelDelayTimeMask 0x3FFF
#define     PM_pChannelDelayTimeShift 0
#define PM_pLockFallbackBase                    9      // 2 Bits, Bit 7-6
#define     PM_pLockFallbackBaseMask 0xC0
#define     PM_pLockFallbackBaseShift 6
#define PM_pLockFallbackTime                    9      // 14 Bits, Bit 13-0
#define     PM_pLockFallbackTimeMask 0x3FFF
#define     PM_pLockFallbackTimeShift 0
#define PM_pDowntimeOffBase                    11      // 2 Bits, Bit 7-6
#define     PM_pDowntimeOffBaseMask 0xC0
#define     PM_pDowntimeOffBaseShift 6
#define PM_pDowntimeOffTime                    11      // 14 Bits, Bit 13-0
#define     PM_pDowntimeOffTimeMask 0x3FFF
#define     PM_pDowntimeOffTimeShift 0
#define PM_pAdaptiveDelayBase                  13      // 2 Bits, Bit 7-6
#define     PM_pAdaptiveDelayBaseMask 0xC0
#define     PM_pAdaptiveDelayBaseShift 6
#define PM_pAdaptiveDelayTime                  13      // 14 Bits, Bit 13-0
#define     PM_pAdaptiveDelayTimeMask 0x3FFF
#define     PM_pAdaptiveDelayTimeShift 0
#define PM_pPhase1Scene                        15      // 8 Bits, Bit 7-0
#define PM_pPhase2Scene                        16      // 8 Bits, Bit 7-0
#define PM_pPhase3Scene                        17      // 8 Bits, Bit 7-0
#define PM_pPhase4Scene                        18      // 8 Bits, Bit 7-0
#define PM_pScene0                             19      // 8 Bits, Bit 7-0
#define PM_pScene1                             20      // 8 Bits, Bit 7-0
#define PM_pScene2                             21      // 8 Bits, Bit 7-0
#define PM_pScene3                             22      // 8 Bits, Bit 7-0
#define PM_pScene4                             23      // 8 Bits, Bit 7-0
#define PM_pScene5                             24      // 8 Bits, Bit 7-0
#define PM_pScene6                             25      // 8 Bits, Bit 7-0
#define PM_pScene7                             26      // 8 Bits, Bit 7-0
#define PM_pScene8                             27      // 8 Bits, Bit 7-0
#define PM_pScene9                             28      // 8 Bits, Bit 7-0
#define PM_pSceneAction0                       29      // 8 Bits, Bit 7-0
#define PM_pSceneAction1                       30      // 8 Bits, Bit 7-0
#define PM_pSceneAction2                       31      // 8 Bits, Bit 7-0
#define PM_pSceneAction3                       32      // 8 Bits, Bit 7-0
#define PM_pSceneAction4                       33      // 8 Bits, Bit 7-0
#define PM_pSceneAction5                       34      // 8 Bits, Bit 7-0
#define PM_pSceneAction6                       35      // 8 Bits, Bit 7-0
#define PM_pSceneAction7                       36      // 8 Bits, Bit 7-0
#define PM_pSceneAction8                       37      // 8 Bits, Bit 7-0
#define PM_pSceneAction9                       38      // 8 Bits, Bit 7-0
#define PM_pIntLux                             39      // 1 Bit, Bit 7
#define     PM_pIntLuxMask 0x80
#define     PM_pIntLuxShift 7
#define PM_pNumLux                             39      // 15 Bits, Bit 14-0
#define     PM_pNumLuxMask 0x7FFF
#define     PM_pNumLuxShift 0
#define PM_pIntPresence1                       41      // 1 Bit, Bit 7
#define     PM_pIntPresence1Mask 0x80
#define     PM_pIntPresence1Shift 7
#define PM_pNumPresence1                       41      // 15 Bits, Bit 14-0
#define     PM_pNumPresence1Mask 0x7FFF
#define     PM_pNumPresence1Shift 0
#define PM_pIntPresence2                       43      // 1 Bit, Bit 7
#define     PM_pIntPresence2Mask 0x80
#define     PM_pIntPresence2Shift 7
#define PM_pNumPresence2                       43      // 15 Bits, Bit 14-0
#define     PM_pNumPresence2Mask 0x7FFF
#define     PM_pNumPresence2Shift 0
#define PM_pIntSetAuto                         45      // 1 Bit, Bit 7
#define     PM_pIntSetAutoMask 0x80
#define     PM_pIntSetAutoShift 7
#define PM_pNumSetAuto                         45      // 15 Bits, Bit 14-0
#define     PM_pNumSetAutoMask 0x7FFF
#define     PM_pNumSetAutoShift 0
#define PM_pIntSetManual                       47      // 1 Bit, Bit 7
#define     PM_pIntSetManualMask 0x80
#define     PM_pIntSetManualShift 7
#define PM_pNumSetManual                       47      // 15 Bits, Bit 14-0
#define     PM_pNumSetManualMask 0x7FFF
#define     PM_pNumSetManualShift 0
#define PM_pIntActorState                      49      // 1 Bit, Bit 7
#define     PM_pIntActorStateMask 0x80
#define     PM_pIntActorStateShift 7
#define PM_pNumActorState                      49      // 15 Bits, Bit 14-0
#define     PM_pNumActorStateMask 0x7FFF
#define     PM_pNumActorStateShift 0
#define PM_pIntLock                            51      // 1 Bit, Bit 7
#define     PM_pIntLockMask 0x80
#define     PM_pIntLockShift 7
#define PM_pNumLock                            51      // 15 Bits, Bit 14-0
#define     PM_pNumLockMask 0x7FFF
#define     PM_pNumLockShift 0
#define PM_pIntReset                           53      // 1 Bit, Bit 7
#define     PM_pIntResetMask 0x80
#define     PM_pIntResetShift 7
#define PM_pNumReset                           53      // 15 Bits, Bit 14-0
#define     PM_pNumResetMask 0x7FFF
#define     PM_pNumResetShift 0
#define PM_pIntDayPhase                        55      // 1 Bit, Bit 7
#define     PM_pIntDayPhaseMask 0x80
#define     PM_pIntDayPhaseShift 7
#define PM_pNumDayPhase                        55      // 15 Bits, Bit 14-0
#define     PM_pNumDayPhaseMask 0x7FFF
#define     PM_pNumDayPhaseShift 0
#define PM_pIntScene                           57      // 1 Bit, Bit 7
#define     PM_pIntSceneMask 0x80
#define     PM_pIntSceneShift 7
#define PM_pNumScene                           57      // 15 Bits, Bit 14-0
#define     PM_pNumSceneMask 0x7FFF
#define     PM_pNumSceneShift 0
#define PM_pABrightnessAuto                    59      // 2 Bits, Bit 7-6
#define     PM_pABrightnessAutoMask 0xC0
#define     PM_pABrightnessAutoShift 6
#define PM_pAPresenceShort                     59      // 1 Bit, Bit 5
#define     PM_pAPresenceShortMask 0x20
#define     PM_pAPresenceShortShift 5
#define PM_pALockHardwareLEDs                  59      // 1 Bit, Bit 4
#define     PM_pALockHardwareLEDsMask 0x10
#define     PM_pALockHardwareLEDsShift 4
#define PM_pAOutput1Filter                     59      // 2 Bits, Bit 3-2
#define     PM_pAOutput1FilterMask 0x0C
#define     PM_pAOutput1FilterShift 2
#define PM_pAOutput2Filter                     59      // 2 Bits, Bit 1-0
#define     PM_pAOutput2FilterMask 0x03
#define     PM_pAOutput2FilterShift 0
#define PM_pAManualWithPresence                60      // 1 Bit, Bit 7
#define     PM_pAManualWithPresenceMask 0x80
#define     PM_pAManualWithPresenceShift 7
#define PM_pAPresenceShortNoSwitch             60      // 1 Bit, Bit 6
#define     PM_pAPresenceShortNoSwitchMask 0x40
#define     PM_pAPresenceShortNoSwitchShift 6
#define PM_pAPresenceShortCalculation          60      // 1 Bit, Bit 5
#define     PM_pAPresenceShortCalculationMask 0x20
#define     PM_pAPresenceShortCalculationShift 5
#define PM_pADayPhaseFunction                  60      // 2 Bits, Bit 4-3
#define     PM_pADayPhaseFunctionMask 0x18
#define     PM_pADayPhaseFunctionShift 3
#define PM_pABrightnessSuppress                60      // 1 Bit, Bit 2
#define     PM_pABrightnessSuppressMask 0x04
#define     PM_pABrightnessSuppressShift 2
#define PM_pAPresenceDelayBase                 61      // 2 Bits, Bit 7-6
#define     PM_pAPresenceDelayBaseMask 0xC0
#define     PM_pAPresenceDelayBaseShift 6
#define PM_pAPresenceDelayTime                 61      // 14 Bits, Bit 13-0
#define     PM_pAPresenceDelayTimeMask 0x3FFF
#define     PM_pAPresenceDelayTimeShift 0
#define PM_pAPresenceShortDurationBase         63      // 2 Bits, Bit 7-6
#define     PM_pAPresenceShortDurationBaseMask 0xC0
#define     PM_pAPresenceShortDurationBaseShift 6
#define PM_pAPresenceShortDurationTime         63      // 14 Bits, Bit 13-0
#define     PM_pAPresenceShortDurationTimeMask 0x3FFF
#define     PM_pAPresenceShortDurationTimeShift 0
#define PM_pAPresenceShortDelayBase            65      // 2 Bits, Bit 7-6
#define     PM_pAPresenceShortDelayBaseMask 0xC0
#define     PM_pAPresenceShortDelayBaseShift 6
#define PM_pAPresenceShortDelayTime            65      // 14 Bits, Bit 13-0
#define     PM_pAPresenceShortDelayTimeMask 0x3FFF
#define     PM_pAPresenceShortDelayTimeShift 0
#define PM_pABrightnessOffDelayBase            67      // 2 Bits, Bit 7-6
#define     PM_pABrightnessOffDelayBaseMask 0xC0
#define     PM_pABrightnessOffDelayBaseShift 6
#define PM_pABrightnessOffDelayTime            67      // 14 Bits, Bit 13-0
#define     PM_pABrightnessOffDelayTimeMask 0x3FFF
#define     PM_pABrightnessOffDelayTimeShift 0
#define PM_pAManualFallbackDelayBase           69      // 2 Bits, Bit 7-6
#define     PM_pAManualFallbackDelayBaseMask 0xC0
#define     PM_pAManualFallbackDelayBaseShift 6
#define PM_pAManualFallbackDelayTime           69      // 14 Bits, Bit 13-0
#define     PM_pAManualFallbackDelayTimeMask 0x3FFF
#define     PM_pAManualFallbackDelayTimeShift 0
#define PM_pABrightnessOn                      71      // uint16_t
#define PM_pABrightnessDelta                   73      // uint16_t
#define PM_pAOutput1On                         75      // 8 Bits, Bit 7-0
#define PM_pAOutput1OnValue                    75      // uint8_t
#define PM_pAOutput1OnScene                    75      // 8 Bits, Bit 7-0
#define PM_pAOutput1OnDim                      75      // uint8_t
#define PM_pAOutput1Off                        76      // 8 Bits, Bit 7-0
#define PM_pAOutput1OffValue                   76      // uint8_t
#define PM_pAOutput1OffScene                   76      // 8 Bits, Bit 7-0
#define PM_pAOutput1OffDim                     76      // uint8_t
#define PM_pAOutput2On                         77      // 8 Bits, Bit 7-0
#define PM_pAOutput2OnValue                    77      // uint8_t
#define PM_pAOutput2OnScene                    77      // 8 Bits, Bit 7-0
#define PM_pAOutput2OnDim                      77      // uint8_t
#define PM_pAOutput2Off                        78      // 8 Bits, Bit 7-0
#define PM_pAOutput2OffValue                   78      // uint8_t
#define PM_pAOutput2OffScene                   78      // 8 Bits, Bit 7-0
#define PM_pAOutput2OffDim                     78      // uint8_t
#define PM_pBBrightnessAuto                    79      // 2 Bits, Bit 7-6
#define     PM_pBBrightnessAutoMask 0xC0
#define     PM_pBBrightnessAutoShift 6
#define PM_pBPresenceShort                     79      // 1 Bit, Bit 5
#define     PM_pBPresenceShortMask 0x20
#define     PM_pBPresenceShortShift 5
#define PM_pBLockHardwareLEDs                  79      // 1 Bit, Bit 4
#define     PM_pBLockHardwareLEDsMask 0x10
#define     PM_pBLockHardwareLEDsShift 4
#define PM_pBOutput1Filter                     79      // 2 Bits, Bit 3-2
#define     PM_pBOutput1FilterMask 0x0C
#define     PM_pBOutput1FilterShift 2
#define PM_pBOutput2Filter                     79      // 2 Bits, Bit 1-0
#define     PM_pBOutput2FilterMask 0x03
#define     PM_pBOutput2FilterShift 0
#define PM_pBManualWithPresence                80      // 1 Bit, Bit 7
#define     PM_pBManualWithPresenceMask 0x80
#define     PM_pBManualWithPresenceShift 7
#define PM_pBPresenceShortNoSwitch             80      // 1 Bit, Bit 6
#define     PM_pBPresenceShortNoSwitchMask 0x40
#define     PM_pBPresenceShortNoSwitchShift 6
#define PM_pBPresenceShortCalculation          80      // 1 Bit, Bit 5
#define     PM_pBPresenceShortCalculationMask 0x20
#define     PM_pBPresenceShortCalculationShift 5
#define PM_pBDayPhaseFunction                  80      // 2 Bits, Bit 4-3
#define     PM_pBDayPhaseFunctionMask 0x18
#define     PM_pBDayPhaseFunctionShift 3
#define PM_pBBrightnessSuppress                80      // 1 Bit, Bit 2
#define     PM_pBBrightnessSuppressMask 0x04
#define     PM_pBBrightnessSuppressShift 2
#define PM_pBPresenceDelayBase                 81      // 2 Bits, Bit 7-6
#define     PM_pBPresenceDelayBaseMask 0xC0
#define     PM_pBPresenceDelayBaseShift 6
#define PM_pBPresenceDelayTime                 81      // 14 Bits, Bit 13-0
#define     PM_pBPresenceDelayTimeMask 0x3FFF
#define     PM_pBPresenceDelayTimeShift 0
#define PM_pBPresenceShortDurationBase         83      // 2 Bits, Bit 7-6
#define     PM_pBPresenceShortDurationBaseMask 0xC0
#define     PM_pBPresenceShortDurationBaseShift 6
#define PM_pBPresenceShortDurationTime         83      // 14 Bits, Bit 13-0
#define     PM_pBPresenceShortDurationTimeMask 0x3FFF
#define     PM_pBPresenceShortDurationTimeShift 0
#define PM_pBPresenceShortDelayBase            85      // 2 Bits, Bit 7-6
#define     PM_pBPresenceShortDelayBaseMask 0xC0
#define     PM_pBPresenceShortDelayBaseShift 6
#define PM_pBPresenceShortDelayTime            85      // 14 Bits, Bit 13-0
#define     PM_pBPresenceShortDelayTimeMask 0x3FFF
#define     PM_pBPresenceShortDelayTimeShift 0
#define PM_pBBrightnessOffDelayBase            87      // 2 Bits, Bit 7-6
#define     PM_pBBrightnessOffDelayBaseMask 0xC0
#define     PM_pBBrightnessOffDelayBaseShift 6
#define PM_pBBrightnessOffDelayTime            87      // 14 Bits, Bit 13-0
#define     PM_pBBrightnessOffDelayTimeMask 0x3FFF
#define     PM_pBBrightnessOffDelayTimeShift 0
#define PM_pBManualFallbackDelayBase           89      // 2 Bits, Bit 7-6
#define     PM_pBManualFallbackDelayBaseMask 0xC0
#define     PM_pBManualFallbackDelayBaseShift 6
#define PM_pBManualFallbackDelayTime           89      // 14 Bits, Bit 13-0
#define     PM_pBManualFallbackDelayTimeMask 0x3FFF
#define     PM_pBManualFallbackDelayTimeShift 0
#define PM_pBBrightnessOn                      91      // uint16_t
#define PM_pBBrightnessDelta                   93      // uint16_t
#define PM_pBOutput1On                         95      // 8 Bits, Bit 7-0
#define PM_pBOutput1OnValue                    95      // uint8_t
#define PM_pBOutput1OnScene                    95      // 8 Bits, Bit 7-0
#define PM_pBOutput1OnDim                      95      // uint8_t
#define PM_pBOutput1Off                        96      // 8 Bits, Bit 7-0
#define PM_pBOutput1OffValue                   96      // uint8_t
#define PM_pBOutput1OffScene                   96      // 8 Bits, Bit 7-0
#define PM_pBOutput1OffDim                     96      // uint8_t
#define PM_pBOutput2On                         97      // 8 Bits, Bit 7-0
#define PM_pBOutput2OnValue                    97      // uint8_t
#define PM_pBOutput2OnScene                    97      // 8 Bits, Bit 7-0
#define PM_pBOutput2OnDim                      97      // uint8_t
#define PM_pBOutput2Off                        98      // 8 Bits, Bit 7-0
#define PM_pBOutput2OffValue                   98      // uint8_t
#define PM_pBOutput2OffScene                   98      // 8 Bits, Bit 7-0
#define PM_pBOutput2OffDim                     98      // uint8_t
#define PM_pCBrightnessAuto                    99      // 2 Bits, Bit 7-6
#define     PM_pCBrightnessAutoMask 0xC0
#define     PM_pCBrightnessAutoShift 6
#define PM_pCPresenceShort                     99      // 1 Bit, Bit 5
#define     PM_pCPresenceShortMask 0x20
#define     PM_pCPresenceShortShift 5
#define PM_pCLockHardwareLEDs                  99      // 1 Bit, Bit 4
#define     PM_pCLockHardwareLEDsMask 0x10
#define     PM_pCLockHardwareLEDsShift 4
#define PM_pCOutput1Filter                     99      // 2 Bits, Bit 3-2
#define     PM_pCOutput1FilterMask 0x0C
#define     PM_pCOutput1FilterShift 2
#define PM_pCOutput2Filter                     99      // 2 Bits, Bit 1-0
#define     PM_pCOutput2FilterMask 0x03
#define     PM_pCOutput2FilterShift 0
#define PM_pCManualWithPresence                100      // 1 Bit, Bit 7
#define     PM_pCManualWithPresenceMask 0x80
#define     PM_pCManualWithPresenceShift 7
#define PM_pCPresenceShortNoSwitch             100      // 1 Bit, Bit 6
#define     PM_pCPresenceShortNoSwitchMask 0x40
#define     PM_pCPresenceShortNoSwitchShift 6
#define PM_pCPresenceShortCalculation          100      // 1 Bit, Bit 5
#define     PM_pCPresenceShortCalculationMask 0x20
#define     PM_pCPresenceShortCalculationShift 5
#define PM_pCDayPhaseFunction                  100      // 2 Bits, Bit 4-3
#define     PM_pCDayPhaseFunctionMask 0x18
#define     PM_pCDayPhaseFunctionShift 3
#define PM_pCBrightnessSuppress                100      // 1 Bit, Bit 2
#define     PM_pCBrightnessSuppressMask 0x04
#define     PM_pCBrightnessSuppressShift 2
#define PM_pCPresenceDelayBase                 101      // 2 Bits, Bit 7-6
#define     PM_pCPresenceDelayBaseMask 0xC0
#define     PM_pCPresenceDelayBaseShift 6
#define PM_pCPresenceDelayTime                 101      // 14 Bits, Bit 13-0
#define     PM_pCPresenceDelayTimeMask 0x3FFF
#define     PM_pCPresenceDelayTimeShift 0
#define PM_pCPresenceShortDurationBase         103      // 2 Bits, Bit 7-6
#define     PM_pCPresenceShortDurationBaseMask 0xC0
#define     PM_pCPresenceShortDurationBaseShift 6
#define PM_pCPresenceShortDurationTime         103      // 14 Bits, Bit 13-0
#define     PM_pCPresenceShortDurationTimeMask 0x3FFF
#define     PM_pCPresenceShortDurationTimeShift 0
#define PM_pCPresenceShortDelayBase            105      // 2 Bits, Bit 7-6
#define     PM_pCPresenceShortDelayBaseMask 0xC0
#define     PM_pCPresenceShortDelayBaseShift 6
#define PM_pCPresenceShortDelayTime            105      // 14 Bits, Bit 13-0
#define     PM_pCPresenceShortDelayTimeMask 0x3FFF
#define     PM_pCPresenceShortDelayTimeShift 0
#define PM_pCBrightnessOffDelayBase            107      // 2 Bits, Bit 7-6
#define     PM_pCBrightnessOffDelayBaseMask 0xC0
#define     PM_pCBrightnessOffDelayBaseShift 6
#define PM_pCBrightnessOffDelayTime            107      // 14 Bits, Bit 13-0
#define     PM_pCBrightnessOffDelayTimeMask 0x3FFF
#define     PM_pCBrightnessOffDelayTimeShift 0
#define PM_pCManualFallbackDelayBase           109      // 2 Bits, Bit 7-6
#define     PM_pCManualFallbackDelayBaseMask 0xC0
#define     PM_pCManualFallbackDelayBaseShift 6
#define PM_pCManualFallbackDelayTime           109      // 14 Bits, Bit 13-0
#define     PM_pCManualFallbackDelayTimeMask 0x3FFF
#define     PM_pCManualFallbackDelayTimeShift 0
#define PM_pCBrightnessOn                      111      // uint16_t
#define PM_pCBrightnessDelta                   113      // uint16_t
#define PM_pCOutput1On                         115      // 8 Bits, Bit 7-0
#define PM_pCOutput1OnValue                    115      // uint8_t
#define PM_pCOutput1OnScene                    115      // 8 Bits, Bit 7-0
#define PM_pCOutput1OnDim                      115      // uint8_t
#define PM_pCOutput1Off                        116      // 8 Bits, Bit 7-0
#define PM_pCOutput1OffValue                   116      // uint8_t
#define PM_pCOutput1OffScene                   116      // 8 Bits, Bit 7-0
#define PM_pCOutput1OffDim                     116      // uint8_t
#define PM_pCOutput2On                         117      // 8 Bits, Bit 7-0
#define PM_pCOutput2OnValue                    117      // uint8_t
#define PM_pCOutput2OnScene                    117      // 8 Bits, Bit 7-0
#define PM_pCOutput2OnDim                      117      // uint8_t
#define PM_pCOutput2Off                        118      // 8 Bits, Bit 7-0
#define PM_pCOutput2OffValue                   118      // uint8_t
#define PM_pCOutput2OffScene                   118      // 8 Bits, Bit 7-0
#define PM_pCOutput2OffDim                     118      // uint8_t
#define PM_pDBrightnessAuto                    119      // 2 Bits, Bit 7-6
#define     PM_pDBrightnessAutoMask 0xC0
#define     PM_pDBrightnessAutoShift 6
#define PM_pDPresenceShort                     119      // 1 Bit, Bit 5
#define     PM_pDPresenceShortMask 0x20
#define     PM_pDPresenceShortShift 5
#define PM_pDLockHardwareLEDs                  119      // 1 Bit, Bit 4
#define     PM_pDLockHardwareLEDsMask 0x10
#define     PM_pDLockHardwareLEDsShift 4
#define PM_pDOutput1Filter                     119      // 2 Bits, Bit 3-2
#define     PM_pDOutput1FilterMask 0x0C
#define     PM_pDOutput1FilterShift 2
#define PM_pDOutput2Filter                     119      // 2 Bits, Bit 1-0
#define     PM_pDOutput2FilterMask 0x03
#define     PM_pDOutput2FilterShift 0
#define PM_pDManualWithPresence                120      // 1 Bit, Bit 7
#define     PM_pDManualWithPresenceMask 0x80
#define     PM_pDManualWithPresenceShift 7
#define PM_pDPresenceShortNoSwitch             120      // 1 Bit, Bit 6
#define     PM_pDPresenceShortNoSwitchMask 0x40
#define     PM_pDPresenceShortNoSwitchShift 6
#define PM_pDPresenceShortCalculation          120      // 1 Bit, Bit 5
#define     PM_pDPresenceShortCalculationMask 0x20
#define     PM_pDPresenceShortCalculationShift 5
#define PM_pDDayPhaseFunction                  120      // 2 Bits, Bit 4-3
#define     PM_pDDayPhaseFunctionMask 0x18
#define     PM_pDDayPhaseFunctionShift 3
#define PM_pDBrightnessSuppress                120      // 1 Bit, Bit 2
#define     PM_pDBrightnessSuppressMask 0x04
#define     PM_pDBrightnessSuppressShift 2
#define PM_pDPresenceDelayBase                 121      // 2 Bits, Bit 7-6
#define     PM_pDPresenceDelayBaseMask 0xC0
#define     PM_pDPresenceDelayBaseShift 6
#define PM_pDPresenceDelayTime                 121      // 14 Bits, Bit 13-0
#define     PM_pDPresenceDelayTimeMask 0x3FFF
#define     PM_pDPresenceDelayTimeShift 0
#define PM_pDPresenceShortDurationBase         123      // 2 Bits, Bit 7-6
#define     PM_pDPresenceShortDurationBaseMask 0xC0
#define     PM_pDPresenceShortDurationBaseShift 6
#define PM_pDPresenceShortDurationTime         123      // 14 Bits, Bit 13-0
#define     PM_pDPresenceShortDurationTimeMask 0x3FFF
#define     PM_pDPresenceShortDurationTimeShift 0
#define PM_pDPresenceShortDelayBase            125      // 2 Bits, Bit 7-6
#define     PM_pDPresenceShortDelayBaseMask 0xC0
#define     PM_pDPresenceShortDelayBaseShift 6
#define PM_pDPresenceShortDelayTime            125      // 14 Bits, Bit 13-0
#define     PM_pDPresenceShortDelayTimeMask 0x3FFF
#define     PM_pDPresenceShortDelayTimeShift 0
#define PM_pDBrightnessOffDelayBase            127      // 2 Bits, Bit 7-6
#define     PM_pDBrightnessOffDelayBaseMask 0xC0
#define     PM_pDBrightnessOffDelayBaseShift 6
#define PM_pDBrightnessOffDelayTime            127      // 14 Bits, Bit 13-0
#define     PM_pDBrightnessOffDelayTimeMask 0x3FFF
#define     PM_pDBrightnessOffDelayTimeShift 0
#define PM_pDManualFallbackDelayBase           129      // 2 Bits, Bit 7-6
#define     PM_pDManualFallbackDelayBaseMask 0xC0
#define     PM_pDManualFallbackDelayBaseShift 6
#define PM_pDManualFallbackDelayTime           129      // 14 Bits, Bit 13-0
#define     PM_pDManualFallbackDelayTimeMask 0x3FFF
#define     PM_pDManualFallbackDelayTimeShift 0
#define PM_pDBrightnessOn                      131      // uint16_t
#define PM_pDBrightnessDelta                   133      // uint16_t
#define PM_pDOutput1On                         135      // 8 Bits, Bit 7-0
#define PM_pDOutput1OnValue                    135      // uint8_t
#define PM_pDOutput1OnScene                    135      // 8 Bits, Bit 7-0
#define PM_pDOutput1OnDim                      135      // uint8_t
#define PM_pDOutput1Off                        136      // 8 Bits, Bit 7-0
#define PM_pDOutput1OffValue                   136      // uint8_t
#define PM_pDOutput1OffScene                   136      // 8 Bits, Bit 7-0
#define PM_pDOutput1OffDim                     136      // uint8_t
#define PM_pDOutput2On                         137      // 8 Bits, Bit 7-0
#define PM_pDOutput2OnValue                    137      // uint8_t
#define PM_pDOutput2OnScene                    137      // 8 Bits, Bit 7-0
#define PM_pDOutput2OnDim                      137      // uint8_t
#define PM_pDOutput2Off                        138      // 8 Bits, Bit 7-0
#define PM_pDOutput2OffValue                   138      // uint8_t
#define PM_pDOutput2OffScene                   138      // 8 Bits, Bit 7-0
#define PM_pDOutput2OffDim                     138      // uint8_t

// Eingänge für externen Melder
#define ParamPM_pPresenceInputs                     ((knx.paramByte(PM_ParamCalcIndex(PM_pPresenceInputs)) & PM_pPresenceInputsMask) >> PM_pPresenceInputsShift)
// Eingang Präsenz
#define ParamPM_pPresenceType                       ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pPresenceType)) & PM_pPresenceTypeMask))
// Eingang Bewegung
#define ParamPM_pMoveType                           ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pMoveType)) & PM_pMoveTypeMask))
// Tagesphasen über Tag-/Nacht-Objekt verfügbar machen?
#define ParamPM_pPhaseBool                          ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pPhaseBool)) & PM_pPhaseBoolMask))
// Anzahl Tagesphasen
#define ParamPM_pPhaseCount                         (knx.paramByte(PM_ParamCalcIndex(PM_pPhaseCount)) & PM_pPhaseCountMask)
// Ausgang 1 ist vom Typ
#define ParamPM_pOutput1Type                        (PT_OutputType)((knx.paramByte(PM_ParamCalcIndex(PM_pOutput1Type)) & PM_pOutput1TypeMask) >> PM_pOutput1TypeShift)
// Ausgang 2 ist vom Typ
#define ParamPM_pOutput2Type                        (PT_OutputType)((knx.paramByte(PM_ParamCalcIndex(PM_pOutput2Type)) & PM_pOutput2TypeMask) >> PM_pOutput2TypeShift)
// Kanalaktivität
#define ParamPM_pChannelActive                      (PT_ChannelActive)(knx.paramByte(PM_ParamCalcIndex(PM_pChannelActive)) & PM_pChannelActiveMask)
// Kanal ist Helligkeitsabhängig
#define ParamPM_pBrightnessIndependent              ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBrightnessIndependent)) & PM_pBrightnessIndependentMask))
// Eingebauten Helligkeitssensor verwenden?
#define ParamPM_pBrightnessIntern                   ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBrightnessIntern)) & PM_pBrightnessInternMask))
// Sperrobjekt
#define ParamPM_pLockType                           ((knx.paramByte(PM_ParamCalcIndex(PM_pLockType)) & PM_pLockTypeMask) >> PM_pLockTypeShift)
// Sperraktivität
#define ParamPM_pLockActive                         ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pLockActive)) & PM_pLockActiveMask))
// Beim EINschalten wird
#define ParamPM_pLockOn                             (PT_PMLock)(knx.paramByte(PM_ParamCalcIndex(PM_pLockOn)) & PM_pLockOnMask)
// Beim AUSschalten wird
#define ParamPM_pLockOff                            (PT_PMLock)((knx.paramByte(PM_ParamCalcIndex(PM_pLockOff)) & PM_pLockOffMask) >> PM_pLockOffShift)
// Mit Rückfallzeit?
#define ParamPM_pLockFallback                       ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pLockFallback)) & PM_pLockFallbackMask))
// Neue Tagesphase übernehmen
#define ParamPM_pPhaseChange                        ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pPhaseChange)) & PM_pPhaseChangeMask))
// Eingebauten Präsenzsensor verwenden?
#define ParamPM_pPresenceUsage                      ((knx.paramByte(PM_ParamCalcIndex(PM_pPresenceUsage)) & PM_pPresenceUsageMask) >> PM_pPresenceUsageShift)
// Eingebauten Präsenzsensor verwenden?
#define ParamPM_pPresenceUsagePIR                   ((knx.paramByte(PM_ParamCalcIndex(PM_pPresenceUsagePIR)) & PM_pPresenceUsagePIRMask) >> PM_pPresenceUsagePIRShift)
// 'Automatik übersteuern'=AUS heißt 'Raum verlassen'
#define ParamPM_pAutoOffIsLeave                     ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pAutoOffIsLeave)) & PM_pAutoOffIsLeaveMask))
// Tastenmodus für 'Manuell übersteuern'
#define ParamPM_pManualModeKeyCount                 (PT_KeyCount)(knx.paramByte(PM_ParamCalcIndex(PM_pManualModeKeyCount)) & PM_pManualModeKeyCountMask)
// Nach Totzeit Lesetelegramm senden?
#define ParamPM_pBrightnessRead                     ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBrightnessRead)) & PM_pBrightnessReadMask))
// Helligkeit nach Neustart vom Bus lesen?
#define ParamPM_pStartReadLux                       ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pStartReadLux)) & PM_pStartReadLuxMask))
// Präsenz A nach Neustart vom Bus lesen?
#define ParamPM_pStartReadPresence1                 ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pStartReadPresence1)) & PM_pStartReadPresence1Mask))
// Präsenz B nach Neustart vom Bus lesen?
#define ParamPM_pStartReadPresence2                 ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pStartReadPresence2)) & PM_pStartReadPresence2Mask))
// Aktorstatus nach Neustart vom Bus lesen?
#define ParamPM_pStartReadAktorState                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pStartReadAktorState)) & PM_pStartReadAktorStateMask))
// Sperre nach Neustart vom Bus lesen?
#define ParamPM_pStartReadLock                      ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pStartReadLock)) & PM_pStartReadLockMask))
// Tagesphase nach Neustart vom Bus lesen?
#define ParamPM_pStartReadDayPhase                  ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pStartReadDayPhase)) & PM_pStartReadDayPhaseMask))
// Steuerszene nach Neustart vom Bus lesen?
#define ParamPM_pStartReadScene                     ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pStartReadScene)) & PM_pStartReadSceneMask))
// Modus für Raum verlassen
#define ParamPM_pLeaveRoomModeAll                   (PT_LeaveRoomMode)((knx.paramByte(PM_ParamCalcIndex(PM_pLeaveRoomModeAll)) & PM_pLeaveRoomModeAllMask) >> PM_pLeaveRoomModeAllShift)
// Modus für Raum verlassen
#define ParamPM_pLeaveRoomModeMove                  (PT_LeaveRoomMode)((knx.paramByte(PM_ParamCalcIndex(PM_pLeaveRoomModeMove)) & PM_pLeaveRoomModeMoveMask) >> PM_pLeaveRoomModeMoveShift)
// Modus für Raum verlassen
#define ParamPM_pLeaveRoomModeReset                 (PT_LeaveRoomMode)((knx.paramByte(PM_ParamCalcIndex(PM_pLeaveRoomModeReset)) & PM_pLeaveRoomModeResetMask) >> PM_pLeaveRoomModeResetShift)
// Externer PM kann über Bus zurückgesetzt werden?
#define ParamPM_pExternalSupportsReset              ((knx.paramByte(PM_ParamCalcIndex(PM_pExternalSupportsReset)) & PM_pExternalSupportsResetMask) >> PM_pExternalSupportsResetShift)
//     Eingang kann nicht einschalten,    aber bestehende Präsenz verlängern
#define ParamPM_pPresenceKeepAlive                  ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pPresenceKeepAlive)) & PM_pPresenceKeepAliveMask))
//     Eingang kann nicht einschalten,    aber bestehende Präsenz verlängern
#define ParamPM_pMoveKeepAlive                      ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pMoveKeepAlive)) & PM_pMoveKeepAliveMask))
// Ausgang sendet zusätzlich
#define ParamPM_pOutput1SendAdditional              ((knx.paramByte(PM_ParamCalcIndex(PM_pOutput1SendAdditional)) & PM_pOutput1SendAdditionalMask) >> PM_pOutput1SendAdditionalShift)
// Ausgang sendet zusätzlich
#define ParamPM_pOutput2SendAdditional              ((knx.paramByte(PM_ParamCalcIndex(PM_pOutput2SendAdditional)) & PM_pOutput2SendAdditionalMask) >> PM_pOutput2SendAdditionalShift)
// Aktorstatus AUS bedeutet
#define ParamPM_pActorState                         ((knx.paramByte(PM_ParamCalcIndex(PM_pActorState)) & PM_pActorStateMask) >> PM_pActorStateShift)
// Bewegungssignal auswerten
#define ParamPM_pMoveUsage                          (knx.paramByte(PM_ParamCalcIndex(PM_pMoveUsage)) & PM_pMoveUsageMask)
// Startverzögerung für diesen Kanal
#define ParamPM_pChannelDelayBase                   ((knx.paramByte(PM_ParamCalcIndex(PM_pChannelDelayBase)) & PM_pChannelDelayBaseMask) >> PM_pChannelDelayBaseShift)
// Startverzögerung für diesen Kanal
#define ParamPM_pChannelDelayTime                   (knx.paramWord(PM_ParamCalcIndex(PM_pChannelDelayTime)) & PM_pChannelDelayTimeMask)
// Startverzögerung für diesen Kanal (in Millisekunden)
#define ParamPM_pChannelDelayTimeMS                 (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pChannelDelayTime))))
// Rückfall nach
#define ParamPM_pLockFallbackBase                   ((knx.paramByte(PM_ParamCalcIndex(PM_pLockFallbackBase)) & PM_pLockFallbackBaseMask) >> PM_pLockFallbackBaseShift)
// Rückfall nach
#define ParamPM_pLockFallbackTime                   (knx.paramWord(PM_ParamCalcIndex(PM_pLockFallbackTime)) & PM_pLockFallbackTimeMask)
// Rückfall nach (in Millisekunden)
#define ParamPM_pLockFallbackTimeMS                 (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pLockFallbackTime))))
// Totzeit nach Raum verlassen
#define ParamPM_pDowntimeOffBase                    ((knx.paramByte(PM_ParamCalcIndex(PM_pDowntimeOffBase)) & PM_pDowntimeOffBaseMask) >> PM_pDowntimeOffBaseShift)
// Totzeit nach Raum verlassen
#define ParamPM_pDowntimeOffTime                    (knx.paramWord(PM_ParamCalcIndex(PM_pDowntimeOffTime)) & PM_pDowntimeOffTimeMask)
// Totzeit nach Raum verlassen (in Millisekunden)
#define ParamPM_pDowntimeOffTimeMS                  (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pDowntimeOffTime))))
// Totzeit bis zur Helligkeitsanpassung
#define ParamPM_pAdaptiveDelayBase                  ((knx.paramByte(PM_ParamCalcIndex(PM_pAdaptiveDelayBase)) & PM_pAdaptiveDelayBaseMask) >> PM_pAdaptiveDelayBaseShift)
// Totzeit bis zur Helligkeitsanpassung
#define ParamPM_pAdaptiveDelayTime                  (knx.paramWord(PM_ParamCalcIndex(PM_pAdaptiveDelayTime)) & PM_pAdaptiveDelayTimeMask)
// Totzeit bis zur Helligkeitsanpassung (in Millisekunden)
#define ParamPM_pAdaptiveDelayTimeMS                (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pAdaptiveDelayTime))))
// Szene Phase 1
#define ParamPM_pPhase1Scene                        (knx.paramByte(PM_ParamCalcIndex(PM_pPhase1Scene)))
// Szene Phase 2
#define ParamPM_pPhase2Scene                        (knx.paramByte(PM_ParamCalcIndex(PM_pPhase2Scene)))
// Szene Phase 3
#define ParamPM_pPhase3Scene                        (knx.paramByte(PM_ParamCalcIndex(PM_pPhase3Scene)))
// Szene Phase 4
#define ParamPM_pPhase4Scene                        (knx.paramByte(PM_ParamCalcIndex(PM_pPhase4Scene)))
// Szene0
#define ParamPM_pScene0                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene0)))
// Szene1
#define ParamPM_pScene1                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene1)))
// Szene2
#define ParamPM_pScene2                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene2)))
// Szene3
#define ParamPM_pScene3                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene3)))
// Szene4
#define ParamPM_pScene4                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene4)))
// Szene5
#define ParamPM_pScene5                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene5)))
// Szene6
#define ParamPM_pScene6                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene6)))
// Szene7
#define ParamPM_pScene7                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene7)))
// Szene8
#define ParamPM_pScene8                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene8)))
// Szene9
#define ParamPM_pScene9                             (knx.paramByte(PM_ParamCalcIndex(PM_pScene9)))
// SzeneAction0
#define ParamPM_pSceneAction0                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction0)))
// SzeneAction1
#define ParamPM_pSceneAction1                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction1)))
// SzeneAction2
#define ParamPM_pSceneAction2                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction2)))
// SzeneAction3
#define ParamPM_pSceneAction3                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction3)))
// SzeneAction4
#define ParamPM_pSceneAction4                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction4)))
// SzeneAction5
#define ParamPM_pSceneAction5                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction5)))
// SzeneAction6
#define ParamPM_pSceneAction6                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction6)))
// SzeneAction7
#define ParamPM_pSceneAction7                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction7)))
// SzeneAction8
#define ParamPM_pSceneAction8                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction8)))
// SzeneAction9
#define ParamPM_pSceneAction9                       (PT_SceneAction)(knx.paramByte(PM_ParamCalcIndex(PM_pSceneAction9)))
// Neues oder internes KO
#define ParamPM_pIntLux                             ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntLux)) & PM_pIntLuxMask))
// Nummer vom internen KO
#define ParamPM_pNumLux                             (knx.paramWord(PM_ParamCalcIndex(PM_pNumLux)) & PM_pNumLuxMask)
// Neues oder internes KO
#define ParamPM_pIntPresence1                       ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntPresence1)) & PM_pIntPresence1Mask))
// Nummer vom internen KO
#define ParamPM_pNumPresence1                       (knx.paramWord(PM_ParamCalcIndex(PM_pNumPresence1)) & PM_pNumPresence1Mask)
// Neues oder internes KO
#define ParamPM_pIntPresence2                       ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntPresence2)) & PM_pIntPresence2Mask))
// Nummer vom internen KO
#define ParamPM_pNumPresence2                       (knx.paramWord(PM_ParamCalcIndex(PM_pNumPresence2)) & PM_pNumPresence2Mask)
// Neues oder internes KO
#define ParamPM_pIntSetAuto                         ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntSetAuto)) & PM_pIntSetAutoMask))
// Nummer vom internen KO
#define ParamPM_pNumSetAuto                         (knx.paramWord(PM_ParamCalcIndex(PM_pNumSetAuto)) & PM_pNumSetAutoMask)
// Neues oder internes KO
#define ParamPM_pIntSetManual                       ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntSetManual)) & PM_pIntSetManualMask))
// Nummer vom internen KO
#define ParamPM_pNumSetManual                       (knx.paramWord(PM_ParamCalcIndex(PM_pNumSetManual)) & PM_pNumSetManualMask)
// Neues oder internes KO
#define ParamPM_pIntActorState                      ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntActorState)) & PM_pIntActorStateMask))
// Nummer vom internen KO
#define ParamPM_pNumActorState                      (knx.paramWord(PM_ParamCalcIndex(PM_pNumActorState)) & PM_pNumActorStateMask)
// Neues oder internes KO
#define ParamPM_pIntLock                            ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntLock)) & PM_pIntLockMask))
// Nummer vom internen KO
#define ParamPM_pNumLock                            (knx.paramWord(PM_ParamCalcIndex(PM_pNumLock)) & PM_pNumLockMask)
// Neues oder internes KO
#define ParamPM_pIntReset                           ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntReset)) & PM_pIntResetMask))
// Nummer vom internen KO
#define ParamPM_pNumReset                           (knx.paramWord(PM_ParamCalcIndex(PM_pNumReset)) & PM_pNumResetMask)
// Neues oder internes KO
#define ParamPM_pIntDayPhase                        ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntDayPhase)) & PM_pIntDayPhaseMask))
// Nummer vom internen KO
#define ParamPM_pNumDayPhase                        (knx.paramWord(PM_ParamCalcIndex(PM_pNumDayPhase)) & PM_pNumDayPhaseMask)
// Neues oder internes KO
#define ParamPM_pIntScene                           ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pIntScene)) & PM_pIntSceneMask))
// Nummer vom internen KO
#define ParamPM_pNumScene                           (knx.paramWord(PM_ParamCalcIndex(PM_pNumScene)) & PM_pNumSceneMask)
// Ausschalten über Helligkeit
#define ParamPM_pABrightnessAuto                    ((knx.paramByte(PM_ParamCalcIndex(PM_pABrightnessAuto)) & PM_pABrightnessAutoMask) >> PM_pABrightnessAutoShift)
// Kurze Anwesenheit erkennen?
#define ParamPM_pAPresenceShort                     ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pAPresenceShort)) & PM_pAPresenceShortMask))
// Diese Tagesphase sperrt Hardware-LEDs
#define ParamPM_pALockHardwareLEDs                  ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pALockHardwareLEDs)) & PM_pALockHardwareLEDsMask))
// Ausgang 1 sendet
#define ParamPM_pAOutput1Filter                     (PT_OutputFilterPM)((knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1Filter)) & PM_pAOutput1FilterMask) >> PM_pAOutput1FilterShift)
// Ausgang 2 sendet
#define ParamPM_pAOutput2Filter                     (PT_OutputFilterPM)(knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2Filter)) & PM_pAOutput2FilterMask)
// Manueller Modus ist präsenzabhängig?
#define ParamPM_pAManualWithPresence                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pAManualWithPresence)) & PM_pAManualWithPresenceMask))
// Erst nach Kurzzeitpräsenz schalten(z.B. Durchgangsraum)
#define ParamPM_pAPresenceShortNoSwitch             ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pAPresenceShortNoSwitch)) & PM_pAPresenceShortNoSwitchMask))
// Kurzzeitpräsenz wird ermittelt anhand vom
#define ParamPM_pAPresenceShortCalculation          ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pAPresenceShortCalculation)) & PM_pAPresenceShortCalculationMask))
// Funktion der Tagesphase
#define ParamPM_pADayPhaseFunction                  ((knx.paramByte(PM_ParamCalcIndex(PM_pADayPhaseFunction)) & PM_pADayPhaseFunctionMask) >> PM_pADayPhaseFunctionShift)
// Manuelles Schalten verhindertAusschalten über Helligkeit
#define ParamPM_pABrightnessSuppress                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pABrightnessSuppress)) & PM_pABrightnessSuppressMask))
// Nachlaufzeit
#define ParamPM_pAPresenceDelayBase                 ((knx.paramByte(PM_ParamCalcIndex(PM_pAPresenceDelayBase)) & PM_pAPresenceDelayBaseMask) >> PM_pAPresenceDelayBaseShift)
// Nachlaufzeit
#define ParamPM_pAPresenceDelayTime                 (knx.paramWord(PM_ParamCalcIndex(PM_pAPresenceDelayTime)) & PM_pAPresenceDelayTimeMask)
// Nachlaufzeit (in Millisekunden)
#define ParamPM_pAPresenceDelayTimeMS               (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pAPresenceDelayTime))))
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pAPresenceShortDurationBase         ((knx.paramByte(PM_ParamCalcIndex(PM_pAPresenceShortDurationBase)) & PM_pAPresenceShortDurationBaseMask) >> PM_pAPresenceShortDurationBaseShift)
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pAPresenceShortDurationTime         (knx.paramWord(PM_ParamCalcIndex(PM_pAPresenceShortDurationTime)) & PM_pAPresenceShortDurationTimeMask)
// Dauer-der-kurzen-Anwesenheit (in Millisekunden)
#define ParamPM_pAPresenceShortDurationTimeMS       (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pAPresenceShortDurationTime))))
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pAPresenceShortDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pAPresenceShortDelayBase)) & PM_pAPresenceShortDelayBaseMask) >> PM_pAPresenceShortDelayBaseShift)
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pAPresenceShortDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pAPresenceShortDelayTime)) & PM_pAPresenceShortDelayTimeMask)
// Nachlaufzeit-bei-kurzer-Anwesenheit (in Millisekunden)
#define ParamPM_pAPresenceShortDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pAPresenceShortDelayTime))))
// Ausschalten-verzoegern-um
#define ParamPM_pABrightnessOffDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pABrightnessOffDelayBase)) & PM_pABrightnessOffDelayBaseMask) >> PM_pABrightnessOffDelayBaseShift)
// Ausschalten-verzoegern-um
#define ParamPM_pABrightnessOffDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pABrightnessOffDelayTime)) & PM_pABrightnessOffDelayTimeMask)
// Ausschalten-verzoegern-um (in Millisekunden)
#define ParamPM_pABrightnessOffDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pABrightnessOffDelayTime))))
// Manuellen-Modus-beenden-nach
#define ParamPM_pAManualFallbackDelayBase           ((knx.paramByte(PM_ParamCalcIndex(PM_pAManualFallbackDelayBase)) & PM_pAManualFallbackDelayBaseMask) >> PM_pAManualFallbackDelayBaseShift)
// Manuellen-Modus-beenden-nach
#define ParamPM_pAManualFallbackDelayTime           (knx.paramWord(PM_ParamCalcIndex(PM_pAManualFallbackDelayTime)) & PM_pAManualFallbackDelayTimeMask)
// Manuellen-Modus-beenden-nach (in Millisekunden)
#define ParamPM_pAManualFallbackDelayTimeMS         (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pAManualFallbackDelayTime))))
// Einschalten: Unterhalb welcher Helligkeit
#define ParamPM_pABrightnessOn                      (knx.paramWord(PM_ParamCalcIndex(PM_pABrightnessOn)))
// Ausschalten: Wie viel heller darf es werden
#define ParamPM_pABrightnessDelta                   (knx.paramWord(PM_ParamCalcIndex(PM_pABrightnessDelta)))
// Wert für EIN
#define ParamPM_pAOutput1On                         (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1On)))
// Wert für EIN
#define ParamPM_pAOutput1OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1OnValue)))
// Wert für EIN
#define ParamPM_pAOutput1OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1OnScene)))
// Wert für EIN
#define ParamPM_pAOutput1OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1OnDim)))
// Wert für AUS
#define ParamPM_pAOutput1Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1Off)))
// Wert für AUS
#define ParamPM_pAOutput1OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1OffValue)))
// Wert für AUS
#define ParamPM_pAOutput1OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1OffScene)))
// Wert für AUS
#define ParamPM_pAOutput1OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput1OffDim)))
// Wert für EIN
#define ParamPM_pAOutput2On                         (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2On)))
// Wert für EIN
#define ParamPM_pAOutput2OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2OnValue)))
// Wert für EIN
#define ParamPM_pAOutput2OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2OnScene)))
// Wert für EIN
#define ParamPM_pAOutput2OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2OnDim)))
// Wert für AUS
#define ParamPM_pAOutput2Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2Off)))
// Wert für AUS
#define ParamPM_pAOutput2OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2OffValue)))
// Wert für AUS
#define ParamPM_pAOutput2OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2OffScene)))
// Wert für AUS
#define ParamPM_pAOutput2OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pAOutput2OffDim)))
// Ausschalten über Helligkeit
#define ParamPM_pBBrightnessAuto                    ((knx.paramByte(PM_ParamCalcIndex(PM_pBBrightnessAuto)) & PM_pBBrightnessAutoMask) >> PM_pBBrightnessAutoShift)
// Kurze Anwesenheit erkennen?
#define ParamPM_pBPresenceShort                     ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBPresenceShort)) & PM_pBPresenceShortMask))
// Diese Tagesphase sperrt Hardware-LEDs
#define ParamPM_pBLockHardwareLEDs                  ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBLockHardwareLEDs)) & PM_pBLockHardwareLEDsMask))
// Ausgang 1 sendet
#define ParamPM_pBOutput1Filter                     (PT_OutputFilterPM)((knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1Filter)) & PM_pBOutput1FilterMask) >> PM_pBOutput1FilterShift)
// Ausgang 2 sendet
#define ParamPM_pBOutput2Filter                     (PT_OutputFilterPM)(knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2Filter)) & PM_pBOutput2FilterMask)
// Manueller Modus ist präsenzabhängig?
#define ParamPM_pBManualWithPresence                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBManualWithPresence)) & PM_pBManualWithPresenceMask))
// Erst nach Kurzzeitpräsenz schalten(z.B. Durchgangsraum)
#define ParamPM_pBPresenceShortNoSwitch             ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBPresenceShortNoSwitch)) & PM_pBPresenceShortNoSwitchMask))
// Kurzzeitpräsenz wird ermittelt anhand vom
#define ParamPM_pBPresenceShortCalculation          ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBPresenceShortCalculation)) & PM_pBPresenceShortCalculationMask))
// Funktion der Tagesphase
#define ParamPM_pBDayPhaseFunction                  ((knx.paramByte(PM_ParamCalcIndex(PM_pBDayPhaseFunction)) & PM_pBDayPhaseFunctionMask) >> PM_pBDayPhaseFunctionShift)
// Manuelles Schalten verhindertAusschalten über Helligkeit
#define ParamPM_pBBrightnessSuppress                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pBBrightnessSuppress)) & PM_pBBrightnessSuppressMask))
// Nachlaufzeit
#define ParamPM_pBPresenceDelayBase                 ((knx.paramByte(PM_ParamCalcIndex(PM_pBPresenceDelayBase)) & PM_pBPresenceDelayBaseMask) >> PM_pBPresenceDelayBaseShift)
// Nachlaufzeit
#define ParamPM_pBPresenceDelayTime                 (knx.paramWord(PM_ParamCalcIndex(PM_pBPresenceDelayTime)) & PM_pBPresenceDelayTimeMask)
// Nachlaufzeit (in Millisekunden)
#define ParamPM_pBPresenceDelayTimeMS               (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pBPresenceDelayTime))))
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pBPresenceShortDurationBase         ((knx.paramByte(PM_ParamCalcIndex(PM_pBPresenceShortDurationBase)) & PM_pBPresenceShortDurationBaseMask) >> PM_pBPresenceShortDurationBaseShift)
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pBPresenceShortDurationTime         (knx.paramWord(PM_ParamCalcIndex(PM_pBPresenceShortDurationTime)) & PM_pBPresenceShortDurationTimeMask)
// Dauer-der-kurzen-Anwesenheit (in Millisekunden)
#define ParamPM_pBPresenceShortDurationTimeMS       (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pBPresenceShortDurationTime))))
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pBPresenceShortDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pBPresenceShortDelayBase)) & PM_pBPresenceShortDelayBaseMask) >> PM_pBPresenceShortDelayBaseShift)
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pBPresenceShortDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pBPresenceShortDelayTime)) & PM_pBPresenceShortDelayTimeMask)
// Nachlaufzeit-bei-kurzer-Anwesenheit (in Millisekunden)
#define ParamPM_pBPresenceShortDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pBPresenceShortDelayTime))))
// Ausschalten-verzoegern-um
#define ParamPM_pBBrightnessOffDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pBBrightnessOffDelayBase)) & PM_pBBrightnessOffDelayBaseMask) >> PM_pBBrightnessOffDelayBaseShift)
// Ausschalten-verzoegern-um
#define ParamPM_pBBrightnessOffDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pBBrightnessOffDelayTime)) & PM_pBBrightnessOffDelayTimeMask)
// Ausschalten-verzoegern-um (in Millisekunden)
#define ParamPM_pBBrightnessOffDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pBBrightnessOffDelayTime))))
// Manuellen-Modus-beenden-nach
#define ParamPM_pBManualFallbackDelayBase           ((knx.paramByte(PM_ParamCalcIndex(PM_pBManualFallbackDelayBase)) & PM_pBManualFallbackDelayBaseMask) >> PM_pBManualFallbackDelayBaseShift)
// Manuellen-Modus-beenden-nach
#define ParamPM_pBManualFallbackDelayTime           (knx.paramWord(PM_ParamCalcIndex(PM_pBManualFallbackDelayTime)) & PM_pBManualFallbackDelayTimeMask)
// Manuellen-Modus-beenden-nach (in Millisekunden)
#define ParamPM_pBManualFallbackDelayTimeMS         (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pBManualFallbackDelayTime))))
// Einschalten: Unterhalb welcher Helligkeit
#define ParamPM_pBBrightnessOn                      (knx.paramWord(PM_ParamCalcIndex(PM_pBBrightnessOn)))
// Ausschalten: Wie viel heller darf es werden
#define ParamPM_pBBrightnessDelta                   (knx.paramWord(PM_ParamCalcIndex(PM_pBBrightnessDelta)))
// Wert für EIN
#define ParamPM_pBOutput1On                         (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1On)))
// Wert für EIN
#define ParamPM_pBOutput1OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1OnValue)))
// Wert für EIN
#define ParamPM_pBOutput1OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1OnScene)))
// Wert für EIN
#define ParamPM_pBOutput1OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1OnDim)))
// Wert für AUS
#define ParamPM_pBOutput1Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1Off)))
// Wert für AUS
#define ParamPM_pBOutput1OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1OffValue)))
// Wert für AUS
#define ParamPM_pBOutput1OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1OffScene)))
// Wert für AUS
#define ParamPM_pBOutput1OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput1OffDim)))
// Wert für EIN
#define ParamPM_pBOutput2On                         (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2On)))
// Wert für EIN
#define ParamPM_pBOutput2OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2OnValue)))
// Wert für EIN
#define ParamPM_pBOutput2OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2OnScene)))
// Wert für EIN
#define ParamPM_pBOutput2OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2OnDim)))
// Wert für AUS
#define ParamPM_pBOutput2Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2Off)))
// Wert für AUS
#define ParamPM_pBOutput2OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2OffValue)))
// Wert für AUS
#define ParamPM_pBOutput2OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2OffScene)))
// Wert für AUS
#define ParamPM_pBOutput2OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pBOutput2OffDim)))
// Ausschalten über Helligkeit
#define ParamPM_pCBrightnessAuto                    ((knx.paramByte(PM_ParamCalcIndex(PM_pCBrightnessAuto)) & PM_pCBrightnessAutoMask) >> PM_pCBrightnessAutoShift)
// Kurze Anwesenheit erkennen?
#define ParamPM_pCPresenceShort                     ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pCPresenceShort)) & PM_pCPresenceShortMask))
// Diese Tagesphase sperrt Hardware-LEDs
#define ParamPM_pCLockHardwareLEDs                  ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pCLockHardwareLEDs)) & PM_pCLockHardwareLEDsMask))
// Ausgang 1 sendet
#define ParamPM_pCOutput1Filter                     (PT_OutputFilterPM)((knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1Filter)) & PM_pCOutput1FilterMask) >> PM_pCOutput1FilterShift)
// Ausgang 2 sendet
#define ParamPM_pCOutput2Filter                     (PT_OutputFilterPM)(knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2Filter)) & PM_pCOutput2FilterMask)
// Manueller Modus ist präsenzabhängig?
#define ParamPM_pCManualWithPresence                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pCManualWithPresence)) & PM_pCManualWithPresenceMask))
// Erst nach Kurzzeitpräsenz schalten(z.B. Durchgangsraum)
#define ParamPM_pCPresenceShortNoSwitch             ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pCPresenceShortNoSwitch)) & PM_pCPresenceShortNoSwitchMask))
// Kurzzeitpräsenz wird ermittelt anhand vom
#define ParamPM_pCPresenceShortCalculation          ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pCPresenceShortCalculation)) & PM_pCPresenceShortCalculationMask))
// Funktion der Tagesphase
#define ParamPM_pCDayPhaseFunction                  ((knx.paramByte(PM_ParamCalcIndex(PM_pCDayPhaseFunction)) & PM_pCDayPhaseFunctionMask) >> PM_pCDayPhaseFunctionShift)
// Manuelles Schalten verhindertAusschalten über Helligkeit
#define ParamPM_pCBrightnessSuppress                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pCBrightnessSuppress)) & PM_pCBrightnessSuppressMask))
// Nachlaufzeit
#define ParamPM_pCPresenceDelayBase                 ((knx.paramByte(PM_ParamCalcIndex(PM_pCPresenceDelayBase)) & PM_pCPresenceDelayBaseMask) >> PM_pCPresenceDelayBaseShift)
// Nachlaufzeit
#define ParamPM_pCPresenceDelayTime                 (knx.paramWord(PM_ParamCalcIndex(PM_pCPresenceDelayTime)) & PM_pCPresenceDelayTimeMask)
// Nachlaufzeit (in Millisekunden)
#define ParamPM_pCPresenceDelayTimeMS               (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pCPresenceDelayTime))))
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pCPresenceShortDurationBase         ((knx.paramByte(PM_ParamCalcIndex(PM_pCPresenceShortDurationBase)) & PM_pCPresenceShortDurationBaseMask) >> PM_pCPresenceShortDurationBaseShift)
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pCPresenceShortDurationTime         (knx.paramWord(PM_ParamCalcIndex(PM_pCPresenceShortDurationTime)) & PM_pCPresenceShortDurationTimeMask)
// Dauer-der-kurzen-Anwesenheit (in Millisekunden)
#define ParamPM_pCPresenceShortDurationTimeMS       (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pCPresenceShortDurationTime))))
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pCPresenceShortDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pCPresenceShortDelayBase)) & PM_pCPresenceShortDelayBaseMask) >> PM_pCPresenceShortDelayBaseShift)
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pCPresenceShortDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pCPresenceShortDelayTime)) & PM_pCPresenceShortDelayTimeMask)
// Nachlaufzeit-bei-kurzer-Anwesenheit (in Millisekunden)
#define ParamPM_pCPresenceShortDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pCPresenceShortDelayTime))))
// Ausschalten-verzoegern-um
#define ParamPM_pCBrightnessOffDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pCBrightnessOffDelayBase)) & PM_pCBrightnessOffDelayBaseMask) >> PM_pCBrightnessOffDelayBaseShift)
// Ausschalten-verzoegern-um
#define ParamPM_pCBrightnessOffDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pCBrightnessOffDelayTime)) & PM_pCBrightnessOffDelayTimeMask)
// Ausschalten-verzoegern-um (in Millisekunden)
#define ParamPM_pCBrightnessOffDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pCBrightnessOffDelayTime))))
// Manuellen-Modus-beenden-nach
#define ParamPM_pCManualFallbackDelayBase           ((knx.paramByte(PM_ParamCalcIndex(PM_pCManualFallbackDelayBase)) & PM_pCManualFallbackDelayBaseMask) >> PM_pCManualFallbackDelayBaseShift)
// Manuellen-Modus-beenden-nach
#define ParamPM_pCManualFallbackDelayTime           (knx.paramWord(PM_ParamCalcIndex(PM_pCManualFallbackDelayTime)) & PM_pCManualFallbackDelayTimeMask)
// Manuellen-Modus-beenden-nach (in Millisekunden)
#define ParamPM_pCManualFallbackDelayTimeMS         (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pCManualFallbackDelayTime))))
// Einschalten: Unterhalb welcher Helligkeit
#define ParamPM_pCBrightnessOn                      (knx.paramWord(PM_ParamCalcIndex(PM_pCBrightnessOn)))
// Ausschalten: Wie viel heller darf es werden
#define ParamPM_pCBrightnessDelta                   (knx.paramWord(PM_ParamCalcIndex(PM_pCBrightnessDelta)))
// Wert für EIN
#define ParamPM_pCOutput1On                         (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1On)))
// Wert für EIN
#define ParamPM_pCOutput1OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1OnValue)))
// Wert für EIN
#define ParamPM_pCOutput1OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1OnScene)))
// Wert für EIN
#define ParamPM_pCOutput1OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1OnDim)))
// Wert für AUS
#define ParamPM_pCOutput1Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1Off)))
// Wert für AUS
#define ParamPM_pCOutput1OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1OffValue)))
// Wert für AUS
#define ParamPM_pCOutput1OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1OffScene)))
// Wert für AUS
#define ParamPM_pCOutput1OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput1OffDim)))
// Wert für EIN
#define ParamPM_pCOutput2On                         (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2On)))
// Wert für EIN
#define ParamPM_pCOutput2OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2OnValue)))
// Wert für EIN
#define ParamPM_pCOutput2OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2OnScene)))
// Wert für EIN
#define ParamPM_pCOutput2OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2OnDim)))
// Wert für AUS
#define ParamPM_pCOutput2Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2Off)))
// Wert für AUS
#define ParamPM_pCOutput2OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2OffValue)))
// Wert für AUS
#define ParamPM_pCOutput2OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2OffScene)))
// Wert für AUS
#define ParamPM_pCOutput2OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pCOutput2OffDim)))
// Ausschalten über Helligkeit
#define ParamPM_pDBrightnessAuto                    ((knx.paramByte(PM_ParamCalcIndex(PM_pDBrightnessAuto)) & PM_pDBrightnessAutoMask) >> PM_pDBrightnessAutoShift)
// Kurze Anwesenheit erkennen?
#define ParamPM_pDPresenceShort                     ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pDPresenceShort)) & PM_pDPresenceShortMask))
// Diese Tagesphase sperrt Hardware-LEDs
#define ParamPM_pDLockHardwareLEDs                  ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pDLockHardwareLEDs)) & PM_pDLockHardwareLEDsMask))
// Ausgang 1 sendet
#define ParamPM_pDOutput1Filter                     (PT_OutputFilterPM)((knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1Filter)) & PM_pDOutput1FilterMask) >> PM_pDOutput1FilterShift)
// Ausgang 2 sendet
#define ParamPM_pDOutput2Filter                     (PT_OutputFilterPM)(knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2Filter)) & PM_pDOutput2FilterMask)
// Manueller Modus ist präsenzabhängig?
#define ParamPM_pDManualWithPresence                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pDManualWithPresence)) & PM_pDManualWithPresenceMask))
// Erst nach Kurzzeitpräsenz schalten(z.B. Durchgangsraum)
#define ParamPM_pDPresenceShortNoSwitch             ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pDPresenceShortNoSwitch)) & PM_pDPresenceShortNoSwitchMask))
// Kurzzeitpräsenz wird ermittelt anhand vom
#define ParamPM_pDPresenceShortCalculation          ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pDPresenceShortCalculation)) & PM_pDPresenceShortCalculationMask))
// Funktion der Tagesphase
#define ParamPM_pDDayPhaseFunction                  ((knx.paramByte(PM_ParamCalcIndex(PM_pDDayPhaseFunction)) & PM_pDDayPhaseFunctionMask) >> PM_pDDayPhaseFunctionShift)
// Manuelles Schalten verhindertAusschalten über Helligkeit
#define ParamPM_pDBrightnessSuppress                ((bool)(knx.paramByte(PM_ParamCalcIndex(PM_pDBrightnessSuppress)) & PM_pDBrightnessSuppressMask))
// Nachlaufzeit
#define ParamPM_pDPresenceDelayBase                 ((knx.paramByte(PM_ParamCalcIndex(PM_pDPresenceDelayBase)) & PM_pDPresenceDelayBaseMask) >> PM_pDPresenceDelayBaseShift)
// Nachlaufzeit
#define ParamPM_pDPresenceDelayTime                 (knx.paramWord(PM_ParamCalcIndex(PM_pDPresenceDelayTime)) & PM_pDPresenceDelayTimeMask)
// Nachlaufzeit (in Millisekunden)
#define ParamPM_pDPresenceDelayTimeMS               (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pDPresenceDelayTime))))
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pDPresenceShortDurationBase         ((knx.paramByte(PM_ParamCalcIndex(PM_pDPresenceShortDurationBase)) & PM_pDPresenceShortDurationBaseMask) >> PM_pDPresenceShortDurationBaseShift)
// Dauer-der-kurzen-Anwesenheit
#define ParamPM_pDPresenceShortDurationTime         (knx.paramWord(PM_ParamCalcIndex(PM_pDPresenceShortDurationTime)) & PM_pDPresenceShortDurationTimeMask)
// Dauer-der-kurzen-Anwesenheit (in Millisekunden)
#define ParamPM_pDPresenceShortDurationTimeMS       (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pDPresenceShortDurationTime))))
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pDPresenceShortDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pDPresenceShortDelayBase)) & PM_pDPresenceShortDelayBaseMask) >> PM_pDPresenceShortDelayBaseShift)
// Nachlaufzeit-bei-kurzer-Anwesenheit
#define ParamPM_pDPresenceShortDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pDPresenceShortDelayTime)) & PM_pDPresenceShortDelayTimeMask)
// Nachlaufzeit-bei-kurzer-Anwesenheit (in Millisekunden)
#define ParamPM_pDPresenceShortDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pDPresenceShortDelayTime))))
// Ausschalten-verzoegern-um
#define ParamPM_pDBrightnessOffDelayBase            ((knx.paramByte(PM_ParamCalcIndex(PM_pDBrightnessOffDelayBase)) & PM_pDBrightnessOffDelayBaseMask) >> PM_pDBrightnessOffDelayBaseShift)
// Ausschalten-verzoegern-um
#define ParamPM_pDBrightnessOffDelayTime            (knx.paramWord(PM_ParamCalcIndex(PM_pDBrightnessOffDelayTime)) & PM_pDBrightnessOffDelayTimeMask)
// Ausschalten-verzoegern-um (in Millisekunden)
#define ParamPM_pDBrightnessOffDelayTimeMS          (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pDBrightnessOffDelayTime))))
// Manuellen-Modus-beenden-nach
#define ParamPM_pDManualFallbackDelayBase           ((knx.paramByte(PM_ParamCalcIndex(PM_pDManualFallbackDelayBase)) & PM_pDManualFallbackDelayBaseMask) >> PM_pDManualFallbackDelayBaseShift)
// Manuellen-Modus-beenden-nach
#define ParamPM_pDManualFallbackDelayTime           (knx.paramWord(PM_ParamCalcIndex(PM_pDManualFallbackDelayTime)) & PM_pDManualFallbackDelayTimeMask)
// Manuellen-Modus-beenden-nach (in Millisekunden)
#define ParamPM_pDManualFallbackDelayTimeMS         (paramDelay(knx.paramWord(PM_ParamCalcIndex(PM_pDManualFallbackDelayTime))))
// Einschalten: Unterhalb welcher Helligkeit
#define ParamPM_pDBrightnessOn                      (knx.paramWord(PM_ParamCalcIndex(PM_pDBrightnessOn)))
// Ausschalten: Wie viel heller darf es werden
#define ParamPM_pDBrightnessDelta                   (knx.paramWord(PM_ParamCalcIndex(PM_pDBrightnessDelta)))
// Wert für EIN
#define ParamPM_pDOutput1On                         (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1On)))
// Wert für EIN
#define ParamPM_pDOutput1OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1OnValue)))
// Wert für EIN
#define ParamPM_pDOutput1OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1OnScene)))
// Wert für EIN
#define ParamPM_pDOutput1OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1OnDim)))
// Wert für AUS
#define ParamPM_pDOutput1Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1Off)))
// Wert für AUS
#define ParamPM_pDOutput1OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1OffValue)))
// Wert für AUS
#define ParamPM_pDOutput1OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1OffScene)))
// Wert für AUS
#define ParamPM_pDOutput1OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput1OffDim)))
// Wert für EIN
#define ParamPM_pDOutput2On                         (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2On)))
// Wert für EIN
#define ParamPM_pDOutput2OnValue                    (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2OnValue)))
// Wert für EIN
#define ParamPM_pDOutput2OnScene                    (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2OnScene)))
// Wert für EIN
#define ParamPM_pDOutput2OnDim                      (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2OnDim)))
// Wert für AUS
#define ParamPM_pDOutput2Off                        (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2Off)))
// Wert für AUS
#define ParamPM_pDOutput2OffValue                   (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2OffValue)))
// Wert für AUS
#define ParamPM_pDOutput2OffScene                   (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2OffScene)))
// Wert für AUS
#define ParamPM_pDOutput2OffDim                     (knx.paramByte(PM_ParamCalcIndex(PM_pDOutput2OffDim)))

// deprecated
#define PM_KoOffset 120

// Communication objects per channel (multiple occurrence)
#define PM_KoBlockOffset 120
#define PM_KoBlockSize 20

#define PM_KoCalcNumber(index) (index + PM_KoBlockOffset + _channelIndex * PM_KoBlockSize)
#define PM_KoCalcIndex(number) ((number >= PM_KoCalcNumber(0) && number < PM_KoCalcNumber(PM_KoBlockSize)) ? (number - PM_KoBlockOffset) % PM_KoBlockSize : -1)
#define PM_KoCalcChannel(number) ((number >= PM_KoBlockOffset && number < PM_KoBlockOffset + PM_ChannelCount * PM_KoBlockSize) ? (number - PM_KoBlockOffset) / PM_KoBlockSize : -1)

#define PM_KoKOpLux 0
#define PM_KoKOpPresence1 1
#define PM_KoKOpPresence2 2
#define PM_KoKOpSetAuto 3
#define PM_KoKOpSetManual 4
#define PM_KoKOpAktorState 5
#define PM_KoKOpLock 6
#define PM_KoKOpReset 7
#define PM_KoKOpDayPhase 8
#define PM_KoKOpLuxOn 9
#define PM_KoKOpLuxOff 10
#define PM_KoKOpPresenceDelay 11
#define PM_KoKOpScene 12
#define PM_KoKOpOutput 13
#define PM_KoKOpOutput2 14
#define PM_KoKOpIsManual 15
#define PM_KoKOpChangeDimRel 16
#define PM_KoKOpChangeDimAbs 17
#define PM_KoKOpChangeSwitch 18
#define PM_KoKOpResetExternalPM 19

// Helligkeit extern
#define KoPM_KOpLux                              (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpLux)))
// Präsenz
#define KoPM_KOpPresence1                        (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpPresence1)))
// Bewegung
#define KoPM_KOpPresence2                        (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpPresence2)))
// Automatik übersteuern
#define KoPM_KOpSetAuto                          (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpSetAuto)))
// Manuell übersteuern
#define KoPM_KOpSetManual                        (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpSetManual)))
// Aktorstatus
#define KoPM_KOpAktorState                       (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpAktorState)))
// Zwangsführung
#define KoPM_KOpLock                             (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpLock)))
// Reset
#define KoPM_KOpReset                            (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpReset)))
// Tagesphase
#define KoPM_KOpDayPhase                         (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpDayPhase)))
// Einschalt-Helligkeitsschwelle
#define KoPM_KOpLuxOn                            (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpLuxOn)))
// Ausschalt-Helligkeitsschwelle
#define KoPM_KOpLuxOff                           (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpLuxOff)))
// Nachlaufzeit
#define KoPM_KOpPresenceDelay                    (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpPresenceDelay)))
// PM über Szene steuern
#define KoPM_KOpScene                            (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpScene)))
// Wert 1
#define KoPM_KOpOutput                           (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpOutput)))
// Wert 2
#define KoPM_KOpOutput2                          (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpOutput2)))
// Status Manuell(1)/Automatik(0)
#define KoPM_KOpIsManual                         (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpIsManual)))
// Änderung relativ dimmen
#define KoPM_KOpChangeDimRel                     (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpChangeDimRel)))
// Änderung absolut dimmen
#define KoPM_KOpChangeDimAbs                     (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpChangeDimAbs)))
// Änderung schalten
#define KoPM_KOpChangeSwitch                     (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpChangeSwitch)))
// Externen PM zurücksetzen
#define KoPM_KOpResetExternalPM                  (knx.getGroupObject(PM_KoCalcNumber(PM_KoKOpResetExternalPM)))

#define SHC_VisibleChannels                     3165      // uint8_t
#define SHC_HasTemperaturInput                  3166      // 1 Bit, Bit 7
#define     SHC_HasTemperaturInputMask 0x80
#define     SHC_HasTemperaturInputShift 7
#define SHC_HasTemperaturForecastInput          3166      // 1 Bit, Bit 6
#define     SHC_HasTemperaturForecastInputMask 0x40
#define     SHC_HasTemperaturForecastInputShift 6
#define SHC_HasBrightnessInput                  3166      // 1 Bit, Bit 5
#define     SHC_HasBrightnessInputMask 0x20
#define     SHC_HasBrightnessInputShift 5
#define SHC_HasUVIInput                         3166      // 1 Bit, Bit 4
#define     SHC_HasUVIInputMask 0x10
#define     SHC_HasUVIInputShift 4
#define SHC_HasRainInput                        3166      // 1 Bit, Bit 3
#define     SHC_HasRainInputMask 0x08
#define     SHC_HasRainInputShift 3
#define SHC_HasCloudsInput                      3166      // 1 Bit, Bit 2
#define     SHC_HasCloudsInputMask 0x04
#define     SHC_HasCloudsInputShift 2
#define SHC_ShadingActivation                   3167      // 8 Bits, Bit 7-0
#define SHC_TempWatchdog                        3168      // 4 Bits, Bit 7-4
#define     SHC_TempWatchdogMask 0xF0
#define     SHC_TempWatchdogShift 4
#define SHC_TempFallbackMode                    3168      // 4 Bits, Bit 3-0
#define     SHC_TempFallbackModeMask 0x0F
#define     SHC_TempFallbackModeShift 0
#define SHC_TempFallback                        3169      // uint8_t
#define SHC_TempForecastWatchdog                3170      // 4 Bits, Bit 7-4
#define     SHC_TempForecastWatchdogMask 0xF0
#define     SHC_TempForecastWatchdogShift 4
#define SHC_TempForecastFallbackMode            3170      // 4 Bits, Bit 3-0
#define     SHC_TempForecastFallbackModeMask 0x0F
#define     SHC_TempForecastFallbackModeShift 0
#define SHC_TempForecastFallback                3171      // uint8_t
#define SHC_BrightnessWatchdog                  3172      // 4 Bits, Bit 7-4
#define     SHC_BrightnessWatchdogMask 0xF0
#define     SHC_BrightnessWatchdogShift 4
#define SHC_BrightnessFallbackMode              3172      // 4 Bits, Bit 3-0
#define     SHC_BrightnessFallbackModeMask 0x0F
#define     SHC_BrightnessFallbackModeShift 0
#define SHC_BrightnessFallback                  3173      // uint8_t
#define SHC_UVIWatchdog                         3174      // 4 Bits, Bit 7-4
#define     SHC_UVIWatchdogMask 0xF0
#define     SHC_UVIWatchdogShift 4
#define SHC_UVIFallbackMode                     3174      // 4 Bits, Bit 3-0
#define     SHC_UVIFallbackModeMask 0x0F
#define     SHC_UVIFallbackModeShift 0
#define SHC_UVIFallback                         3175      // float (4 Byte)
#define SHC_RainWatchdog                        3179      // 4 Bits, Bit 7-4
#define     SHC_RainWatchdogMask 0xF0
#define     SHC_RainWatchdogShift 4
#define SHC_RainFallbackMode                    3179      // 4 Bits, Bit 3-0
#define     SHC_RainFallbackModeMask 0x0F
#define     SHC_RainFallbackModeShift 0
#define SHC_RainFallback                        3180      // 1 Bit, Bit 7
#define     SHC_RainFallbackMask 0x80
#define     SHC_RainFallbackShift 7
#define SHC_CloudsWatchdog                      3181      // 4 Bits, Bit 7-4
#define     SHC_CloudsWatchdogMask 0xF0
#define     SHC_CloudsWatchdogShift 4
#define SHC_CloudsFallbackMode                  3182      // 4 Bits, Bit 3-0
#define     SHC_CloudsFallbackModeMask 0x0F
#define     SHC_CloudsFallbackModeShift 0
#define SHC_CloudsFallback                      3183      // 7 Bits, Bit 7-1
#define     SHC_CloudsFallbackMask 0xFE
#define     SHC_CloudsFallbackShift 1
#define SHC_BrightnessSensorCount               3184      // 8 Bits, Bit 7-0
#define SHC_BrightnessAggregation               3185      // 8 Bits, Bit 7-0
#define SHC_BrightnessAzimuth1                  3186      // 16 Bits, Bit 15-0
#define SHC_BrightnessAzimuth2                  3188      // 16 Bits, Bit 15-0
#define SHC_BrightnessAzimuth3                  3190      // 16 Bits, Bit 15-0
#define SHC_BrightnessAzimuth4                  3192      // 16 Bits, Bit 15-0
#define SHC_BrightnessAzimuth5                  3194      // 16 Bits, Bit 15-0

// Verfügbare Kanäle
#define ParamSHC_VisibleChannels                     (knx.paramByte(SHC_VisibleChannels))
// Temperatur
#define ParamSHC_HasTemperaturInput                  ((bool)(knx.paramByte(SHC_HasTemperaturInput) & SHC_HasTemperaturInputMask))
// Temperatur Prognose
#define ParamSHC_HasTemperaturForecastInput          ((bool)(knx.paramByte(SHC_HasTemperaturForecastInput) & SHC_HasTemperaturForecastInputMask))
// Helligkeit
#define ParamSHC_HasBrightnessInput                  ((bool)(knx.paramByte(SHC_HasBrightnessInput) & SHC_HasBrightnessInputMask))
// UV-Index
#define ParamSHC_HasUVIInput                         ((bool)(knx.paramByte(SHC_HasUVIInput) & SHC_HasUVIInputMask))
// Regen
#define ParamSHC_HasRainInput                        ((bool)(knx.paramByte(SHC_HasRainInput) & SHC_HasRainInputMask))
// Wolkenbedeckung
#define ParamSHC_HasCloudsInput                      ((bool)(knx.paramByte(SHC_HasCloudsInput) & SHC_HasCloudsInputMask))
// Tägliche Aktivierung
#define ParamSHC_ShadingActivation                   (knx.paramByte(SHC_ShadingActivation))
// Ausfallsüberwachung
#define ParamSHC_TempWatchdog                        ((knx.paramByte(SHC_TempWatchdog) & SHC_TempWatchdogMask) >> SHC_TempWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_TempFallbackMode                    (knx.paramByte(SHC_TempFallbackMode) & SHC_TempFallbackModeMask)
// Wert
#define ParamSHC_TempFallback                        (knx.paramByte(SHC_TempFallback))
// Ausfallsüberwachung
#define ParamSHC_TempForecastWatchdog                ((knx.paramByte(SHC_TempForecastWatchdog) & SHC_TempForecastWatchdogMask) >> SHC_TempForecastWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_TempForecastFallbackMode            (knx.paramByte(SHC_TempForecastFallbackMode) & SHC_TempForecastFallbackModeMask)
// Wert
#define ParamSHC_TempForecastFallback                (knx.paramByte(SHC_TempForecastFallback))
// Ausfallsüberwachung
#define ParamSHC_BrightnessWatchdog                  ((knx.paramByte(SHC_BrightnessWatchdog) & SHC_BrightnessWatchdogMask) >> SHC_BrightnessWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_BrightnessFallbackMode              (knx.paramByte(SHC_BrightnessFallbackMode) & SHC_BrightnessFallbackModeMask)
// Wert
#define ParamSHC_BrightnessFallback                  (knx.paramByte(SHC_BrightnessFallback))
// Ausfallsüberwachung
#define ParamSHC_UVIWatchdog                         ((knx.paramByte(SHC_UVIWatchdog) & SHC_UVIWatchdogMask) >> SHC_UVIWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_UVIFallbackMode                     (knx.paramByte(SHC_UVIFallbackMode) & SHC_UVIFallbackModeMask)
// Wert
#define ParamSHC_UVIFallback                         (knx.paramFloat(SHC_UVIFallback, Float_Enc_IEEE754Single))
// Ausfallsüberwachung
#define ParamSHC_RainWatchdog                        ((knx.paramByte(SHC_RainWatchdog) & SHC_RainWatchdogMask) >> SHC_RainWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_RainFallbackMode                    (knx.paramByte(SHC_RainFallbackMode) & SHC_RainFallbackModeMask)
// Wert
#define ParamSHC_RainFallback                        ((bool)(knx.paramByte(SHC_RainFallback) & SHC_RainFallbackMask))
// Ausfallsüberwachung
#define ParamSHC_CloudsWatchdog                      ((knx.paramByte(SHC_CloudsWatchdog) & SHC_CloudsWatchdogMask) >> SHC_CloudsWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_CloudsFallbackMode                  (knx.paramByte(SHC_CloudsFallbackMode) & SHC_CloudsFallbackModeMask)
// Wert
#define ParamSHC_CloudsFallback                      ((knx.paramByte(SHC_CloudsFallback) & SHC_CloudsFallbackMask) >> SHC_CloudsFallbackShift)
// Helligkeitssensoren
#define ParamSHC_BrightnessSensorCount               (knx.paramByte(SHC_BrightnessSensorCount))
// Helligkeit Aggregation
#define ParamSHC_BrightnessAggregation               (knx.paramByte(SHC_BrightnessAggregation))
// Ausrichtung Sensor 1
#define ParamSHC_BrightnessAzimuth1                  (knx.paramWord(SHC_BrightnessAzimuth1))
// Ausrichtung Sensor 2
#define ParamSHC_BrightnessAzimuth2                  (knx.paramWord(SHC_BrightnessAzimuth2))
// Ausrichtung Sensor 3
#define ParamSHC_BrightnessAzimuth3                  (knx.paramWord(SHC_BrightnessAzimuth3))
// Ausrichtung Sensor 4
#define ParamSHC_BrightnessAzimuth4                  (knx.paramWord(SHC_BrightnessAzimuth4))
// Ausrichtung Sensor 5
#define ParamSHC_BrightnessAzimuth5                  (knx.paramWord(SHC_BrightnessAzimuth5))

#define SHC_KoShadingControlDailyActivation 440
#define SHC_KoShadingControlDailyActivationStatus 441
#define SHC_KoTempInput 442
#define SHC_KoTempForecastInput 443
#define SHC_KoBrightnessInput 444
#define SHC_KoUVIInput 445
#define SHC_KoRainInput 446
#define SHC_KoCloudsInput 447
#define SHC_KoMeasurementError 448
#define SHC_KoBrightnessInput2 449
#define SHC_KoBrightnessInput3 450
#define SHC_KoBrightnessInput4 451
#define SHC_KoBrightnessInput5 452

// Jalousiensteuerung: Beschattung täglich aktivieren
#define KoSHC_ShadingControlDailyActivation       (knx.getGroupObject(SHC_KoShadingControlDailyActivation))
// Jalousiensteuerung: Beschattung täglich aktivieren Status
#define KoSHC_ShadingControlDailyActivationStatus (knx.getGroupObject(SHC_KoShadingControlDailyActivationStatus))
// Jalousiensteuerung: Temperatur
#define KoSHC_TempInput                           (knx.getGroupObject(SHC_KoTempInput))
// Jalousiensteuerung: Temperaturprognose
#define KoSHC_TempForecastInput                   (knx.getGroupObject(SHC_KoTempForecastInput))
// Jalousiensteuerung: Helligkeit
#define KoSHC_BrightnessInput                     (knx.getGroupObject(SHC_KoBrightnessInput))
// Jalousiensteuerung: UV-Index
#define KoSHC_UVIInput                            (knx.getGroupObject(SHC_KoUVIInput))
// Jalousiensteuerung: Regen Ja/Nein
#define KoSHC_RainInput                           (knx.getGroupObject(SHC_KoRainInput))
// Jalousiensteuerung: Bewölkung
#define KoSHC_CloudsInput                         (knx.getGroupObject(SHC_KoCloudsInput))
// Jalousiensteuerung: Fehlender Messwert
#define KoSHC_MeasurementError                    (knx.getGroupObject(SHC_KoMeasurementError))
// Jalousiensteuerung: Helligkeit 2
#define KoSHC_BrightnessInput2                    (knx.getGroupObject(SHC_KoBrightnessInput2))
// Jalousiensteuerung: Helligkeit 3
#define KoSHC_BrightnessInput3                    (knx.getGroupObject(SHC_KoBrightnessInput3))
// Jalousiensteuerung: Helligkeit 4
#define KoSHC_BrightnessInput4                    (knx.getGroupObject(SHC_KoBrightnessInput4))
// Jalousiensteuerung: Helligkeit 5
#define KoSHC_BrightnessInput5                    (knx.getGroupObject(SHC_KoBrightnessInput5))

#define SHC_ChannelCount 3

// Parameter per channel
#define SHC_ParamBlockOffset 3196
#define SHC_ParamBlockSize 127
#define SHC_ParamCalcIndex(index) (index + SHC_ParamBlockOffset + _channelIndex * SHC_ParamBlockSize)

#define SHC_CType                                0      // 8 Bits, Bit 7-0
#define SHC_CDeactivated                         1      // 1 Bit, Bit 7
#define     SHC_CDeactivatedMask 0x80
#define     SHC_CDeactivatedShift 7
#define SHC_CIgnoreFirstManualCommandIfShadingActiv  1      // 1 Bit, Bit 6
#define     SHC_CIgnoreFirstManualCommandIfShadingActivMask 0x40
#define     SHC_CIgnoreFirstManualCommandIfShadingActivShift 6
#define SHC_CNight                               1      // 1 Bit, Bit 5
#define     SHC_CNightMask 0x20
#define     SHC_CNightShift 5
#define SHC_CRoomTemp                            1      // 1 Bit, Bit 4
#define     SHC_CRoomTempMask 0x10
#define     SHC_CRoomTempShift 4
#define SHC_CNightWindowOpenAllowed              1      // 1 Bit, Bit 3
#define     SHC_CNightWindowOpenAllowedMask 0x08
#define     SHC_CNightWindowOpenAllowedShift 3
#define SHC_CManualIgnoreChannelLock             1      // 1 Bit, Bit 2
#define     SHC_CManualIgnoreChannelLockMask 0x04
#define     SHC_CManualIgnoreChannelLockShift 2
#define SHC_CNightWindowTiltAllowed              1      // 1 Bit, Bit 1
#define     SHC_CNightWindowTiltAllowedMask 0x02
#define     SHC_CNightWindowTiltAllowedShift 1
#define SHC_CBrightnessAzimuthEnabled            1      // 1 Bit, Bit 0
#define     SHC_CBrightnessAzimuthEnabledMask 0x01
#define     SHC_CBrightnessAzimuthEnabledShift 0
#define SHC_CWindowTiltWaitTime                  2      // 6 Bits, Bit 7-2
#define     SHC_CWindowTiltWaitTimeMask 0xFC
#define     SHC_CWindowTiltWaitTimeShift 2
#define SHC_CWindowTiltHandling                  2      // 2 Bits, Bit 1-0
#define     SHC_CWindowTiltHandlingMask 0x03
#define     SHC_CWindowTiltHandlingShift 0
#define SHC_CNightStartBehavior                  3      // 4 Bits, Bit 7-4
#define     SHC_CNightStartBehaviorMask 0xF0
#define     SHC_CNightStartBehaviorShift 4
#define SHC_CWindowOrientation                   3      // 3 Bits, Bit 3-1
#define     SHC_CWindowOrientationMask 0x0E
#define     SHC_CWindowOrientationShift 1
#define SHC_CNightFromTime                       4      // 16 Bits, Bit 15-0
#define SHC_CNightSunSet                         6      // 4 Bits, Bit 7-4
#define     SHC_CNightSunSetMask 0xF0
#define     SHC_CNightSunSetShift 4
#define SHC_CNightSunSetElevationOffset          7      // uint8_t
#define SHC_CNightEndBehavior                    8      // 4 Bits, Bit 7-4
#define     SHC_CNightEndBehaviorMask 0xF0
#define     SHC_CNightEndBehaviorShift 4
#define SHC_CNightToTime                         9      // 16 Bits, Bit 15-0
#define SHC_CNightSunRise                       11      // 4 Bits, Bit 7-4
#define     SHC_CNightSunRiseMask 0xF0
#define     SHC_CNightSunRiseShift 4
#define SHC_CNightSunRiseElevationOffset        12      // uint8_t
#define SHC_CHeatingInput                       13      // 2 Bits, Bit 7-6
#define     SHC_CHeatingInputMask 0xC0
#define     SHC_CHeatingInputShift 6
#define SHC_CManualUpDownType                   14      // 2 Bits, Bit 7-6
#define     SHC_CManualUpDownTypeMask 0xC0
#define     SHC_CManualUpDownTypeShift 6
#define SHC_CManualShadingWaitTime              15      // 8 Bits, Bit 7-0
#define SHC_CAfterShading                       16      // 8 Bits, Bit 7-0
#define SHC_CAfterShadingJalousie               16      // 8 Bits, Bit 7-0
#define SHC_CNightStartPositionEnabled          17      // 1 Bit, Bit 7
#define     SHC_CNightStartPositionEnabledMask 0x80
#define     SHC_CNightStartPositionEnabledShift 7
#define SHC_CNightStartPosition                 17      // 7 Bits, Bit 6-0
#define     SHC_CNightStartPositionMask 0x7F
#define     SHC_CNightStartPositionShift 0
#define SHC_CNightStartSlatPosition             18      // 7 Bits, Bit 6-0
#define     SHC_CNightStartSlatPositionMask 0x7F
#define     SHC_CNightStartSlatPositionShift 0
#define SHC_CNightStopPositionEnabled           19      // 1 Bit, Bit 7
#define     SHC_CNightStopPositionEnabledMask 0x80
#define     SHC_CNightStopPositionEnabledShift 7
#define SHC_CNightStopPosition                  19      // 7 Bits, Bit 6-0
#define     SHC_CNightStopPositionMask 0x7F
#define     SHC_CNightStopPositionShift 0
#define SHC_CNightStopSlatPosition              20      // 7 Bits, Bit 6-0
#define     SHC_CNightStopSlatPositionMask 0x7F
#define     SHC_CNightStopSlatPositionShift 0
#define SHC_CWindowOpenCount                    21      // 4 Bits, Bit 7-4
#define     SHC_CWindowOpenCountMask 0xF0
#define     SHC_CWindowOpenCountShift 4
#define SHC_CShadingCount                       21      // 4 Bits, Bit 3-0
#define     SHC_CShadingCountMask 0x0F
#define     SHC_CShadingCountShift 0
#define SHC_CHeatingWatchdog                    22      // 4 Bits, Bit 7-4
#define     SHC_CHeatingWatchdogMask 0xF0
#define     SHC_CHeatingWatchdogShift 4
#define SHC_CHeatingWatchdogBehavior            23      // 4 Bits, Bit 3-0
#define     SHC_CHeatingWatchdogBehaviorMask 0x0F
#define     SHC_CHeatingWatchdogBehaviorShift 0
#define SHC_CHeadingFallbackPercent             24      // 7 Bits, Bit 7-1
#define     SHC_CHeadingFallbackPercentMask 0xFE
#define     SHC_CHeadingFallbackPercentShift 1
#define SHC_CHeadingFallback                    24      // 1 Bit, Bit 7
#define     SHC_CHeadingFallbackMask 0x80
#define     SHC_CHeadingFallbackShift 7
#define SHC_CRoomTempWatchdog                   25      // 4 Bits, Bit 7-4
#define     SHC_CRoomTempWatchdogMask 0xF0
#define     SHC_CRoomTempWatchdogShift 4
#define SHC_CRoomTempWatchdogBehavior           26      // 4 Bits, Bit 3-0
#define     SHC_CRoomTempWatchdogBehaviorMask 0x0F
#define     SHC_CRoomTempWatchdogBehaviorShift 0
#define SHC_CRoomTempFallback                   27      // uint8_t
#define SHC_CShortKeyPressUpIfOpen              28      // 4 Bits, Bit 7-4
#define     SHC_CShortKeyPressUpIfOpenMask 0xF0
#define     SHC_CShortKeyPressUpIfOpenShift 4
#define SHC_CLongKeyPressUpIfOpen               28      // 4 Bits, Bit 3-0
#define     SHC_CLongKeyPressUpIfOpenMask 0x0F
#define     SHC_CLongKeyPressUpIfOpenShift 0
#define SHC_CManualWaitTime                     29      // 8 Bits, Bit 7-0
#define SHC_CShortKeyPressUpIfClosed            30      // 4 Bits, Bit 7-4
#define     SHC_CShortKeyPressUpIfClosedMask 0xF0
#define     SHC_CShortKeyPressUpIfClosedShift 4
#define SHC_CLongKeyPressUpIfClosed             30      // 4 Bits, Bit 3-0
#define     SHC_CLongKeyPressUpIfClosedMask 0x0F
#define     SHC_CLongKeyPressUpIfClosedShift 0
#define SHC_CShadingEndPositionEnabled          31      // 1 Bit, Bit 7
#define     SHC_CShadingEndPositionEnabledMask 0x80
#define     SHC_CShadingEndPositionEnabledShift 7
#define SHC_CShadingEndPosition                 31      // 7 Bits, Bit 6-0
#define     SHC_CShadingEndPositionMask 0x7F
#define     SHC_CShadingEndPositionShift 0
#define SHC_CShadingEndSlatPositionEnabled      32      // 1 Bit, Bit 7
#define     SHC_CShadingEndSlatPositionEnabledMask 0x80
#define     SHC_CShadingEndSlatPositionEnabledShift 7
#define SHC_CShadingEndSlatPosition             32      // 7 Bits, Bit 6-0
#define     SHC_CShadingEndSlatPositionMask 0x7F
#define     SHC_CShadingEndSlatPositionShift 0
#define SHC_CWindowOpenPositionControl1         33      // 4 Bits, Bit 7-4
#define     SHC_CWindowOpenPositionControl1Mask 0xF0
#define     SHC_CWindowOpenPositionControl1Shift 4
#define SHC_CWindowOpenSlatPositionControl1     33      // 4 Bits, Bit 3-0
#define     SHC_CWindowOpenSlatPositionControl1Mask 0x0F
#define     SHC_CWindowOpenSlatPositionControl1Shift 0
#define SHC_CWindowOpenPosition1                34      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenPosition1Mask 0xFE
#define     SHC_CWindowOpenPosition1Shift 1
#define SHC_CWindowOpenSlatPosition1            35      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenSlatPosition1Mask 0xFE
#define     SHC_CWindowOpenSlatPosition1Shift 1
#define SHC_CWindowOpenLockOut1                 36      // 4 Bits, Bit 7-4
#define     SHC_CWindowOpenLockOut1Mask 0xF0
#define     SHC_CWindowOpenLockOut1Shift 4
#define SHC_CWindowOpenContactInvert1           36      // 1 Bit, Bit 3
#define     SHC_CWindowOpenContactInvert1Mask 0x08
#define     SHC_CWindowOpenContactInvert1Shift 3
#define SHC_CWindowOpenNight1                   36      // 1 Bit, Bit 2
#define     SHC_CWindowOpenNight1Mask 0x04
#define     SHC_CWindowOpenNight1Shift 2
#define SHC_CWindowOpenPositionControlN1        37      // 4 Bits, Bit 7-4
#define     SHC_CWindowOpenPositionControlN1Mask 0xF0
#define     SHC_CWindowOpenPositionControlN1Shift 4
#define SHC_CWindowOpenSlatPositionControlN1    37      // 4 Bits, Bit 3-0
#define     SHC_CWindowOpenSlatPositionControlN1Mask 0x0F
#define     SHC_CWindowOpenSlatPositionControlN1Shift 0
#define SHC_CWindowOpenPositionN1               38      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenPositionN1Mask 0xFE
#define     SHC_CWindowOpenPositionN1Shift 1
#define SHC_CWindowOpenSlatPositionN1           39      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenSlatPositionN1Mask 0xFE
#define     SHC_CWindowOpenSlatPositionN1Shift 1
#define SHC_CWindowOpenPositionControl2         40      // 4 Bits, Bit 7-4
#define     SHC_CWindowOpenPositionControl2Mask 0xF0
#define     SHC_CWindowOpenPositionControl2Shift 4
#define SHC_CWindowOpenSlatPositionControl2     40      // 4 Bits, Bit 3-0
#define     SHC_CWindowOpenSlatPositionControl2Mask 0x0F
#define     SHC_CWindowOpenSlatPositionControl2Shift 0
#define SHC_CWindowOpenPosition2                41      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenPosition2Mask 0xFE
#define     SHC_CWindowOpenPosition2Shift 1
#define SHC_CWindowOpenSlatPosition2            42      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenSlatPosition2Mask 0xFE
#define     SHC_CWindowOpenSlatPosition2Shift 1
#define SHC_CWindowOpenLockOut2                 43      // 4 Bits, Bit 7-4
#define     SHC_CWindowOpenLockOut2Mask 0xF0
#define     SHC_CWindowOpenLockOut2Shift 4
#define SHC_CWindowOpenContactInvert2           43      // 1 Bit, Bit 3
#define     SHC_CWindowOpenContactInvert2Mask 0x08
#define     SHC_CWindowOpenContactInvert2Shift 3
#define SHC_CWindowOpenNight2                   43      // 1 Bit, Bit 2
#define     SHC_CWindowOpenNight2Mask 0x04
#define     SHC_CWindowOpenNight2Shift 2
#define SHC_CWindowOpenPositionControlN2        44      // 4 Bits, Bit 7-4
#define     SHC_CWindowOpenPositionControlN2Mask 0xF0
#define     SHC_CWindowOpenPositionControlN2Shift 4
#define SHC_CWindowOpenSlatPositionControlN2    44      // 4 Bits, Bit 3-0
#define     SHC_CWindowOpenSlatPositionControlN2Mask 0x0F
#define     SHC_CWindowOpenSlatPositionControlN2Shift 0
#define SHC_CWindowOpenPositionN2               45      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenPositionN2Mask 0xFE
#define     SHC_CWindowOpenPositionN2Shift 1
#define SHC_CWindowOpenSlatPositionN2           46      // 7 Bits, Bit 7-1
#define     SHC_CWindowOpenSlatPositionN2Mask 0xFE
#define     SHC_CWindowOpenSlatPositionN2Shift 1
#define SHC_CShading1TempActive                 47      // 1 Bit, Bit 7
#define     SHC_CShading1TempActiveMask 0x80
#define     SHC_CShading1TempActiveShift 7
#define SHC_CShading1TempForecastActive         47      // 1 Bit, Bit 6
#define     SHC_CShading1TempForecastActiveMask 0x40
#define     SHC_CShading1TempForecastActiveShift 6
#define SHC_CShading1BrightnessActive           47      // 1 Bit, Bit 5
#define     SHC_CShading1BrightnessActiveMask 0x20
#define     SHC_CShading1BrightnessActiveShift 5
#define SHC_CShading1UVIActive                  47      // 1 Bit, Bit 4
#define     SHC_CShading1UVIActiveMask 0x10
#define     SHC_CShading1UVIActiveShift 4
#define SHC_CShading1RainActive                 47      // 1 Bit, Bit 3
#define     SHC_CShading1RainActiveMask 0x08
#define     SHC_CShading1RainActiveShift 3
#define SHC_CShading1SlatElevationDepending     47      // 2 Bits, Bit 2-1
#define     SHC_CShading1SlatElevationDependingMask 0x06
#define     SHC_CShading1SlatElevationDependingShift 1
#define SHC_CShading1WaitTimeStart              48      // uint16_t
#define SHC_CShading1WaitTimeEnd                50      // uint16_t
#define SHC_CShading1AzimutMin                  52      // uint16_t
#define SHC_CShading1AzimutMax                  54      // uint16_t
#define SHC_CShading1ElevationMin               56      // uint8_t
#define SHC_CShading1ElevationMax               57      // uint8_t
#define SHC_CShading1TempMin                    58      // uint8_t
#define SHC_CShading1TempForecastMin            59      // uint8_t
#define SHC_CShading1BrightnessMin              60      // uint8_t
#define SHC_CShading1BrightnessHyst             61      // uint8_t
#define SHC_CShading1UVIMin                     62      // float (4 Byte)
#define SHC_CShading1Clouds                     66      // 8 Bits, Bit 7-0
#define SHC_CShading1OnlyIfLessThan             67      // 7 Bits, Bit 7-1
#define     SHC_CShading1OnlyIfLessThanMask 0xFE
#define     SHC_CShading1OnlyIfLessThanShift 1
#define SHC_CShading1ShadingPosition            68      // 7 Bits, Bit 7-1
#define     SHC_CShading1ShadingPositionMask 0xFE
#define     SHC_CShading1ShadingPositionShift 1
#define SHC_CShading1SlatShadingPosition        69      // 7 Bits, Bit 7-1
#define     SHC_CShading1SlatShadingPositionMask 0xFE
#define     SHC_CShading1SlatShadingPositionShift 1
#define SHC_CShading1MinChangeForSlatAdaption   70      // 8 Bits, Bit 7-0
#define SHC_CShading1OffsetSlatPosition         71      // int8_t
#define SHC_CShading1BreakAzimutMin             72      // uint16_t
#define SHC_CShading1BreakAzimutMax             74      // uint16_t
#define SHC_CShading1BreakElevationMin          76      // uint8_t
#define SHC_CShading1BreakElevationMax          77      // uint8_t
#define SHC_CShading1RoomTemperaturActive       78      // 1 Bit, Bit 7
#define     SHC_CShading1RoomTemperaturActiveMask 0x80
#define     SHC_CShading1RoomTemperaturActiveShift 7
#define SHC_CShading1WindowOpenAllowed          78      // 1 Bit, Bit 6
#define     SHC_CShading1WindowOpenAllowedMask 0x40
#define     SHC_CShading1WindowOpenAllowedShift 6
#define SHC_CShading1DiagnoseBits               78      // 1 Bit, Bit 5
#define     SHC_CShading1DiagnoseBitsMask 0x20
#define     SHC_CShading1DiagnoseBitsShift 5
#define SHC_CShading1DiagnoseReason             78      // 1 Bit, Bit 4
#define     SHC_CShading1DiagnoseReasonMask 0x10
#define     SHC_CShading1DiagnoseReasonShift 4
#define SHC_CShading1WindowTiltAllowed          78      // 1 Bit, Bit 3
#define     SHC_CShading1WindowTiltAllowedMask 0x08
#define     SHC_CShading1WindowTiltAllowedShift 3
#define SHC_CShading1MaxHeatingValue            79      // uint8_t
#define SHC_CShading1RoomTemperaturMinimum      80      // float (4 Byte)
#define SHC_CShading1HeatingActive              84      // 4 Bits, Bit 7-4
#define     SHC_CShading1HeatingActiveMask 0xF0
#define     SHC_CShading1HeatingActiveShift 4
#define SHC_CShading1Break                      84      // 4 Bits, Bit 3-0
#define     SHC_CShading1BreakMask 0x0F
#define     SHC_CShading1BreakShift 0
#define SHC_CShading1SlatLowSunPosition         85      // 7 Bits, Bit 7-1
#define     SHC_CShading1SlatLowSunPositionMask 0xFE
#define     SHC_CShading1SlatLowSunPositionShift 1
#define SHC_CShading1SlatHighSunPosition        86      // 7 Bits, Bit 7-1
#define     SHC_CShading1SlatHighSunPositionMask 0xFE
#define     SHC_CShading1SlatHighSunPositionShift 1
#define SHC_CShading2TempActive                 87      // 1 Bit, Bit 7
#define     SHC_CShading2TempActiveMask 0x80
#define     SHC_CShading2TempActiveShift 7
#define SHC_CShading2TempForecastActive         87      // 1 Bit, Bit 6
#define     SHC_CShading2TempForecastActiveMask 0x40
#define     SHC_CShading2TempForecastActiveShift 6
#define SHC_CShading2BrightnessActive           87      // 1 Bit, Bit 5
#define     SHC_CShading2BrightnessActiveMask 0x20
#define     SHC_CShading2BrightnessActiveShift 5
#define SHC_CShading2UVIActive                  87      // 1 Bit, Bit 4
#define     SHC_CShading2UVIActiveMask 0x10
#define     SHC_CShading2UVIActiveShift 4
#define SHC_CShading2RainActive                 87      // 1 Bit, Bit 3
#define     SHC_CShading2RainActiveMask 0x08
#define     SHC_CShading2RainActiveShift 3
#define SHC_CShading2SlatElevationDepending     87      // 2 Bits, Bit 2-1
#define     SHC_CShading2SlatElevationDependingMask 0x06
#define     SHC_CShading2SlatElevationDependingShift 1
#define SHC_CShading2WaitTimeStart              88      // uint16_t
#define SHC_CShading2WaitTimeEnd                90      // uint16_t
#define SHC_CShading2AzimutMin                  92      // uint16_t
#define SHC_CShading2AzimutMax                  94      // uint16_t
#define SHC_CShading2ElevationMin               96      // uint8_t
#define SHC_CShading2ElevationMax               97      // uint8_t
#define SHC_CShading2TempMin                    98      // uint8_t
#define SHC_CShading2TempForecastMin            99      // uint8_t
#define SHC_CShading2BrightnessMin              100      // uint8_t
#define SHC_CShading2BrightnessHyst             101      // uint8_t
#define SHC_CShading2UVIMin                     102      // float (4 Byte)
#define SHC_CShading2Clouds                     106      // 8 Bits, Bit 7-0
#define SHC_CShading2OnlyIfLessThan             107      // 7 Bits, Bit 7-1
#define     SHC_CShading2OnlyIfLessThanMask 0xFE
#define     SHC_CShading2OnlyIfLessThanShift 1
#define SHC_CShading2ShadingPosition            108      // 7 Bits, Bit 7-1
#define     SHC_CShading2ShadingPositionMask 0xFE
#define     SHC_CShading2ShadingPositionShift 1
#define SHC_CShading2SlatShadingPosition        109      // 7 Bits, Bit 7-1
#define     SHC_CShading2SlatShadingPositionMask 0xFE
#define     SHC_CShading2SlatShadingPositionShift 1
#define SHC_CShading2MinChangeForSlatAdaption   110      // 8 Bits, Bit 7-0
#define SHC_CShading2OffsetSlatPosition         111      // int8_t
#define SHC_CShading2BreakAzimutMin             112      // uint16_t
#define SHC_CShading2BreakAzimutMax             114      // uint16_t
#define SHC_CShading2BreakElevationMin          116      // uint8_t
#define SHC_CShading2BreakElevationMax          117      // uint8_t
#define SHC_CShading2RoomTemperaturActive       118      // 1 Bit, Bit 7
#define     SHC_CShading2RoomTemperaturActiveMask 0x80
#define     SHC_CShading2RoomTemperaturActiveShift 7
#define SHC_CShading2WindowOpenAllowed          118      // 1 Bit, Bit 6
#define     SHC_CShading2WindowOpenAllowedMask 0x40
#define     SHC_CShading2WindowOpenAllowedShift 6
#define SHC_CShading2DiagnoseBits               118      // 1 Bit, Bit 5
#define     SHC_CShading2DiagnoseBitsMask 0x20
#define     SHC_CShading2DiagnoseBitsShift 5
#define SHC_CShading2DiagnoseReason             118      // 1 Bit, Bit 4
#define     SHC_CShading2DiagnoseReasonMask 0x10
#define     SHC_CShading2DiagnoseReasonShift 4
#define SHC_CShading2WindowTiltAllowed          118      // 1 Bit, Bit 3
#define     SHC_CShading2WindowTiltAllowedMask 0x08
#define     SHC_CShading2WindowTiltAllowedShift 3
#define SHC_CShading2MaxHeatingValue            119      // uint8_t
#define SHC_CShading2RoomTemperaturMinimum      120      // float (4 Byte)
#define SHC_CShading2HeatingActive              124      // 4 Bits, Bit 7-4
#define     SHC_CShading2HeatingActiveMask 0xF0
#define     SHC_CShading2HeatingActiveShift 4
#define SHC_CShading2Break                      124      // 4 Bits, Bit 3-0
#define     SHC_CShading2BreakMask 0x0F
#define     SHC_CShading2BreakShift 0
#define SHC_CShading2SlatLowSunPosition         125      // 7 Bits, Bit 7-1
#define     SHC_CShading2SlatLowSunPositionMask 0xFE
#define     SHC_CShading2SlatLowSunPositionShift 1
#define SHC_CShading2SlatHighSunPosition        126      // 7 Bits, Bit 7-1
#define     SHC_CShading2SlatHighSunPositionMask 0xFE
#define     SHC_CShading2SlatHighSunPositionShift 1

// Geräteart
#define ParamSHC_CType                               (knx.paramByte(SHC_ParamCalcIndex(SHC_CType)))
// Kanal deaktivieren (zu Testzwecken)
#define ParamSHC_CDeactivated                        ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CDeactivated)) & SHC_CDeactivatedMask))
// Erstes manuelles AUF ignorieren, wenn bei Beschattungstart geschlossen
#define ParamSHC_CIgnoreFirstManualCommandIfShadingActiv ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CIgnoreFirstManualCommandIfShadingActiv)) & SHC_CIgnoreFirstManualCommandIfShadingActivMask))
// Nachtmodus
#define ParamSHC_CNight                              ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CNight)) & SHC_CNightMask))
// Raumtemperatur
#define ParamSHC_CRoomTemp                           ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CRoomTemp)) & SHC_CRoomTempMask))
// 'Fenster offen' Modus erlaubt
#define ParamSHC_CNightWindowOpenAllowed             ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CNightWindowOpenAllowed)) & SHC_CNightWindowOpenAllowedMask))
// Handbedienung bei globaler Kanal-Sperre erlauben
#define ParamSHC_CManualIgnoreChannelLock            ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CManualIgnoreChannelLock)) & SHC_CManualIgnoreChannelLockMask))
// 'Fenster gekippt' Modus erlaubt
#define ParamSHC_CNightWindowTiltAllowed             ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CNightWindowTiltAllowed)) & SHC_CNightWindowTiltAllowedMask))
// Azimut auswerten
#define ParamSHC_CBrightnessAzimuthEnabled           ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CBrightnessAzimuthEnabled)) & SHC_CBrightnessAzimuthEnabledMask))
// Kontaktänderung auswerten nach
#define ParamSHC_CWindowTiltWaitTime                 ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowTiltWaitTime)) & SHC_CWindowTiltWaitTimeMask) >> SHC_CWindowTiltWaitTimeShift)
// Gekippt wenn
#define ParamSHC_CWindowTiltHandling                 (knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowTiltHandling)) & SHC_CWindowTiltHandlingMask)
// Auslöser
#define ParamSHC_CNightStartBehavior                 ((knx.paramByte(SHC_ParamCalcIndex(SHC_CNightStartBehavior)) & SHC_CNightStartBehaviorMask) >> SHC_CNightStartBehaviorShift)
// Fenster-/Behangausrichtung
#define ParamSHC_CWindowOrientation                  ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOrientation)) & SHC_CWindowOrientationMask) >> SHC_CWindowOrientationShift)
// Uhrzeit
#define ParamSHC_CNightFromTime                      (knx.paramWord(SHC_ParamCalcIndex(SHC_CNightFromTime)))
// Sonne
#define ParamSHC_CNightSunSet                        ((knx.paramByte(SHC_ParamCalcIndex(SHC_CNightSunSet)) & SHC_CNightSunSetMask) >> SHC_CNightSunSetShift)
// Höhenwinkel Offset
#define ParamSHC_CNightSunSetElevationOffset         (knx.paramByte(SHC_ParamCalcIndex(SHC_CNightSunSetElevationOffset)))
// Auslöser
#define ParamSHC_CNightEndBehavior                   ((knx.paramByte(SHC_ParamCalcIndex(SHC_CNightEndBehavior)) & SHC_CNightEndBehaviorMask) >> SHC_CNightEndBehaviorShift)
// Uhrzeit
#define ParamSHC_CNightToTime                        (knx.paramWord(SHC_ParamCalcIndex(SHC_CNightToTime)))
// Sonne
#define ParamSHC_CNightSunRise                       ((knx.paramByte(SHC_ParamCalcIndex(SHC_CNightSunRise)) & SHC_CNightSunRiseMask) >> SHC_CNightSunRiseShift)
// Höhenwinkel Offset
#define ParamSHC_CNightSunRiseElevationOffset        (knx.paramByte(SHC_ParamCalcIndex(SHC_CNightSunRiseElevationOffset)))
// Heizung
#define ParamSHC_CHeatingInput                       ((knx.paramByte(SHC_ParamCalcIndex(SHC_CHeatingInput)) & SHC_CHeatingInputMask) >> SHC_CHeatingInputShift)
// Handbetriebseinstellung
#define ParamSHC_CManualUpDownType                   ((knx.paramByte(SHC_ParamCalcIndex(SHC_CManualUpDownType)) & SHC_CManualUpDownTypeMask) >> SHC_CManualUpDownTypeShift)
// Beschattung nach Handbetrieb unterbrechen
#define ParamSHC_CManualShadingWaitTime              (knx.paramByte(SHC_ParamCalcIndex(SHC_CManualShadingWaitTime)))
// Nach Beschattung
#define ParamSHC_CAfterShading                       (knx.paramByte(SHC_ParamCalcIndex(SHC_CAfterShading)))
// Nach Beschattung
#define ParamSHC_CAfterShadingJalousie               (knx.paramByte(SHC_ParamCalcIndex(SHC_CAfterShadingJalousie)))
// Aktion
#define ParamSHC_CNightStartPositionEnabled          ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CNightStartPositionEnabled)) & SHC_CNightStartPositionEnabledMask))
// Position
#define ParamSHC_CNightStartPosition                 (knx.paramByte(SHC_ParamCalcIndex(SHC_CNightStartPosition)) & SHC_CNightStartPositionMask)
// Lamellenstellung
#define ParamSHC_CNightStartSlatPosition             (knx.paramByte(SHC_ParamCalcIndex(SHC_CNightStartSlatPosition)) & SHC_CNightStartSlatPositionMask)
// Aktion
#define ParamSHC_CNightStopPositionEnabled           ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CNightStopPositionEnabled)) & SHC_CNightStopPositionEnabledMask))
// Position
#define ParamSHC_CNightStopPosition                  (knx.paramByte(SHC_ParamCalcIndex(SHC_CNightStopPosition)) & SHC_CNightStopPositionMask)
// Lamellenstellung
#define ParamSHC_CNightStopSlatPosition              (knx.paramByte(SHC_ParamCalcIndex(SHC_CNightStopSlatPosition)) & SHC_CNightStopSlatPositionMask)
// Fenster offen
#define ParamSHC_CWindowOpenCount                    ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenCount)) & SHC_CWindowOpenCountMask) >> SHC_CWindowOpenCountShift)
// Beschattungsmodus Anzahl
#define ParamSHC_CShadingCount                       (knx.paramByte(SHC_ParamCalcIndex(SHC_CShadingCount)) & SHC_CShadingCountMask)
// Ausfallsüberwachung
#define ParamSHC_CHeatingWatchdog                    ((knx.paramByte(SHC_ParamCalcIndex(SHC_CHeatingWatchdog)) & SHC_CHeatingWatchdogMask) >> SHC_CHeatingWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_CHeatingWatchdogBehavior            (knx.paramByte(SHC_ParamCalcIndex(SHC_CHeatingWatchdogBehavior)) & SHC_CHeatingWatchdogBehaviorMask)
// Wert
#define ParamSHC_CHeadingFallbackPercent             ((knx.paramByte(SHC_ParamCalcIndex(SHC_CHeadingFallbackPercent)) & SHC_CHeadingFallbackPercentMask) >> SHC_CHeadingFallbackPercentShift)
// Wert
#define ParamSHC_CHeadingFallback                    ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CHeadingFallback)) & SHC_CHeadingFallbackMask))
// Ausfallsüberwachung
#define ParamSHC_CRoomTempWatchdog                   ((knx.paramByte(SHC_ParamCalcIndex(SHC_CRoomTempWatchdog)) & SHC_CRoomTempWatchdogMask) >> SHC_CRoomTempWatchdogShift)
// Verhalten bei Ausfall
#define ParamSHC_CRoomTempWatchdogBehavior           (knx.paramByte(SHC_ParamCalcIndex(SHC_CRoomTempWatchdogBehavior)) & SHC_CRoomTempWatchdogBehaviorMask)
// Wert
#define ParamSHC_CRoomTempFallback                   (knx.paramByte(SHC_ParamCalcIndex(SHC_CRoomTempFallback)))
// Kurzer Druck 'Nach oben'
#define ParamSHC_CShortKeyPressUpIfOpen              ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShortKeyPressUpIfOpen)) & SHC_CShortKeyPressUpIfOpenMask) >> SHC_CShortKeyPressUpIfOpenShift)
// Langer Druck 'Nach oben'
#define ParamSHC_CLongKeyPressUpIfOpen               (knx.paramByte(SHC_ParamCalcIndex(SHC_CLongKeyPressUpIfOpen)) & SHC_CLongKeyPressUpIfOpenMask)
// Sperrzeit für Automatiken nach Handbedienung
#define ParamSHC_CManualWaitTime                     (knx.paramByte(SHC_ParamCalcIndex(SHC_CManualWaitTime)))
// Kurzer Druck 'Nach unten'
#define ParamSHC_CShortKeyPressUpIfClosed            ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShortKeyPressUpIfClosed)) & SHC_CShortKeyPressUpIfClosedMask) >> SHC_CShortKeyPressUpIfClosedShift)
// Langer Druck 'Nach unten'
#define ParamSHC_CLongKeyPressUpIfClosed             (knx.paramByte(SHC_ParamCalcIndex(SHC_CLongKeyPressUpIfClosed)) & SHC_CLongKeyPressUpIfClosedMask)
// Position anfahren
#define ParamSHC_CShadingEndPositionEnabled          ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShadingEndPositionEnabled)) & SHC_CShadingEndPositionEnabledMask))
// Position
#define ParamSHC_CShadingEndPosition                 (knx.paramByte(SHC_ParamCalcIndex(SHC_CShadingEndPosition)) & SHC_CShadingEndPositionMask)
// Lamellenstellung anfahren
#define ParamSHC_CShadingEndSlatPositionEnabled      ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShadingEndSlatPositionEnabled)) & SHC_CShadingEndSlatPositionEnabledMask))
// Lamellenstellung
#define ParamSHC_CShadingEndSlatPosition             (knx.paramByte(SHC_ParamCalcIndex(SHC_CShadingEndSlatPosition)) & SHC_CShadingEndSlatPositionMask)
// Position anfahren
#define ParamSHC_CWindowOpenPositionControl1         ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPositionControl1)) & SHC_CWindowOpenPositionControl1Mask) >> SHC_CWindowOpenPositionControl1Shift)
// Lamellen öffnen
#define ParamSHC_CWindowOpenSlatPositionControl1     (knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPositionControl1)) & SHC_CWindowOpenSlatPositionControl1Mask)
// Position
#define ParamSHC_CWindowOpenPosition1                ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPosition1)) & SHC_CWindowOpenPosition1Mask) >> SHC_CWindowOpenPosition1Shift)
// Lamellenstellung
#define ParamSHC_CWindowOpenSlatPosition1            ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPosition1)) & SHC_CWindowOpenSlatPosition1Mask) >> SHC_CWindowOpenSlatPosition1Shift)
// Aussperrverhinderung
#define ParamSHC_CWindowOpenLockOut1                 ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenLockOut1)) & SHC_CWindowOpenLockOut1Mask) >> SHC_CWindowOpenLockOut1Shift)
// Objekt Kontakt
#define ParamSHC_CWindowOpenContactInvert1           ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenContactInvert1)) & SHC_CWindowOpenContactInvert1Mask))
// In der Nacht anders
#define ParamSHC_CWindowOpenNight1                   ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenNight1)) & SHC_CWindowOpenNight1Mask))
// Position anfahren
#define ParamSHC_CWindowOpenPositionControlN1        ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPositionControlN1)) & SHC_CWindowOpenPositionControlN1Mask) >> SHC_CWindowOpenPositionControlN1Shift)
// Lamellen öffnen
#define ParamSHC_CWindowOpenSlatPositionControlN1    (knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPositionControlN1)) & SHC_CWindowOpenSlatPositionControlN1Mask)
// Position
#define ParamSHC_CWindowOpenPositionN1               ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPositionN1)) & SHC_CWindowOpenPositionN1Mask) >> SHC_CWindowOpenPositionN1Shift)
// Lamellenstellung
#define ParamSHC_CWindowOpenSlatPositionN1           ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPositionN1)) & SHC_CWindowOpenSlatPositionN1Mask) >> SHC_CWindowOpenSlatPositionN1Shift)
// Position anfahren
#define ParamSHC_CWindowOpenPositionControl2         ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPositionControl2)) & SHC_CWindowOpenPositionControl2Mask) >> SHC_CWindowOpenPositionControl2Shift)
// Lamellen öffnen
#define ParamSHC_CWindowOpenSlatPositionControl2     (knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPositionControl2)) & SHC_CWindowOpenSlatPositionControl2Mask)
// Position
#define ParamSHC_CWindowOpenPosition2                ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPosition2)) & SHC_CWindowOpenPosition2Mask) >> SHC_CWindowOpenPosition2Shift)
// Lamellenstellung
#define ParamSHC_CWindowOpenSlatPosition2            ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPosition2)) & SHC_CWindowOpenSlatPosition2Mask) >> SHC_CWindowOpenSlatPosition2Shift)
// Aussperrverhinderung
#define ParamSHC_CWindowOpenLockOut2                 ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenLockOut2)) & SHC_CWindowOpenLockOut2Mask) >> SHC_CWindowOpenLockOut2Shift)
// Objekt Kontakt
#define ParamSHC_CWindowOpenContactInvert2           ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenContactInvert2)) & SHC_CWindowOpenContactInvert2Mask))
// In der Nacht anders
#define ParamSHC_CWindowOpenNight2                   ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenNight2)) & SHC_CWindowOpenNight2Mask))
// Position anfahren
#define ParamSHC_CWindowOpenPositionControlN2        ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPositionControlN2)) & SHC_CWindowOpenPositionControlN2Mask) >> SHC_CWindowOpenPositionControlN2Shift)
// Lamellen öffnen
#define ParamSHC_CWindowOpenSlatPositionControlN2    (knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPositionControlN2)) & SHC_CWindowOpenSlatPositionControlN2Mask)
// Position
#define ParamSHC_CWindowOpenPositionN2               ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenPositionN2)) & SHC_CWindowOpenPositionN2Mask) >> SHC_CWindowOpenPositionN2Shift)
// Lamellenstellung
#define ParamSHC_CWindowOpenSlatPositionN2           ((knx.paramByte(SHC_ParamCalcIndex(SHC_CWindowOpenSlatPositionN2)) & SHC_CWindowOpenSlatPositionN2Mask) >> SHC_CWindowOpenSlatPositionN2Shift)
// Temperaturgrenze
#define ParamSHC_CShading1TempActive                 ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1TempActive)) & SHC_CShading1TempActiveMask))
// Temperaturprognose
#define ParamSHC_CShading1TempForecastActive         ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1TempForecastActive)) & SHC_CShading1TempForecastActiveMask))
// Helligkeitslimit
#define ParamSHC_CShading1BrightnessActive           ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1BrightnessActive)) & SHC_CShading1BrightnessActiveMask))
// UV-Index
#define ParamSHC_CShading1UVIActive                  ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1UVIActive)) & SHC_CShading1UVIActiveMask))
// Bei Regen nicht beschatten
#define ParamSHC_CShading1RainActive                 ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1RainActive)) & SHC_CShading1RainActiveMask))
// Lamellenstellenung an Sonnenstand anpassen
#define ParamSHC_CShading1SlatElevationDepending     ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1SlatElevationDepending)) & SHC_CShading1SlatElevationDependingMask) >> SHC_CShading1SlatElevationDependingShift)
// Beschattungsstart
#define ParamSHC_CShading1WaitTimeStart              (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading1WaitTimeStart)))
// Beschattungsende
#define ParamSHC_CShading1WaitTimeEnd                (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading1WaitTimeEnd)))
// von
#define ParamSHC_CShading1AzimutMin                  (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading1AzimutMin)))
// bis
#define ParamSHC_CShading1AzimutMax                  (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading1AzimutMax)))
// von
#define ParamSHC_CShading1ElevationMin               (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1ElevationMin)))
// bis
#define ParamSHC_CShading1ElevationMax               (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1ElevationMax)))
// Mindesttemperatur
#define ParamSHC_CShading1TempMin                    (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1TempMin)))
// Mindestens prognostizierte Tageshöchsttemperatur
#define ParamSHC_CShading1TempForecastMin            (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1TempForecastMin)))
// Minimale Helligkeit
#define ParamSHC_CShading1BrightnessMin              (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1BrightnessMin)))
// Helligkeit Hysterese
#define ParamSHC_CShading1BrightnessHyst             (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1BrightnessHyst)))
// Minimaler UV-Index
#define ParamSHC_CShading1UVIMin                     (knx.paramFloat(SHC_ParamCalcIndex(SHC_CShading1UVIMin), Float_Enc_IEEE754Single))
// Maximale Bewölkung
#define ParamSHC_CShading1Clouds                     (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1Clouds)))
// Nur starten wenn aktuelle Position kleiner gleich
#define ParamSHC_CShading1OnlyIfLessThan             ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1OnlyIfLessThan)) & SHC_CShading1OnlyIfLessThanMask) >> SHC_CShading1OnlyIfLessThanShift)
// Beschattungsposition
#define ParamSHC_CShading1ShadingPosition            ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1ShadingPosition)) & SHC_CShading1ShadingPositionMask) >> SHC_CShading1ShadingPositionShift)
// Lamellenstellung
#define ParamSHC_CShading1SlatShadingPosition        ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1SlatShadingPosition)) & SHC_CShading1SlatShadingPositionMask) >> SHC_CShading1SlatShadingPositionShift)
// Mindeständerung Lamellennachführung
#define ParamSHC_CShading1MinChangeForSlatAdaption   (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1MinChangeForSlatAdaption)))
// Offset Lamellenstellung
#define ParamSHC_CShading1OffsetSlatPosition         ((int8_t)knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1OffsetSlatPosition)))
// von
#define ParamSHC_CShading1BreakAzimutMin             (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading1BreakAzimutMin)))
// bis
#define ParamSHC_CShading1BreakAzimutMax             (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading1BreakAzimutMax)))
// von
#define ParamSHC_CShading1BreakElevationMin          (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1BreakElevationMin)))
// bis
#define ParamSHC_CShading1BreakElevationMax          (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1BreakElevationMax)))
// Raumtemperatur
#define ParamSHC_CShading1RoomTemperaturActive       ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1RoomTemperaturActive)) & SHC_CShading1RoomTemperaturActiveMask))
// 'Fenster offen' Modus erlaubt
#define ParamSHC_CShading1WindowOpenAllowed          ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1WindowOpenAllowed)) & SHC_CShading1WindowOpenAllowedMask))
// 'Nicht erlaubt' Bits (Nur für Experten)
#define ParamSHC_CShading1DiagnoseBits               ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1DiagnoseBits)) & SHC_CShading1DiagnoseBitsMask))
// 'Nicht erlaubt' Grund
#define ParamSHC_CShading1DiagnoseReason             ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1DiagnoseReason)) & SHC_CShading1DiagnoseReasonMask))
// 'Fenster gekippt' Modus erlaubt
#define ParamSHC_CShading1WindowTiltAllowed          ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1WindowTiltAllowed)) & SHC_CShading1WindowTiltAllowedMask))
// Maximaler Heizungsstellwert
#define ParamSHC_CShading1MaxHeatingValue            (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1MaxHeatingValue)))
// Minimale Raumtemperatur
#define ParamSHC_CShading1RoomTemperaturMinimum      (knx.paramFloat(SHC_ParamCalcIndex(SHC_CShading1RoomTemperaturMinimum), Float_Enc_IEEE754Single))
// Heizung
#define ParamSHC_CShading1HeatingActive              ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1HeatingActive)) & SHC_CShading1HeatingActiveMask) >> SHC_CShading1HeatingActiveShift)
// Beschattungsunterbrechung
#define ParamSHC_CShading1Break                      (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1Break)) & SHC_CShading1BreakMask)
// Lamellenstellung bei min. Höhenwinkel
#define ParamSHC_CShading1SlatLowSunPosition         ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1SlatLowSunPosition)) & SHC_CShading1SlatLowSunPositionMask) >> SHC_CShading1SlatLowSunPositionShift)
// Lamellenstellung bei max. Höhenwinkel
#define ParamSHC_CShading1SlatHighSunPosition        ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading1SlatHighSunPosition)) & SHC_CShading1SlatHighSunPositionMask) >> SHC_CShading1SlatHighSunPositionShift)
// Temperaturgrenze
#define ParamSHC_CShading2TempActive                 ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2TempActive)) & SHC_CShading2TempActiveMask))
// Temperaturprognose
#define ParamSHC_CShading2TempForecastActive         ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2TempForecastActive)) & SHC_CShading2TempForecastActiveMask))
// Helligkeitslimit
#define ParamSHC_CShading2BrightnessActive           ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2BrightnessActive)) & SHC_CShading2BrightnessActiveMask))
// UV-Index
#define ParamSHC_CShading2UVIActive                  ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2UVIActive)) & SHC_CShading2UVIActiveMask))
// Bei Regen nicht beschatten
#define ParamSHC_CShading2RainActive                 ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2RainActive)) & SHC_CShading2RainActiveMask))
// Lamellenstellenung an Sonnenstand anpassen
#define ParamSHC_CShading2SlatElevationDepending     ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2SlatElevationDepending)) & SHC_CShading2SlatElevationDependingMask) >> SHC_CShading2SlatElevationDependingShift)
// Beschattungsstart
#define ParamSHC_CShading2WaitTimeStart              (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading2WaitTimeStart)))
// Beschattungsende
#define ParamSHC_CShading2WaitTimeEnd                (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading2WaitTimeEnd)))
// von
#define ParamSHC_CShading2AzimutMin                  (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading2AzimutMin)))
// bis
#define ParamSHC_CShading2AzimutMax                  (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading2AzimutMax)))
// von
#define ParamSHC_CShading2ElevationMin               (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2ElevationMin)))
// bis
#define ParamSHC_CShading2ElevationMax               (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2ElevationMax)))
// Mindesttemperatur
#define ParamSHC_CShading2TempMin                    (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2TempMin)))
// Mindestens prognostizierte Tageshöchsttemperatur
#define ParamSHC_CShading2TempForecastMin            (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2TempForecastMin)))
// Minimale Helligkeit
#define ParamSHC_CShading2BrightnessMin              (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2BrightnessMin)))
// Helligkeit Hysterese
#define ParamSHC_CShading2BrightnessHyst             (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2BrightnessHyst)))
// Minimaler UV-Index
#define ParamSHC_CShading2UVIMin                     (knx.paramFloat(SHC_ParamCalcIndex(SHC_CShading2UVIMin), Float_Enc_IEEE754Single))
// Maximale Bewölkung
#define ParamSHC_CShading2Clouds                     (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2Clouds)))
// Nur starten wenn aktuelle Position kleiner gleich
#define ParamSHC_CShading2OnlyIfLessThan             ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2OnlyIfLessThan)) & SHC_CShading2OnlyIfLessThanMask) >> SHC_CShading2OnlyIfLessThanShift)
// Beschattungsposition
#define ParamSHC_CShading2ShadingPosition            ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2ShadingPosition)) & SHC_CShading2ShadingPositionMask) >> SHC_CShading2ShadingPositionShift)
// Lamellenstellung
#define ParamSHC_CShading2SlatShadingPosition        ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2SlatShadingPosition)) & SHC_CShading2SlatShadingPositionMask) >> SHC_CShading2SlatShadingPositionShift)
// Mindeständerung Lamellennachführung
#define ParamSHC_CShading2MinChangeForSlatAdaption   (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2MinChangeForSlatAdaption)))
// Offset Lamellenstellung
#define ParamSHC_CShading2OffsetSlatPosition         ((int8_t)knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2OffsetSlatPosition)))
// von
#define ParamSHC_CShading2BreakAzimutMin             (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading2BreakAzimutMin)))
// bis
#define ParamSHC_CShading2BreakAzimutMax             (knx.paramWord(SHC_ParamCalcIndex(SHC_CShading2BreakAzimutMax)))
// von
#define ParamSHC_CShading2BreakElevationMin          (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2BreakElevationMin)))
// bis
#define ParamSHC_CShading2BreakElevationMax          (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2BreakElevationMax)))
// Raumtemperatur
#define ParamSHC_CShading2RoomTemperaturActive       ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2RoomTemperaturActive)) & SHC_CShading2RoomTemperaturActiveMask))
// 'Fenster offen' Modus erlaubt
#define ParamSHC_CShading2WindowOpenAllowed          ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2WindowOpenAllowed)) & SHC_CShading2WindowOpenAllowedMask))
// 'Nicht erlaubt' Bits (Nur für Experten)
#define ParamSHC_CShading2DiagnoseBits               ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2DiagnoseBits)) & SHC_CShading2DiagnoseBitsMask))
// 'Nicht erlaubt' Grund
#define ParamSHC_CShading2DiagnoseReason             ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2DiagnoseReason)) & SHC_CShading2DiagnoseReasonMask))
// 'Fenster gekippt' Modus erlaubt
#define ParamSHC_CShading2WindowTiltAllowed          ((bool)(knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2WindowTiltAllowed)) & SHC_CShading2WindowTiltAllowedMask))
// Maximaler Heizungsstellwert
#define ParamSHC_CShading2MaxHeatingValue            (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2MaxHeatingValue)))
// Minimale Raumtemperatur
#define ParamSHC_CShading2RoomTemperaturMinimum      (knx.paramFloat(SHC_ParamCalcIndex(SHC_CShading2RoomTemperaturMinimum), Float_Enc_IEEE754Single))
// Heizung
#define ParamSHC_CShading2HeatingActive              ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2HeatingActive)) & SHC_CShading2HeatingActiveMask) >> SHC_CShading2HeatingActiveShift)
// Beschattungsunterbrechung
#define ParamSHC_CShading2Break                      (knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2Break)) & SHC_CShading2BreakMask)
// Lamellenstellung bei min. Höhenwinkel
#define ParamSHC_CShading2SlatLowSunPosition         ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2SlatLowSunPosition)) & SHC_CShading2SlatLowSunPositionMask) >> SHC_CShading2SlatLowSunPositionShift)
// Lamellenstellung bei max. Höhenwinkel
#define ParamSHC_CShading2SlatHighSunPosition        ((knx.paramByte(SHC_ParamCalcIndex(SHC_CShading2SlatHighSunPosition)) & SHC_CShading2SlatHighSunPositionMask) >> SHC_CShading2SlatHighSunPositionShift)

// deprecated
#define SHC_KoOffset 460

// Communication objects per channel (multiple occurrence)
#define SHC_KoBlockOffset 460
#define SHC_KoBlockSize 49

#define SHC_KoCalcNumber(index) (index + SHC_KoBlockOffset + _channelIndex * SHC_KoBlockSize)
#define SHC_KoCalcIndex(number) ((number >= SHC_KoCalcNumber(0) && number < SHC_KoCalcNumber(SHC_KoBlockSize)) ? (number - SHC_KoBlockOffset) % SHC_KoBlockSize : -1)
#define SHC_KoCalcChannel(number) ((number >= SHC_KoBlockOffset && number < SHC_KoBlockOffset + SHC_ChannelCount * SHC_KoBlockSize) ? (number - SHC_KoBlockOffset) / SHC_KoBlockSize : -1)

#define SHC_KoCShutterPercentOutput 0
#define SHC_KoCShutterSlatOutput 1
#define SHC_KoCShutterUpDownOutput 2
#define SHC_KoCShutterStopStepOutput 3
#define SHC_KoCShutterPercentInput 4
#define SHC_KoCShutterSlatInput 5
#define SHC_KoCShadingControl 6
#define SHC_KoCShadingControlActive 7
#define SHC_KoCShadingActive 8
#define SHC_KoCLock 9
#define SHC_KoCLockActive 10
#define SHC_KoCActiveMode 11
#define SHC_KoCManuelStopStart 12
#define SHC_KoCManuelActiv 13
#define SHC_KoCManualLock 14
#define SHC_KoCManualLockActive 15
#define SHC_KoCManualUpDown 16
#define SHC_KoCManualUpDownWithoutSpecialFunction 17
#define SHC_KoCManualStepStop 18
#define SHC_KoCManualPercent 19
#define SHC_KoCManualSlatPercent 20
#define SHC_KoCNight 21
#define SHC_KoCNightActive 22
#define SHC_KoCNightLock 23
#define SHC_KoCNightLockActive 24
#define SHC_KoCHeading 25
#define SHC_KoCRoomTemp 26
#define SHC_KoCWindowOpenModeActive1 27
#define SHC_KoCWindowOpenOpened1 28
#define SHC_KoCWindowOpenLock1 29
#define SHC_KoCWindowOpenLockActive1 30
#define SHC_KoCWindowOpenModeActive2 31
#define SHC_KoCWindowOpenOpened2 32
#define SHC_KoCWindowOpenLock2 33
#define SHC_KoCWindowOpenLockActive2 34
#define SHC_KoCShading1Active 35
#define SHC_KoCShading1Lock 36
#define SHC_KoCShading1LockActive 37
#define SHC_KoCShading1BreakLock 38
#define SHC_KoCShading1BreakLockActive 39
#define SHC_KoCShading1DiagnoseNotAllowedBit 40
#define SHC_KoCShading1DiagnoseNotAllowedReason 41
#define SHC_KoCShading2Active 42
#define SHC_KoCShading2Lock 43
#define SHC_KoCShading2LockActive 44
#define SHC_KoCShading2BreakLock 45
#define SHC_KoCShading2BreakLockActive 46
#define SHC_KoCShading2DiagnoseNotAllowedBit 47
#define SHC_KoCShading2DiagnoseNotAllowedReason 48

// 
#define KoSHC_CShutterPercentOutput               (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShutterPercentOutput)))
// 
#define KoSHC_CShutterSlatOutput                  (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShutterSlatOutput)))
// 
#define KoSHC_CShutterUpDownOutput                (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShutterUpDownOutput)))
// 
#define KoSHC_CShutterStopStepOutput              (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShutterStopStepOutput)))
// 
#define KoSHC_CShutterPercentInput                (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShutterPercentInput)))
// 
#define KoSHC_CShutterSlatInput                   (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShutterSlatInput)))
// 
#define KoSHC_CShadingControl                     (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShadingControl)))
// 
#define KoSHC_CShadingControlActive               (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShadingControlActive)))
// 
#define KoSHC_CShadingActive                      (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShadingActive)))
// 
#define KoSHC_CLock                               (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCLock)))
// 
#define KoSHC_CLockActive                         (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCLockActive)))
// 
#define KoSHC_CActiveMode                         (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCActiveMode)))
// 
#define KoSHC_CManuelStopStart                    (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManuelStopStart)))
// 
#define KoSHC_CManuelActiv                        (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManuelActiv)))
// 
#define KoSHC_CManualLock                         (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManualLock)))
// 
#define KoSHC_CManualLockActive                   (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManualLockActive)))
// 
#define KoSHC_CManualUpDown                       (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManualUpDown)))
// 
#define KoSHC_CManualUpDownWithoutSpecialFunction (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManualUpDownWithoutSpecialFunction)))
// 
#define KoSHC_CManualStepStop                     (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManualStepStop)))
// 
#define KoSHC_CManualPercent                      (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManualPercent)))
// 
#define KoSHC_CManualSlatPercent                  (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCManualSlatPercent)))
// 
#define KoSHC_CNight                              (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCNight)))
// 
#define KoSHC_CNightActive                        (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCNightActive)))
// 
#define KoSHC_CNightLock                          (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCNightLock)))
// 
#define KoSHC_CNightLockActive                    (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCNightLockActive)))
// 
#define KoSHC_CHeading                            (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCHeading)))
// 
#define KoSHC_CRoomTemp                           (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCRoomTemp)))
// 
#define KoSHC_CWindowOpenModeActive1              (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenModeActive1)))
// 
#define KoSHC_CWindowOpenOpened1                  (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenOpened1)))
// 
#define KoSHC_CWindowOpenLock1                    (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenLock1)))
// 
#define KoSHC_CWindowOpenLockActive1              (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenLockActive1)))
// 
#define KoSHC_CWindowOpenModeActive2              (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenModeActive2)))
// 
#define KoSHC_CWindowOpenOpened2                  (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenOpened2)))
// 
#define KoSHC_CWindowOpenLock2                    (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenLock2)))
// 
#define KoSHC_CWindowOpenLockActive2              (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCWindowOpenLockActive2)))
// 
#define KoSHC_CShading1Active                     (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading1Active)))
// 
#define KoSHC_CShading1Lock                       (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading1Lock)))
// 
#define KoSHC_CShading1LockActive                 (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading1LockActive)))
// 
#define KoSHC_CShading1BreakLock                  (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading1BreakLock)))
// 
#define KoSHC_CShading1BreakLockActive            (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading1BreakLockActive)))
// 
#define KoSHC_CShading1DiagnoseNotAllowedBit      (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading1DiagnoseNotAllowedBit)))
// 
#define KoSHC_CShading1DiagnoseNotAllowedReason   (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading1DiagnoseNotAllowedReason)))
// 
#define KoSHC_CShading2Active                     (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading2Active)))
// 
#define KoSHC_CShading2Lock                       (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading2Lock)))
// 
#define KoSHC_CShading2LockActive                 (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading2LockActive)))
// 
#define KoSHC_CShading2BreakLock                  (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading2BreakLock)))
// 
#define KoSHC_CShading2BreakLockActive            (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading2BreakLockActive)))
// 
#define KoSHC_CShading2DiagnoseNotAllowedBit      (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading2DiagnoseNotAllowedBit)))
// 
#define KoSHC_CShading2DiagnoseNotAllowedReason   (knx.getGroupObject(SHC_KoCalcNumber(SHC_KoCShading2DiagnoseNotAllowedReason)))

#define BTN_ReactionTimeMultiClick              3577      // 8 Bits, Bit 7-0
#define BTN_ReactionTimeLong                    3578      // 8 Bits, Bit 7-0
#define BTN_ReactionTimeExtraLong               3579      // 8 Bits, Bit 7-0
#define BTN_VisibleChannels                     3580      // uint8_t

// Mehrfach-Klick
#define ParamBTN_ReactionTimeMultiClick              (knx.paramByte(BTN_ReactionTimeMultiClick))
// Langer Tastendruck
#define ParamBTN_ReactionTimeLong                    (knx.paramByte(BTN_ReactionTimeLong))
// Extra langer Tastendruck
#define ParamBTN_ReactionTimeExtraLong               (knx.paramByte(BTN_ReactionTimeExtraLong))
// Verfügbare Kanäle
#define ParamBTN_VisibleChannels                     (knx.paramByte(BTN_VisibleChannels))

#define BTN_ChannelCount 10

// Parameter per channel
#define BTN_ParamBlockOffset 3581
#define BTN_ParamBlockSize 53
#define BTN_ParamCalcIndex(index) (index + BTN_ParamBlockOffset + _channelIndex * BTN_ParamBlockSize)

#define BTN_bMode                                0      // 7 Bits, Bit 7-1
#define     BTN_bModeMask 0xFE
#define     BTN_bModeShift 1
#define BTN_bLock                                1      // 2 Bits, Bit 7-6
#define     BTN_bLockMask 0xC0
#define     BTN_bLockShift 6
#define BTN_bMultiClickCount                     1      // 1 Bit, Bit 5
#define     BTN_bMultiClickCountMask 0x20
#define     BTN_bMultiClickCountShift 5
#define BTN_bDynamicStatus                       1      // 1 Bit, Bit 2
#define     BTN_bDynamicStatusMask 0x04
#define     BTN_bDynamicStatusShift 2
#define BTN_bInA                                 2      // 16 Bits, Bit 15-0
#define BTN_bInB                                 4      // 16 Bits, Bit 15-0
#define BTN_bReactionTimeMultiClick              6      // 8 Bits, Bit 7-0
#define BTN_bReactionTimeLong                    7      // 8 Bits, Bit 7-0
#define BTN_bReactionTimeExtraLong               8      // 8 Bits, Bit 7-0
#define BTN_bOutShort_DPT                        9      // 8 Bits, Bit 7-0
#define BTN_bOutLong_DPT                        10      // 8 Bits, Bit 7-0
#define BTN_bOutExtraLong_DPT                   11      // 8 Bits, Bit 7-0
#define BTN_bOutMulti_DPT                       12      // 8 Bits, Bit 7-0
#define BTN_bOutMulti_Click1_Active             13      // 1 Bit, Bit 7
#define     BTN_bOutMulti_Click1_ActiveMask 0x80
#define     BTN_bOutMulti_Click1_ActiveShift 7
#define BTN_bOutMulti_Click2_Active             13      // 1 Bit, Bit 6
#define     BTN_bOutMulti_Click2_ActiveMask 0x40
#define     BTN_bOutMulti_Click2_ActiveShift 6
#define BTN_bOutMulti_Click3_Active             13      // 1 Bit, Bit 5
#define     BTN_bOutMulti_Click3_ActiveMask 0x20
#define     BTN_bOutMulti_Click3_ActiveShift 5
#define BTN_bOutShort_T1_Active_Press           14      // 1 Bit, Bit 7
#define     BTN_bOutShort_T1_Active_PressMask 0x80
#define     BTN_bOutShort_T1_Active_PressShift 7
#define BTN_bOutShort_T1_Active_Release         14      // 1 Bit, Bit 6
#define     BTN_bOutShort_T1_Active_ReleaseMask 0x40
#define     BTN_bOutShort_T1_Active_ReleaseShift 6
#define BTN_bOutShort_T2_Active_Press           14      // 1 Bit, Bit 5
#define     BTN_bOutShort_T2_Active_PressMask 0x20
#define     BTN_bOutShort_T2_Active_PressShift 5
#define BTN_bOutShort_T2_Active_Release         14      // 1 Bit, Bit 4
#define     BTN_bOutShort_T2_Active_ReleaseMask 0x10
#define     BTN_bOutShort_T2_Active_ReleaseShift 4
#define BTN_bOutLong_T1_Active_Press            15      // 1 Bit, Bit 7
#define     BTN_bOutLong_T1_Active_PressMask 0x80
#define     BTN_bOutLong_T1_Active_PressShift 7
#define BTN_bOutLong_T1_Active_Release          15      // 1 Bit, Bit 6
#define     BTN_bOutLong_T1_Active_ReleaseMask 0x40
#define     BTN_bOutLong_T1_Active_ReleaseShift 6
#define BTN_bOutLong_T2_Active_Press            15      // 1 Bit, Bit 5
#define     BTN_bOutLong_T2_Active_PressMask 0x20
#define     BTN_bOutLong_T2_Active_PressShift 5
#define BTN_bOutLong_T2_Active_Release          15      // 1 Bit, Bit 4
#define     BTN_bOutLong_T2_Active_ReleaseMask 0x10
#define     BTN_bOutLong_T2_Active_ReleaseShift 4
#define BTN_bOutExtraLong_T1_Active_Press       16      // 1 Bit, Bit 7
#define     BTN_bOutExtraLong_T1_Active_PressMask 0x80
#define     BTN_bOutExtraLong_T1_Active_PressShift 7
#define BTN_bOutExtraLong_T1_Active_Release     16      // 1 Bit, Bit 6
#define     BTN_bOutExtraLong_T1_Active_ReleaseMask 0x40
#define     BTN_bOutExtraLong_T1_Active_ReleaseShift 6
#define BTN_bOutExtraLong_T2_Active_Press       16      // 1 Bit, Bit 5
#define     BTN_bOutExtraLong_T2_Active_PressMask 0x20
#define     BTN_bOutExtraLong_T2_Active_PressShift 5
#define BTN_bOutExtraLong_T2_Active_Release     16      // 1 Bit, Bit 4
#define     BTN_bOutExtraLong_T2_Active_ReleaseMask 0x10
#define     BTN_bOutExtraLong_T2_Active_ReleaseShift 4
#define BTN_bOutShort_T1_Dpt1_Press             17      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T1_Dpt1_Release           19      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T2_Dpt1_Press             21      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T2_Dpt1_Release           23      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt1_Press              25      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt1_Release            27      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt1_Press              29      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt1_Release            31      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T1_Dpt1_Press         33      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T1_Dpt1_Release       35      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T2_Dpt1_Press         37      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T2_Dpt1_Release       39      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click1_Dpt1               41      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click2_Dpt1               43      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click3_Dpt1               45      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T1_Dpt2_Press             17      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T1_Dpt2_Release           19      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T2_Dpt2_Press             21      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T2_Dpt2_Release           23      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt2_Press              25      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt2_Release            27      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt2_Press              29      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt2_Release            31      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T1_Dpt2_Press         33      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T1_Dpt2_Release       35      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T2_Dpt2_Press         37      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T2_Dpt2_Release       39      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click1_Dpt2               41      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click2_Dpt2               43      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click3_Dpt2               45      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T1_Dpt5_Press             17      // uint16_t
#define BTN_bOutShort_T1_Dpt5_Release           19      // uint16_t
#define BTN_bOutShort_T2_Dpt5_Press             21      // uint16_t
#define BTN_bOutShort_T2_Dpt5_Release           23      // uint16_t
#define BTN_bOutLong_T1_Dpt5_Press              25      // uint16_t
#define BTN_bOutLong_T1_Dpt5_Release            27      // uint16_t
#define BTN_bOutLong_T2_Dpt5_Press              29      // uint16_t
#define BTN_bOutLong_T2_Dpt5_Release            31      // uint16_t
#define BTN_bOutExtraLong_T1_Dpt5_Press         33      // uint16_t
#define BTN_bOutExtraLong_T1_Dpt5_Release       35      // uint16_t
#define BTN_bOutExtraLong_T2_Dpt5_Press         37      // uint16_t
#define BTN_bOutExtraLong_T2_Dpt5_Release       39      // uint16_t
#define BTN_bOutMulti_Click1_Dpt5               41      // uint16_t
#define BTN_bOutMulti_Click2_Dpt5               43      // uint16_t
#define BTN_bOutMulti_Click3_Dpt5               45      // uint16_t
#define BTN_bOutShort_T1_Dpt5001_Press          17      // uint16_t
#define BTN_bOutShort_T1_Dpt5001_Release        19      // uint16_t
#define BTN_bOutShort_T2_Dpt5001_Press          21      // uint16_t
#define BTN_bOutShort_T2_Dpt5001_Release        23      // uint16_t
#define BTN_bOutLong_T1_Dpt5001_Press           25      // uint16_t
#define BTN_bOutLong_T1_Dpt5001_Release         27      // uint16_t
#define BTN_bOutLong_T2_Dpt5001_Press           29      // uint16_t
#define BTN_bOutLong_T2_Dpt5001_Release         31      // uint16_t
#define BTN_bOutExtraLong_T1_Dpt5001_Press      33      // uint16_t
#define BTN_bOutExtraLong_T1_Dpt5001_Release    35      // uint16_t
#define BTN_bOutExtraLong_T2_Dpt5001_Press      37      // uint16_t
#define BTN_bOutExtraLong_T2_Dpt5001_Release    39      // uint16_t
#define BTN_bOutMulti_Click1_Dpt5001            41      // uint16_t
#define BTN_bOutMulti_Click2_Dpt5001            43      // uint16_t
#define BTN_bOutMulti_Click3_Dpt5001            45      // uint16_t
#define BTN_bOutShort_T1_Dpt7_Press             17      // uint16_t
#define BTN_bOutShort_T1_Dpt7_Release           19      // uint16_t
#define BTN_bOutShort_T2_Dpt7_Press             21      // uint16_t
#define BTN_bOutShort_T2_Dpt7_Release           23      // uint16_t
#define BTN_bOutLong_T1_Dpt7_Press              25      // uint16_t
#define BTN_bOutLong_T1_Dpt7_Release            27      // uint16_t
#define BTN_bOutLong_T2_Dpt7_Press              29      // uint16_t
#define BTN_bOutLong_T2_Dpt7_Release            31      // uint16_t
#define BTN_bOutExtraLong_T1_Dpt7_Press         33      // uint16_t
#define BTN_bOutExtraLong_T1_Dpt7_Release       35      // uint16_t
#define BTN_bOutExtraLong_T2_Dpt7_Press         37      // uint16_t
#define BTN_bOutExtraLong_T2_Dpt7_Release       39      // uint16_t
#define BTN_bOutMulti_Click1_Dpt7               41      // uint16_t
#define BTN_bOutMulti_Click2_Dpt7               43      // uint16_t
#define BTN_bOutMulti_Click3_Dpt7               45      // uint16_t
#define BTN_bOutShort_T1_Dpt18_Press            17      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T1_Dpt18_Release          19      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T2_Dpt18_Press            21      // 16 Bits, Bit 15-0
#define BTN_bOutShort_T2_Dpt18_Release          23      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt18_Press             25      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt18_Release           27      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt18_Press             29      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt18_Release           31      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T1_Dpt18_Press        33      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T1_Dpt18_Release      35      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T2_Dpt18_Press        37      // 16 Bits, Bit 15-0
#define BTN_bOutExtraLong_T2_Dpt18_Release      39      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click1_Dpt18              41      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click2_Dpt18              43      // 16 Bits, Bit 15-0
#define BTN_bOutMulti_Click3_Dpt18              45      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt3007_Press           25      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt3007_PressSingle     25      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt3007_Release         27      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt3007_Press           29      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt3007_Release         31      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt3008_Press           25      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt3008_PressSingle     25      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T1_Dpt3008_Release         27      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt3008_Press           29      // 16 Bits, Bit 15-0
#define BTN_bOutLong_T2_Dpt3008_Release         31      // 16 Bits, Bit 15-0
#define BTN_bOut2Short_T1                       47      // 2 Bits, Bit 7-6
#define     BTN_bOut2Short_T1Mask 0xC0
#define     BTN_bOut2Short_T1Shift 6
#define BTN_bOut2Short_T2                       47      // 2 Bits, Bit 5-4
#define     BTN_bOut2Short_T2Mask 0x30
#define     BTN_bOut2Short_T2Shift 4
#define BTN_bOut2Long_T1                        47      // 2 Bits, Bit 3-2
#define     BTN_bOut2Long_T1Mask 0x0C
#define     BTN_bOut2Long_T1Shift 2
#define BTN_bOut2Long_T2                        47      // 2 Bits, Bit 1-0
#define     BTN_bOut2Long_T2Mask 0x03
#define     BTN_bOut2Long_T2Shift 0
#define BTN_bOut2ExtraLong_T1                   48      // 2 Bits, Bit 7-6
#define     BTN_bOut2ExtraLong_T1Mask 0xC0
#define     BTN_bOut2ExtraLong_T1Shift 6
#define BTN_bOut2ExtraLong_T2                   48      // 2 Bits, Bit 5-4
#define     BTN_bOut2ExtraLong_T2Mask 0x30
#define     BTN_bOut2ExtraLong_T2Shift 4
#define BTN_bStatusFallbackTime                 49      // uint16_t
#define BTN_bStatusThresholdHigh                51      // uint8_t
#define BTN_bStatusThresholdLow                 52      // uint8_t

// Modus
#define ParamBTN_bMode                               ((knx.paramByte(BTN_ParamCalcIndex(BTN_bMode)) & BTN_bModeMask) >> BTN_bModeShift)
// Sperre
#define ParamBTN_bLock                               ((knx.paramByte(BTN_ParamCalcIndex(BTN_bLock)) & BTN_bLockMask) >> BTN_bLockShift)
// Ausgabe der Klickanzahl
#define ParamBTN_bMultiClickCount                    ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bMultiClickCount)) & BTN_bMultiClickCountMask))
// Dynamische Richtung
#define ParamBTN_bDynamicStatus                      ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bDynamicStatus)) & BTN_bDynamicStatusMask))
//    1. Taster
#define ParamBTN_bInA                                (knx.paramWord(BTN_ParamCalcIndex(BTN_bInA)))
//    2. Taster
#define ParamBTN_bInB                                (knx.paramWord(BTN_ParamCalcIndex(BTN_bInB)))
// Mehrfach-Klick
#define ParamBTN_bReactionTimeMultiClick             (knx.paramByte(BTN_ParamCalcIndex(BTN_bReactionTimeMultiClick)))
// Langer Tastendruck
#define ParamBTN_bReactionTimeLong                   (knx.paramByte(BTN_ParamCalcIndex(BTN_bReactionTimeLong)))
// Extra langer Tastendruck
#define ParamBTN_bReactionTimeExtraLong              (knx.paramByte(BTN_ParamCalcIndex(BTN_bReactionTimeExtraLong)))
// Datentyp
#define ParamBTN_bOutShort_DPT                       (knx.paramByte(BTN_ParamCalcIndex(BTN_bOutShort_DPT)))
// Datentyp
#define ParamBTN_bOutLong_DPT                        (knx.paramByte(BTN_ParamCalcIndex(BTN_bOutLong_DPT)))
// Datentyp
#define ParamBTN_bOutExtraLong_DPT                   (knx.paramByte(BTN_ParamCalcIndex(BTN_bOutExtraLong_DPT)))
// Datentyp
#define ParamBTN_bOutMulti_DPT                       (knx.paramByte(BTN_ParamCalcIndex(BTN_bOutMulti_DPT)))
// 1. Klick
#define ParamBTN_bOutMulti_Click1_Active             ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutMulti_Click1_Active)) & BTN_bOutMulti_Click1_ActiveMask))
// 2. Klick
#define ParamBTN_bOutMulti_Click2_Active             ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutMulti_Click2_Active)) & BTN_bOutMulti_Click2_ActiveMask))
// 3. Klick
#define ParamBTN_bOutMulti_Click3_Active             ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutMulti_Click3_Active)) & BTN_bOutMulti_Click3_ActiveMask))
// Wert beim Drücken
#define ParamBTN_bOutShort_T1_Active_Press           ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutShort_T1_Active_Press)) & BTN_bOutShort_T1_Active_PressMask))
// Wert beim Loslassen
#define ParamBTN_bOutShort_T1_Active_Release         ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutShort_T1_Active_Release)) & BTN_bOutShort_T1_Active_ReleaseMask))
// Wert beim Drücken
#define ParamBTN_bOutShort_T2_Active_Press           ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutShort_T2_Active_Press)) & BTN_bOutShort_T2_Active_PressMask))
// Wert beim Loslassen
#define ParamBTN_bOutShort_T2_Active_Release         ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutShort_T2_Active_Release)) & BTN_bOutShort_T2_Active_ReleaseMask))
// Wert beim Drücken
#define ParamBTN_bOutLong_T1_Active_Press            ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutLong_T1_Active_Press)) & BTN_bOutLong_T1_Active_PressMask))
// Wert beim Loslassen
#define ParamBTN_bOutLong_T1_Active_Release          ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutLong_T1_Active_Release)) & BTN_bOutLong_T1_Active_ReleaseMask))
// Wert beim Drücken
#define ParamBTN_bOutLong_T2_Active_Press            ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutLong_T2_Active_Press)) & BTN_bOutLong_T2_Active_PressMask))
// Wert beim Loslassen
#define ParamBTN_bOutLong_T2_Active_Release          ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutLong_T2_Active_Release)) & BTN_bOutLong_T2_Active_ReleaseMask))
// Wert beim Drücken
#define ParamBTN_bOutExtraLong_T1_Active_Press       ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Active_Press)) & BTN_bOutExtraLong_T1_Active_PressMask))
// Wert beim Loslassen
#define ParamBTN_bOutExtraLong_T1_Active_Release     ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Active_Release)) & BTN_bOutExtraLong_T1_Active_ReleaseMask))
// Wert beim Drücken
#define ParamBTN_bOutExtraLong_T2_Active_Press       ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Active_Press)) & BTN_bOutExtraLong_T2_Active_PressMask))
// Wert beim Loslassen
#define ParamBTN_bOutExtraLong_T2_Active_Release     ((bool)(knx.paramByte(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Active_Release)) & BTN_bOutExtraLong_T2_Active_ReleaseMask))
// 
#define ParamBTN_bOutShort_T1_Dpt1_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt1_Press)))
// 
#define ParamBTN_bOutShort_T1_Dpt1_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt1_Release)))
// 
#define ParamBTN_bOutShort_T2_Dpt1_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt1_Press)))
// 
#define ParamBTN_bOutShort_T2_Dpt1_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt1_Release)))
// 
#define ParamBTN_bOutLong_T1_Dpt1_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt1_Press)))
// 
#define ParamBTN_bOutLong_T1_Dpt1_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt1_Release)))
// 
#define ParamBTN_bOutLong_T2_Dpt1_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt1_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt1_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt1_Release)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt1_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt1_Press)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt1_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt1_Release)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt1_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt1_Press)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt1_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt1_Release)))
// 
#define ParamBTN_bOutMulti_Click1_Dpt1               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click1_Dpt1)))
// 
#define ParamBTN_bOutMulti_Click2_Dpt1               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click2_Dpt1)))
// 
#define ParamBTN_bOutMulti_Click3_Dpt1               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click3_Dpt1)))
// 
#define ParamBTN_bOutShort_T1_Dpt2_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt2_Press)))
// 
#define ParamBTN_bOutShort_T1_Dpt2_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt2_Release)))
// 
#define ParamBTN_bOutShort_T2_Dpt2_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt2_Press)))
// 
#define ParamBTN_bOutShort_T2_Dpt2_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt2_Release)))
// 
#define ParamBTN_bOutLong_T1_Dpt2_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt2_Press)))
// 
#define ParamBTN_bOutLong_T1_Dpt2_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt2_Release)))
// 
#define ParamBTN_bOutLong_T2_Dpt2_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt2_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt2_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt2_Release)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt2_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt2_Press)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt2_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt2_Release)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt2_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt2_Press)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt2_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt2_Release)))
// 
#define ParamBTN_bOutMulti_Click1_Dpt2               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click1_Dpt2)))
// 
#define ParamBTN_bOutMulti_Click2_Dpt2               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click2_Dpt2)))
// 
#define ParamBTN_bOutMulti_Click3_Dpt2               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click3_Dpt2)))
// 
#define ParamBTN_bOutShort_T1_Dpt5_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt5_Press)))
// 
#define ParamBTN_bOutShort_T1_Dpt5_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt5_Release)))
// 
#define ParamBTN_bOutShort_T2_Dpt5_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt5_Press)))
// 
#define ParamBTN_bOutShort_T2_Dpt5_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt5_Release)))
// 
#define ParamBTN_bOutLong_T1_Dpt5_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt5_Press)))
// 
#define ParamBTN_bOutLong_T1_Dpt5_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt5_Release)))
// 
#define ParamBTN_bOutLong_T2_Dpt5_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt5_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt5_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt5_Release)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt5_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt5_Press)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt5_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt5_Release)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt5_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt5_Press)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt5_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt5_Release)))
// 
#define ParamBTN_bOutMulti_Click1_Dpt5               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click1_Dpt5)))
// 
#define ParamBTN_bOutMulti_Click2_Dpt5               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click2_Dpt5)))
// 
#define ParamBTN_bOutMulti_Click3_Dpt5               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click3_Dpt5)))
// 
#define ParamBTN_bOutShort_T1_Dpt5001_Press          (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt5001_Press)))
// 
#define ParamBTN_bOutShort_T1_Dpt5001_Release        (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt5001_Release)))
// 
#define ParamBTN_bOutShort_T2_Dpt5001_Press          (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt5001_Press)))
// 
#define ParamBTN_bOutShort_T2_Dpt5001_Release        (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt5001_Release)))
// 
#define ParamBTN_bOutLong_T1_Dpt5001_Press           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt5001_Press)))
// 
#define ParamBTN_bOutLong_T1_Dpt5001_Release         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt5001_Release)))
// 
#define ParamBTN_bOutLong_T2_Dpt5001_Press           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt5001_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt5001_Release         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt5001_Release)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt5001_Press      (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt5001_Press)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt5001_Release    (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt5001_Release)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt5001_Press      (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt5001_Press)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt5001_Release    (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt5001_Release)))
// 
#define ParamBTN_bOutMulti_Click1_Dpt5001            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click1_Dpt5001)))
// 
#define ParamBTN_bOutMulti_Click2_Dpt5001            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click2_Dpt5001)))
// 
#define ParamBTN_bOutMulti_Click3_Dpt5001            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click3_Dpt5001)))
// 
#define ParamBTN_bOutShort_T1_Dpt7_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt7_Press)))
// 
#define ParamBTN_bOutShort_T1_Dpt7_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt7_Release)))
// 
#define ParamBTN_bOutShort_T2_Dpt7_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt7_Press)))
// 
#define ParamBTN_bOutShort_T2_Dpt7_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt7_Release)))
// 
#define ParamBTN_bOutLong_T1_Dpt7_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt7_Press)))
// 
#define ParamBTN_bOutLong_T1_Dpt7_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt7_Release)))
// 
#define ParamBTN_bOutLong_T2_Dpt7_Press              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt7_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt7_Release            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt7_Release)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt7_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt7_Press)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt7_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt7_Release)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt7_Press         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt7_Press)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt7_Release       (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt7_Release)))
// 
#define ParamBTN_bOutMulti_Click1_Dpt7               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click1_Dpt7)))
// 
#define ParamBTN_bOutMulti_Click2_Dpt7               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click2_Dpt7)))
// 
#define ParamBTN_bOutMulti_Click3_Dpt7               (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click3_Dpt7)))
// 
#define ParamBTN_bOutShort_T1_Dpt18_Press            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt18_Press)))
// 
#define ParamBTN_bOutShort_T1_Dpt18_Release          (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T1_Dpt18_Release)))
// 
#define ParamBTN_bOutShort_T2_Dpt18_Press            (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt18_Press)))
// 
#define ParamBTN_bOutShort_T2_Dpt18_Release          (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutShort_T2_Dpt18_Release)))
// 
#define ParamBTN_bOutLong_T1_Dpt18_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt18_Press)))
// 
#define ParamBTN_bOutLong_T1_Dpt18_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt18_Release)))
// 
#define ParamBTN_bOutLong_T2_Dpt18_Press             (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt18_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt18_Release           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt18_Release)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt18_Press        (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt18_Press)))
// 
#define ParamBTN_bOutExtraLong_T1_Dpt18_Release      (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T1_Dpt18_Release)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt18_Press        (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt18_Press)))
// 
#define ParamBTN_bOutExtraLong_T2_Dpt18_Release      (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutExtraLong_T2_Dpt18_Release)))
// 
#define ParamBTN_bOutMulti_Click1_Dpt18              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click1_Dpt18)))
// 
#define ParamBTN_bOutMulti_Click2_Dpt18              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click2_Dpt18)))
// 
#define ParamBTN_bOutMulti_Click3_Dpt18              (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutMulti_Click3_Dpt18)))
// Wert beim Drücken
#define ParamBTN_bOutLong_T1_Dpt3007_Press           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt3007_Press)))
// Wert beim Drücken
#define ParamBTN_bOutLong_T1_Dpt3007_PressSingle     (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt3007_PressSingle)))
// 
#define ParamBTN_bOutLong_T1_Dpt3007_Release         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt3007_Release)))
// Wert beim Drücken
#define ParamBTN_bOutLong_T2_Dpt3007_Press           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt3007_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt3007_Release         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt3007_Release)))
// Wert beim Drücken
#define ParamBTN_bOutLong_T1_Dpt3008_Press           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt3008_Press)))
// Wert beim Drücken
#define ParamBTN_bOutLong_T1_Dpt3008_PressSingle     (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt3008_PressSingle)))
// 
#define ParamBTN_bOutLong_T1_Dpt3008_Release         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T1_Dpt3008_Release)))
// Wert beim Drücken
#define ParamBTN_bOutLong_T2_Dpt3008_Press           (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt3008_Press)))
// 
#define ParamBTN_bOutLong_T2_Dpt3008_Release         (knx.paramWord(BTN_ParamCalcIndex(BTN_bOutLong_T2_Dpt3008_Release)))
// Zusatzausgang (DPT1 beim Loslassen)
#define ParamBTN_bOut2Short_T1                       ((knx.paramByte(BTN_ParamCalcIndex(BTN_bOut2Short_T1)) & BTN_bOut2Short_T1Mask) >> BTN_bOut2Short_T1Shift)
// Zusatzausgang (DPT1 beim Loslassen)
#define ParamBTN_bOut2Short_T2                       ((knx.paramByte(BTN_ParamCalcIndex(BTN_bOut2Short_T2)) & BTN_bOut2Short_T2Mask) >> BTN_bOut2Short_T2Shift)
// Zusatzausgang (DPT1 beim Loslassen)
#define ParamBTN_bOut2Long_T1                        ((knx.paramByte(BTN_ParamCalcIndex(BTN_bOut2Long_T1)) & BTN_bOut2Long_T1Mask) >> BTN_bOut2Long_T1Shift)
// Zusatzausgang (DPT1 beim Loslassen)
#define ParamBTN_bOut2Long_T2                        (knx.paramByte(BTN_ParamCalcIndex(BTN_bOut2Long_T2)) & BTN_bOut2Long_T2Mask)
// Zusatzausgang (DPT1 beim Loslassen)
#define ParamBTN_bOut2ExtraLong_T1                   ((knx.paramByte(BTN_ParamCalcIndex(BTN_bOut2ExtraLong_T1)) & BTN_bOut2ExtraLong_T1Mask) >> BTN_bOut2ExtraLong_T1Shift)
// Zusatzausgang (DPT1 beim Loslassen)
#define ParamBTN_bOut2ExtraLong_T2                   ((knx.paramByte(BTN_ParamCalcIndex(BTN_bOut2ExtraLong_T2)) & BTN_bOut2ExtraLong_T2Mask) >> BTN_bOut2ExtraLong_T2Shift)
// Verzögerung
#define ParamBTN_bStatusFallbackTime                 (knx.paramWord(BTN_ParamCalcIndex(BTN_bStatusFallbackTime)))
// Oberer Schwellwert
#define ParamBTN_bStatusThresholdHigh                (knx.paramByte(BTN_ParamCalcIndex(BTN_bStatusThresholdHigh)))
// Unterer Schwellwert
#define ParamBTN_bStatusThresholdLow                 (knx.paramByte(BTN_ParamCalcIndex(BTN_bStatusThresholdLow)))

// deprecated
#define BTN_KoOffset 610

// Communication objects per channel (multiple occurrence)
#define BTN_KoBlockOffset 610
#define BTN_KoBlockSize 12

#define BTN_KoCalcNumber(index) (index + BTN_KoBlockOffset + _channelIndex * BTN_KoBlockSize)
#define BTN_KoCalcIndex(number) ((number >= BTN_KoCalcNumber(0) && number < BTN_KoCalcNumber(BTN_KoBlockSize)) ? (number - BTN_KoBlockOffset) % BTN_KoBlockSize : -1)
#define BTN_KoCalcChannel(number) ((number >= BTN_KoBlockOffset && number < BTN_KoBlockOffset + BTN_ChannelCount * BTN_KoBlockSize) ? (number - BTN_KoBlockOffset) / BTN_KoBlockSize : -1)

#define BTN_KoLock 0
#define BTN_KoIn1 1
#define BTN_KoIn2 2
#define BTN_KoOut1Status 3
#define BTN_KoOut2Status 4
#define BTN_KoOut3Status 5
#define BTN_KoOut1 6
#define BTN_KoOut2 7
#define BTN_KoOut3 8
#define BTN_KoOut4 9
#define BTN_KoOut5 10
#define BTN_KoOut6 11

// 
#define KoBTN_Lock                                (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoLock)))
// 
#define KoBTN_In1                                 (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoIn1)))
// 
#define KoBTN_In2                                 (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoIn2)))
// 
#define KoBTN_Out1Status                          (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut1Status)))
// 
#define KoBTN_Out2Status                          (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut2Status)))
// 
#define KoBTN_Out3Status                          (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut3Status)))
// 
#define KoBTN_Out1                                (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut1)))
// 
#define KoBTN_Out2                                (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut2)))
// 
#define KoBTN_Out3                                (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut3)))
// 
#define KoBTN_Out4                                (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut4)))
// 
#define KoBTN_Out5                                (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut5)))
// 
#define KoBTN_Out6                                (knx.getGroupObject(BTN_KoCalcNumber(BTN_KoOut6)))



#define BI_ChannelCount 10

// Parameter per channel
#define BI_ParamBlockOffset 4111
#define BI_ParamBlockSize 4
#define BI_ParamCalcIndex(index) (index + BI_ParamBlockOffset + _channelIndex * BI_ParamBlockSize)

#define BI_ChannelActive                        0      // 1 Bit, Bit 7
#define     BI_ChannelActiveMask 0x80
#define     BI_ChannelActiveShift 7
#define BI_ChannelOpen                          0      // 2 Bits, Bit 5-4
#define     BI_ChannelOpenMask 0x30
#define     BI_ChannelOpenShift 4
#define BI_ChannelClose                         0      // 2 Bits, Bit 3-2
#define     BI_ChannelCloseMask 0x0C
#define     BI_ChannelCloseShift 2
#define BI_ChannelPeriodic                      0      // 1 Bit, Bit 1
#define     BI_ChannelPeriodicMask 0x02
#define     BI_ChannelPeriodicShift 1
#define BI_ChannelDebouncing                    1      // 8 Bits, Bit 7-0
#define BI_ChannelPeriodicBase                  2      // 2 Bits, Bit 7-6
#define     BI_ChannelPeriodicBaseMask 0xC0
#define     BI_ChannelPeriodicBaseShift 6
#define BI_ChannelPeriodicTime                  2      // 14 Bits, Bit 13-0
#define     BI_ChannelPeriodicTimeMask 0x3FFF
#define     BI_ChannelPeriodicTimeShift 0

// Aktiv
#define ParamBI_ChannelActive                       ((bool)(knx.paramByte(BI_ParamCalcIndex(BI_ChannelActive)) & BI_ChannelActiveMask))
// Geöffnet
#define ParamBI_ChannelOpen                         ((knx.paramByte(BI_ParamCalcIndex(BI_ChannelOpen)) & BI_ChannelOpenMask) >> BI_ChannelOpenShift)
// Geschlossen
#define ParamBI_ChannelClose                        ((knx.paramByte(BI_ParamCalcIndex(BI_ChannelClose)) & BI_ChannelCloseMask) >> BI_ChannelCloseShift)
// Zyklisch senden
#define ParamBI_ChannelPeriodic                     ((bool)(knx.paramByte(BI_ParamCalcIndex(BI_ChannelPeriodic)) & BI_ChannelPeriodicMask))
// Entprellung
#define ParamBI_ChannelDebouncing                   (knx.paramByte(BI_ParamCalcIndex(BI_ChannelDebouncing)))
// Zeitbasis
#define ParamBI_ChannelPeriodicBase                 ((knx.paramByte(BI_ParamCalcIndex(BI_ChannelPeriodicBase)) & BI_ChannelPeriodicBaseMask) >> BI_ChannelPeriodicBaseShift)
// Zeit
#define ParamBI_ChannelPeriodicTime                 (knx.paramWord(BI_ParamCalcIndex(BI_ChannelPeriodicTime)) & BI_ChannelPeriodicTimeMask)
// Zeit (in Millisekunden)
#define ParamBI_ChannelPeriodicTimeMS               (paramDelay(knx.paramWord(BI_ParamCalcIndex(BI_ChannelPeriodicTime))))

// deprecated
#define BI_KoOffset 1320

// Communication objects per channel (multiple occurrence)
#define BI_KoBlockOffset 1320
#define BI_KoBlockSize 1

#define BI_KoCalcNumber(index) (index + BI_KoBlockOffset + _channelIndex * BI_KoBlockSize)
#define BI_KoCalcIndex(number) ((number >= BI_KoCalcNumber(0) && number < BI_KoCalcNumber(BI_KoBlockSize)) ? (number - BI_KoBlockOffset) % BI_KoBlockSize : -1)
#define BI_KoCalcChannel(number) ((number >= BI_KoBlockOffset && number < BI_KoBlockOffset + BI_ChannelCount * BI_KoBlockSize) ? (number - BI_KoBlockOffset) / BI_KoBlockSize : -1)

#define BI_KoChannelOutput 0

// 
#define KoBI_ChannelOutput                       (knx.getGroupObject(BI_KoCalcNumber(BI_KoChannelOutput)))



#define ADC_ChannelCount 4

// Parameter per channel
#define ADC_ParamBlockOffset 4151
#define ADC_ParamBlockSize 17
#define ADC_ParamCalcIndex(index) (index + ADC_ParamBlockOffset + _channelIndex * ADC_ParamBlockSize)

#define ADC_CHSensorType                         0      // 8 Bits, Bit 7-0
#define ADC_CHSendcycletime                      1      // int16_t
#define ADC_CHSendenAbsolut                      3      // int16_t
#define ADC_CHSendenRelativ                      5      // int8_t
#define ADC_CHValueFilter                        6      // int8_t
#define ADC_CHVoltageDiv                         7      // 1 Bit, Bit 7
#define     ADC_CHVoltageDivMask 0x80
#define     ADC_CHVoltageDivShift 7
#define ADC_CHVoltageCorrection                  8      // int16_t
#define ADC_CHSensorTypes                       10      // 8 Bits, Bit 7-0
#define ADC_CHGeradeM                           11      // int16_t
#define ADC_CHGeradeB                           13      // int16_t
#define ADC_CHSMT50DPTType                      15      // 1 Bit, Bit 7
#define     ADC_CHSMT50DPTTypeMask 0x80
#define     ADC_CHSMT50DPTTypeShift 7

// Sensortyp
#define ParamADC_CHSensorType                        (knx.paramByte(ADC_ParamCalcIndex(ADC_CHSensorType)))
// zyklisch senden(0 = nicht zyklisch senden)
#define ParamADC_CHSendcycletime                     ((int16_t)knx.paramWord(ADC_ParamCalcIndex(ADC_CHSendcycletime)))
// senden bei absoluter Abweichung(0 = nicht senden)
#define ParamADC_CHSendenAbsolut                     ((int16_t)knx.paramWord(ADC_ParamCalcIndex(ADC_CHSendenAbsolut)))
// senden bei relativer Abweichung(0 = nicht senden)
#define ParamADC_CHSendenRelativ                     ((int8_t)knx.paramByte(ADC_ParamCalcIndex(ADC_CHSendenRelativ)))
// Wert glätten: P =
#define ParamADC_CHValueFilter                       ((int8_t)knx.paramByte(ADC_ParamCalcIndex(ADC_CHValueFilter)))
// Eingangsspannungsbereich
#define ParamADC_CHVoltageDiv                        ((bool)(knx.paramByte(ADC_ParamCalcIndex(ADC_CHVoltageDiv)) & ADC_CHVoltageDivMask))
// Korrekturfaktor
#define ParamADC_CHVoltageCorrection                 ((int16_t)knx.paramWord(ADC_ParamCalcIndex(ADC_CHVoltageCorrection)))
// Meßwerteinheit (KO)
#define ParamADC_CHSensorTypes                       (knx.paramByte(ADC_ParamCalcIndex(ADC_CHSensorTypes)))
// Wert m
#define ParamADC_CHGeradeM                           ((int16_t)knx.paramWord(ADC_ParamCalcIndex(ADC_CHGeradeM)))
// Wert b
#define ParamADC_CHGeradeB                           ((int16_t)knx.paramWord(ADC_ParamCalcIndex(ADC_CHGeradeB)))
// Wähle DPT
#define ParamADC_CHSMT50DPTType                      ((bool)(knx.paramByte(ADC_ParamCalcIndex(ADC_CHSMT50DPTType)) & ADC_CHSMT50DPTTypeMask))

// deprecated
#define ADC_KoOffset 1330

// Communication objects per channel (multiple occurrence)
#define ADC_KoBlockOffset 1330
#define ADC_KoBlockSize 1

#define ADC_KoCalcNumber(index) (index + ADC_KoBlockOffset + _channelIndex * ADC_KoBlockSize)
#define ADC_KoCalcIndex(number) ((number >= ADC_KoCalcNumber(0) && number < ADC_KoCalcNumber(ADC_KoBlockSize)) ? (number - ADC_KoBlockOffset) % ADC_KoBlockSize : -1)
#define ADC_KoCalcChannel(number) ((number >= ADC_KoBlockOffset && number < ADC_KoBlockOffset + ADC_ChannelCount * ADC_KoBlockSize) ? (number - ADC_KoBlockOffset) / ADC_KoBlockSize : -1)

#define ADC_KoChannelOutput 0

// ChannelOutput%C%
#define KoADC_ChannelOutput                       (knx.getGroupObject(ADC_KoCalcNumber(ADC_KoChannelOutput)))

#define BUZZ_BuzzerInstalled                     4219      // 1 Bit, Bit 7
#define     BUZZ_BuzzerInstalledMask 0x80
#define     BUZZ_BuzzerInstalledShift 7
#define BUZZ_VibrationInstalled                  4219      // 1 Bit, Bit 6
#define     BUZZ_VibrationInstalledMask 0x40
#define     BUZZ_VibrationInstalledShift 6
#define BUZZ_BuzzerSetup                         4219      // 2 Bits, Bit 5-4
#define     BUZZ_BuzzerSetupMask 0x30
#define     BUZZ_BuzzerSetupShift 4
#define BUZZ_BuzzerVolumeExternal                4219      // 2 Bits, Bit 3-2
#define     BUZZ_BuzzerVolumeExternalMask 0x0C
#define     BUZZ_BuzzerVolumeExternalShift 2
#define BUZZ_BuzzerLock                          4219      // 2 Bits, Bit 1-0
#define     BUZZ_BuzzerLockMask 0x03
#define     BUZZ_BuzzerLockShift 0
#define BUZZ_VibrationLock                       4220      // 2 Bits, Bit 7-6
#define     BUZZ_VibrationLockMask 0xC0
#define     BUZZ_VibrationLockShift 6
#define BUZZ_VibrationLockAlsoInternal           4220      // 1 Bit, Bit 5
#define     BUZZ_VibrationLockAlsoInternalMask 0x20
#define     BUZZ_VibrationLockAlsoInternalShift 5
#define BUZZ_BuzzerLockAlsoInternal              4220      // 1 Bit, Bit 4
#define     BUZZ_BuzzerLockAlsoInternalMask 0x10
#define     BUZZ_BuzzerLockAlsoInternalShift 4
#define BUZZ_BuzzerVolumeInternal                4220      // 2 Bits, Bit 3-2
#define     BUZZ_BuzzerVolumeInternalMask 0x0C
#define     BUZZ_BuzzerVolumeInternalShift 2
#define BUZZ_BuzzerWithFrequency                 4220      // 1 Bit, Bit 1
#define     BUZZ_BuzzerWithFrequencyMask 0x02
#define     BUZZ_BuzzerWithFrequencyShift 1
#define BUZZ_BuzzerSilent                        4221      // uint16_t
#define BUZZ_BuzzerNormal                        4223      // uint16_t
#define BUZZ_BuzzerLoud                          4225      // uint16_t
#define BUZZ_BuzzerExtBase                       4227      // 2 Bits, Bit 7-6
#define     BUZZ_BuzzerExtBaseMask 0xC0
#define     BUZZ_BuzzerExtBaseShift 6
#define BUZZ_BuzzerExtTime                       4227      // 14 Bits, Bit 13-0
#define     BUZZ_BuzzerExtTimeMask 0x3FFF
#define     BUZZ_BuzzerExtTimeShift 0
#define BUZZ_VibrationIntBase                    4229      // 2 Bits, Bit 7-6
#define     BUZZ_VibrationIntBaseMask 0xC0
#define     BUZZ_VibrationIntBaseShift 6
#define BUZZ_VibrationIntTime                    4229      // 14 Bits, Bit 13-0
#define     BUZZ_VibrationIntTimeMask 0x3FFF
#define     BUZZ_VibrationIntTimeShift 0
#define BUZZ_VibrationExtBase                    4231      // 2 Bits, Bit 7-6
#define     BUZZ_VibrationExtBaseMask 0xC0
#define     BUZZ_VibrationExtBaseShift 6
#define BUZZ_VibrationExtTime                    4231      // 14 Bits, Bit 13-0
#define     BUZZ_VibrationExtTimeMask 0x3FFF
#define     BUZZ_VibrationExtTimeShift 0
#define BUZZ_BuzzerIntBase                       4233      // 2 Bits, Bit 7-6
#define     BUZZ_BuzzerIntBaseMask 0xC0
#define     BUZZ_BuzzerIntBaseShift 6
#define BUZZ_BuzzerIntTime                       4233      // 14 Bits, Bit 13-0
#define     BUZZ_BuzzerIntTimeMask 0x3FFF
#define     BUZZ_BuzzerIntTimeShift 0

// Akustischer Signalgeber vorhanden?(Buzzer)
#define ParamBUZZ_BuzzerInstalled                     ((bool)(knx.paramByte(BUZZ_BuzzerInstalled) & BUZZ_BuzzerInstalledMask))
// Haptischer Signalgeber vorhanden?(Vibration)
#define ParamBUZZ_VibrationInstalled                  ((bool)(knx.paramByte(BUZZ_VibrationInstalled) & BUZZ_VibrationInstalledMask))
// Buzzer ansteuern über
#define ParamBUZZ_BuzzerSetup                         ((knx.paramByte(BUZZ_BuzzerSetup) & BUZZ_BuzzerSetupMask) >> BUZZ_BuzzerSetupShift)
// Buzzer Lautstärke extern
#define ParamBUZZ_BuzzerVolumeExternal                ((knx.paramByte(BUZZ_BuzzerVolumeExternal) & BUZZ_BuzzerVolumeExternalMask) >> BUZZ_BuzzerVolumeExternalShift)
// Buzzer Sperrverhalten
#define ParamBUZZ_BuzzerLock                          (knx.paramByte(BUZZ_BuzzerLock) & BUZZ_BuzzerLockMask)
// Vibration Sperrverhalten
#define ParamBUZZ_VibrationLock                       ((knx.paramByte(BUZZ_VibrationLock) & BUZZ_VibrationLockMask) >> BUZZ_VibrationLockShift)
// Sperre sperrt auch interne Nutzung
#define ParamBUZZ_VibrationLockAlsoInternal           ((bool)(knx.paramByte(BUZZ_VibrationLockAlsoInternal) & BUZZ_VibrationLockAlsoInternalMask))
// Sperre sperrt auch interne Nutzung
#define ParamBUZZ_BuzzerLockAlsoInternal              ((bool)(knx.paramByte(BUZZ_BuzzerLockAlsoInternal) & BUZZ_BuzzerLockAlsoInternalMask))
// Buzzer Lautstärke intern
#define ParamBUZZ_BuzzerVolumeInternal                ((knx.paramByte(BUZZ_BuzzerVolumeInternal) & BUZZ_BuzzerVolumeInternalMask) >> BUZZ_BuzzerVolumeInternalShift)
// Buzzer kann verschiedene Töne wiedergeben?
#define ParamBUZZ_BuzzerWithFrequency                 ((bool)(knx.paramByte(BUZZ_BuzzerWithFrequency) & BUZZ_BuzzerWithFrequencyMask))
// Frequenz für Buzzer (leise)
#define ParamBUZZ_BuzzerSilent                        (knx.paramWord(BUZZ_BuzzerSilent))
// Frequenz für Buzzer (normal)
#define ParamBUZZ_BuzzerNormal                        (knx.paramWord(BUZZ_BuzzerNormal))
// Frequenz für Buzzer (laut)
#define ParamBUZZ_BuzzerLoud                          (knx.paramWord(BUZZ_BuzzerLoud))
// Buzzer bei externer Nutzung
#define ParamBUZZ_BuzzerExtBase                       ((knx.paramByte(BUZZ_BuzzerExtBase) & BUZZ_BuzzerExtBaseMask) >> BUZZ_BuzzerExtBaseShift)
// Buzzer bei externer Nutzung
#define ParamBUZZ_BuzzerExtTime                       (knx.paramWord(BUZZ_BuzzerExtTime) & BUZZ_BuzzerExtTimeMask)
// Buzzer bei externer Nutzung (in Millisekunden)
#define ParamBUZZ_BuzzerExtTimeMS                     (paramDelay(knx.paramWord(BUZZ_BuzzerExtTime)))
// Vibration bei interner Nutzung
#define ParamBUZZ_VibrationIntBase                    ((knx.paramByte(BUZZ_VibrationIntBase) & BUZZ_VibrationIntBaseMask) >> BUZZ_VibrationIntBaseShift)
// Vibration bei interner Nutzung
#define ParamBUZZ_VibrationIntTime                    (knx.paramWord(BUZZ_VibrationIntTime) & BUZZ_VibrationIntTimeMask)
// Vibration bei interner Nutzung (in Millisekunden)
#define ParamBUZZ_VibrationIntTimeMS                  (paramDelay(knx.paramWord(BUZZ_VibrationIntTime)))
// Vibration bei externer Nutzung
#define ParamBUZZ_VibrationExtBase                    ((knx.paramByte(BUZZ_VibrationExtBase) & BUZZ_VibrationExtBaseMask) >> BUZZ_VibrationExtBaseShift)
// Vibration bei externer Nutzung
#define ParamBUZZ_VibrationExtTime                    (knx.paramWord(BUZZ_VibrationExtTime) & BUZZ_VibrationExtTimeMask)
// Vibration bei externer Nutzung (in Millisekunden)
#define ParamBUZZ_VibrationExtTimeMS                  (paramDelay(knx.paramWord(BUZZ_VibrationExtTime)))
// Buzzer bei interner Nutzung
#define ParamBUZZ_BuzzerIntBase                       ((knx.paramByte(BUZZ_BuzzerIntBase) & BUZZ_BuzzerIntBaseMask) >> BUZZ_BuzzerIntBaseShift)
// Buzzer bei interner Nutzung
#define ParamBUZZ_BuzzerIntTime                       (knx.paramWord(BUZZ_BuzzerIntTime) & BUZZ_BuzzerIntTimeMask)
// Buzzer bei interner Nutzung (in Millisekunden)
#define ParamBUZZ_BuzzerIntTimeMS                     (paramDelay(knx.paramWord(BUZZ_BuzzerIntTime)))

#define BUZZ_KoBuzzerActive 1334
#define BUZZ_KoBuzzerState 1335
#define BUZZ_KoBuzzerLock 1336
#define BUZZ_KoVibrationActive 1337
#define BUZZ_KoVibrationState 1338
#define BUZZ_KoVibrationLock 1339

// Buzzer: Aktivieren
#define KoBUZZ_BuzzerActive                        (knx.getGroupObject(BUZZ_KoBuzzerActive))
// Buzzer: Ist aktiv?
#define KoBUZZ_BuzzerState                         (knx.getGroupObject(BUZZ_KoBuzzerState))
// Buzzer: Sperren
#define KoBUZZ_BuzzerLock                          (knx.getGroupObject(BUZZ_KoBuzzerLock))
// Vibration: Aktivieren
#define KoBUZZ_VibrationActive                     (knx.getGroupObject(BUZZ_KoVibrationActive))
// Vibration: Ist aktiv?
#define KoBUZZ_VibrationState                      (knx.getGroupObject(BUZZ_KoVibrationState))
// Vibration: Sperren
#define KoBUZZ_VibrationLock                       (knx.getGroupObject(BUZZ_KoVibrationLock))

#define SLED_VisibleChannels                     4235      // uint8_t

// Verfügbare Kanäle
#define ParamSLED_VisibleChannels                     (knx.paramByte(SLED_VisibleChannels))

#define SLED_ChannelCount 4

// Parameter per channel
#define SLED_ParamBlockOffset 4239
#define SLED_ParamBlockSize 40
#define SLED_ParamCalcIndex(index) (index + SLED_ParamBlockOffset + _channelIndex * SLED_ParamBlockSize)

#define SLED_Mode_                                0      // 4 Bits, Bit 7-4
#define     SLED_Mode_Mask 0xF0
#define     SLED_Mode_Shift 4
#define SLED_Func_                                1      // 16 Bits, Bit 15-0
#define SLED_Type_                                0      // 4 Bits, Bit 3-0
#define     SLED_Type_Mask 0x0F
#define     SLED_Type_Shift 0
#define SLED_DetailedControl_                     2      // 2 Bits, Bit 7-6
#define     SLED_DetailedControl_Mask 0xC0
#define     SLED_DetailedControl_Shift 6
#define SLED_Prio1Active_                         1      // 2 Bits, Bit 3-2
#define     SLED_Prio1Active_Mask 0x0C
#define     SLED_Prio1Active_Shift 2
#define SLED_Prio2Active_                         1      // 2 Bits, Bit 1-0
#define     SLED_Prio2Active_Mask 0x03
#define     SLED_Prio2Active_Shift 0
#define SLED_ColorOff_                            3      // 24 Bits, Bit 31-8
#define     SLED_ColorOff_Mask 0xFFFFFF00
#define     SLED_ColorOff_Shift 8
#define SLED_ColorOn_                             6      // 24 Bits, Bit 31-8
#define     SLED_ColorOn_Mask 0xFFFFFF00
#define     SLED_ColorOn_Shift 8
#define SLED_ColorPrio1_                          9      // 24 Bits, Bit 31-8
#define     SLED_ColorPrio1_Mask 0xFFFFFF00
#define     SLED_ColorPrio1_Shift 8
#define SLED_ColorPrio2_                         12      // 24 Bits, Bit 31-8
#define     SLED_ColorPrio2_Mask 0xFFFFFF00
#define     SLED_ColorPrio2_Shift 8
#define SLED_BrightnessOff_                      15      // uint8_t
#define SLED_BrightnessOn_                       16      // uint8_t
#define SLED_BrightnessPrio1_                    17      // uint8_t
#define SLED_BrightnessPrio2_                    18      // uint8_t
#define SLED_EffectOff_                          19      // 32 Bits, Bit 31-0
#define SLED_EffectOn_                           23      // 32 Bits, Bit 31-0
#define SLED_EffectPrio1_                        27      // 32 Bits, Bit 31-0
#define SLED_EffectPrio2_                        31      // 32 Bits, Bit 31-0

// Betriebsmodus
#define ParamSLED_Mode_                               ((knx.paramByte(SLED_ParamCalcIndex(SLED_Mode_)) & SLED_Mode_Mask) >> SLED_Mode_Shift)
// LED-Funktion
#define ParamSLED_Func_                               (knx.paramWord(SLED_ParamCalcIndex(SLED_Func_)))
// LED-Typ
#define ParamSLED_Type_                               (knx.paramByte(SLED_ParamCalcIndex(SLED_Type_)) & SLED_Type_Mask)
// Erweiterte KOs
#define ParamSLED_DetailedControl_                    ((knx.paramByte(SLED_ParamCalcIndex(SLED_DetailedControl_)) & SLED_DetailedControl_Mask) >> SLED_DetailedControl_Shift)
// Prio1 aktiv
#define ParamSLED_Prio1Active_                        ((knx.paramByte(SLED_ParamCalcIndex(SLED_Prio1Active_)) & SLED_Prio1Active_Mask) >> SLED_Prio1Active_Shift)
// Prio2 aktiv
#define ParamSLED_Prio2Active_                        (knx.paramByte(SLED_ParamCalcIndex(SLED_Prio2Active_)) & SLED_Prio2Active_Mask)
// Farbwert für AUS
#define ParamSLED_ColorOff_                           ((knx.paramInt(SLED_ParamCalcIndex(SLED_ColorOff_)) & SLED_ColorOff_Mask) >> SLED_ColorOff_Shift)
// Farbwert für AN
#define ParamSLED_ColorOn_                            ((knx.paramInt(SLED_ParamCalcIndex(SLED_ColorOn_)) & SLED_ColorOn_Mask) >> SLED_ColorOn_Shift)
// Farbwert für Prio1
#define ParamSLED_ColorPrio1_                         ((knx.paramInt(SLED_ParamCalcIndex(SLED_ColorPrio1_)) & SLED_ColorPrio1_Mask) >> SLED_ColorPrio1_Shift)
// Farbwert für Prio2
#define ParamSLED_ColorPrio2_                         ((knx.paramInt(SLED_ParamCalcIndex(SLED_ColorPrio2_)) & SLED_ColorPrio2_Mask) >> SLED_ColorPrio2_Shift)
// Helligkeit für AUS
#define ParamSLED_BrightnessOff_                      (knx.paramByte(SLED_ParamCalcIndex(SLED_BrightnessOff_)))
// Helligkeit für AN
#define ParamSLED_BrightnessOn_                       (knx.paramByte(SLED_ParamCalcIndex(SLED_BrightnessOn_)))
// Helligkeit für Prio1
#define ParamSLED_BrightnessPrio1_                    (knx.paramByte(SLED_ParamCalcIndex(SLED_BrightnessPrio1_)))
// Helligkeit für Prio2
#define ParamSLED_BrightnessPrio2_                    (knx.paramByte(SLED_ParamCalcIndex(SLED_BrightnessPrio2_)))
// Effekt für AUS
#define ParamSLED_EffectOff_                          (knx.paramInt(SLED_ParamCalcIndex(SLED_EffectOff_)))
// Effekt für AN
#define ParamSLED_EffectOn_                           (knx.paramInt(SLED_ParamCalcIndex(SLED_EffectOn_)))
// Effekt für Prio1
#define ParamSLED_EffectPrio1_                        (knx.paramInt(SLED_ParamCalcIndex(SLED_EffectPrio1_)))
// Effekt für Prio2
#define ParamSLED_EffectPrio2_                        (knx.paramInt(SLED_ParamCalcIndex(SLED_EffectPrio2_)))

// deprecated
#define SLED_KoOffset 1340

// Communication objects per channel (multiple occurrence)
#define SLED_KoBlockOffset 1340
#define SLED_KoBlockSize 5

#define SLED_KoCalcNumber(index) (index + SLED_KoBlockOffset + _channelIndex * SLED_KoBlockSize)
#define SLED_KoCalcIndex(number) ((number >= SLED_KoCalcNumber(0) && number < SLED_KoCalcNumber(SLED_KoBlockSize)) ? (number - SLED_KoBlockOffset) % SLED_KoBlockSize : -1)
#define SLED_KoCalcChannel(number) ((number >= SLED_KoBlockOffset && number < SLED_KoBlockOffset + SLED_ChannelCount * SLED_KoBlockSize) ? (number - SLED_KoBlockOffset) / SLED_KoBlockSize : -1)

#define SLED_KoStatusLED_Switch_ 0
#define SLED_KoStatusLED_Prio1_ 1
#define SLED_KoStatusLED_Prio2_ 2
#define SLED_KoStatusLED_BrightnessColor_ 3
#define SLED_KoStatusLED_Effect_ 4

// {{0:Status LED %Z%}}: Schalten
#define KoSLED_StatusLED_Switch_                   (knx.getGroupObject(SLED_KoCalcNumber(SLED_KoStatusLED_Switch_)))
// {{0:Status LED %Z%}}: Prio1
#define KoSLED_StatusLED_Prio1_                    (knx.getGroupObject(SLED_KoCalcNumber(SLED_KoStatusLED_Prio1_)))
// {{0:Status LED %Z%}}: Prio2
#define KoSLED_StatusLED_Prio2_                    (knx.getGroupObject(SLED_KoCalcNumber(SLED_KoStatusLED_Prio2_)))
// {{0:Status LED %Z%}}: Farbe
#define KoSLED_StatusLED_BrightnessColor_          (knx.getGroupObject(SLED_KoCalcNumber(SLED_KoStatusLED_BrightnessColor_)))
// {{0:Status LED %Z%}}: Effekt
#define KoSLED_StatusLED_Effect_                   (knx.getGroupObject(SLED_KoCalcNumber(SLED_KoStatusLED_Effect_)))

#define MTR_VisibleChannels                     4399      // uint8_t

// Verfügbare Kanäle
#define ParamMTR_VisibleChannels                     (knx.paramByte(MTR_VisibleChannels))

#define MTR_ChannelCount 10

// Parameter per channel
#define MTR_ParamBlockOffset 4400
#define MTR_ParamBlockSize 62
#define MTR_ParamCalcIndex(index) (index + MTR_ParamBlockOffset + _channelIndex * MTR_ParamBlockSize)

#define MTR_ChannelInModifier                    0      // float (4 Byte)
#define MTR_ChannelOutModifier                   4      // float (4 Byte)
#define MTR_ChannelInType                       24      // 4 Bits, Bit 7-4
#define     MTR_ChannelInTypeMask 0xF0
#define     MTR_ChannelInTypeShift 4
#define MTR_ChannelPulseType                    24      // 2 Bits, Bit 7-6
#define     MTR_ChannelPulseTypeMask 0xC0
#define     MTR_ChannelPulseTypeShift 6
#define MTR_ChannelOutType                      24      // 4 Bits, Bit 3-0
#define     MTR_ChannelOutTypeMask 0x0F
#define     MTR_ChannelOutTypeShift 0
#define MTR_ChannelDurationType                 24      // 4 Bits, Bit 3-0
#define     MTR_ChannelDurationTypeMask 0x0F
#define     MTR_ChannelDurationTypeShift 0
#define MTR_ChannelMode                         32      // 4 Bits, Bit 7-4
#define     MTR_ChannelModeMask 0xF0
#define     MTR_ChannelModeShift 4
#define MTR_ChannelLock                         32      // 2 Bits, Bit 3-2
#define     MTR_ChannelLockMask 0x0C
#define     MTR_ChannelLockShift 2
#define MTR_ChannelBackstop                     33      // 1 Bit, Bit 7
#define     MTR_ChannelBackstopMask 0x80
#define     MTR_ChannelBackstopShift 7
#define MTR_ChannelIgnoreZero                   33      // 1 Bit, Bit 6
#define     MTR_ChannelIgnoreZeroMask 0x40
#define     MTR_ChannelIgnoreZeroShift 6
#define MTR_ChannelInDistance                   48      // uint16_t
#define MTR_ChannelInPulses                     50      // uint16_t
#define MTR_ChannelInFallback                   52      // uint16_t
#define MTR_ChannelCalcWaitTime                 54      // uint16_t
#define MTR_ChannelCalcAbortTime                56      // uint16_t
#define MTR_ChannelSendOnChange                 58      // uint16_t
#define MTR_ChannelInSourceKo                   60      // 15 Bits, Bit 15-1
#define     MTR_ChannelInSourceKoMask 0xFFFE
#define     MTR_ChannelInSourceKoShift 1

// Multiplikator
#define ParamMTR_ChannelInModifier                   (knx.paramFloat(MTR_ParamCalcIndex(MTR_ChannelInModifier), Float_Enc_IEEE754Single))
// Multiplikator
#define ParamMTR_ChannelOutModifier                  (knx.paramFloat(MTR_ParamCalcIndex(MTR_ChannelOutModifier), Float_Enc_IEEE754Single))
// Datentyp
#define ParamMTR_ChannelInType                       ((knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelInType)) & MTR_ChannelInTypeMask) >> MTR_ChannelInTypeShift)
// Formel
#define ParamMTR_ChannelPulseType                    ((knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelPulseType)) & MTR_ChannelPulseTypeMask) >> MTR_ChannelPulseTypeShift)
// Datentyp
#define ParamMTR_ChannelOutType                      (knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelOutType)) & MTR_ChannelOutTypeMask)
// Datentyp
#define ParamMTR_ChannelDurationType                 (knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelDurationType)) & MTR_ChannelDurationTypeMask)
// Zählertyp
#define ParamMTR_ChannelMode                         ((knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelMode)) & MTR_ChannelModeMask) >> MTR_ChannelModeShift)
// Sperrobjekt
#define ParamMTR_ChannelLock                         ((knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelLock)) & MTR_ChannelLockMask) >> MTR_ChannelLockShift)
// Rücklaufsperre
#define ParamMTR_ChannelBackstop                     ((bool)(knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelBackstop)) & MTR_ChannelBackstopMask))
// Ignoriere 0
#define ParamMTR_ChannelIgnoreZero                   ((bool)(knx.paramByte(MTR_ParamCalcIndex(MTR_ChannelIgnoreZero)) & MTR_ChannelIgnoreZeroMask))
// Maximale  Differenz
#define ParamMTR_ChannelInDistance                   (knx.paramWord(MTR_ParamCalcIndex(MTR_ChannelInDistance)))
// Impulse je Einheit
#define ParamMTR_ChannelInPulses                     (knx.paramWord(MTR_ParamCalcIndex(MTR_ChannelInPulses)))
// Rückfallzeit
#define ParamMTR_ChannelInFallback                   (knx.paramWord(MTR_ParamCalcIndex(MTR_ChannelInFallback)))
// Mindestwartezeit
#define ParamMTR_ChannelCalcWaitTime                 (knx.paramWord(MTR_ParamCalcIndex(MTR_ChannelCalcWaitTime)))
// Abbruchzeit
#define ParamMTR_ChannelCalcAbortTime                (knx.paramWord(MTR_ParamCalcIndex(MTR_ChannelCalcAbortTime)))
// Senden bei Änderung
#define ParamMTR_ChannelSendOnChange                 (knx.paramWord(MTR_ParamCalcIndex(MTR_ChannelSendOnChange)))
// Bestehendes KO
#define ParamMTR_ChannelInSourceKo                   ((knx.paramWord(MTR_ParamCalcIndex(MTR_ChannelInSourceKo)) & MTR_ChannelInSourceKoMask) >> MTR_ChannelInSourceKoShift)

// deprecated
#define MTR_KoOffset 730

// Communication objects per channel (multiple occurrence)
#define MTR_KoBlockOffset 730
#define MTR_KoBlockSize 4

#define MTR_KoCalcNumber(index) (index + MTR_KoBlockOffset + _channelIndex * MTR_KoBlockSize)
#define MTR_KoCalcIndex(number) ((number >= MTR_KoCalcNumber(0) && number < MTR_KoCalcNumber(MTR_KoBlockSize)) ? (number - MTR_KoBlockOffset) % MTR_KoBlockSize : -1)
#define MTR_KoCalcChannel(number) ((number >= MTR_KoBlockOffset && number < MTR_KoBlockOffset + MTR_ChannelCount * MTR_KoBlockSize) ? (number - MTR_KoBlockOffset) / MTR_KoBlockSize : -1)

#define MTR_KoChannelInput 0
#define MTR_KoChannelOutput 1
#define MTR_KoChannelOptional 2
#define MTR_KoChannelReset 3

// 
#define KoMTR_ChannelInput                        (knx.getGroupObject(MTR_KoCalcNumber(MTR_KoChannelInput)))
// 
#define KoMTR_ChannelOutput                       (knx.getGroupObject(MTR_KoCalcNumber(MTR_KoChannelOutput)))
// 
#define KoMTR_ChannelOptional                     (knx.getGroupObject(MTR_KoCalcNumber(MTR_KoChannelOptional)))
// 
#define KoMTR_ChannelReset                        (knx.getGroupObject(MTR_KoCalcNumber(MTR_KoChannelReset)))

#define DFA_VisibleChannels                     5020      // uint8_t
#define DFA_DiagnoseAccess                      5021      // 1 Bit, Bit 7
#define     DFA_DiagnoseAccessMask 0x80
#define     DFA_DiagnoseAccessShift 7

// Verfügbare Kanäle
#define ParamDFA_VisibleChannels                     (knx.paramByte(DFA_VisibleChannels))
// Zugriff über Diagnose-Objekt
#define ParamDFA_DiagnoseAccess                      ((bool)(knx.paramByte(DFA_DiagnoseAccess) & DFA_DiagnoseAccessMask))

#define DFA_ChannelCount 5

// Parameter per channel
#define DFA_ParamBlockOffset 5022
#define DFA_ParamBlockSize 790
#define DFA_ParamCalcIndex(index) (index + DFA_ParamBlockOffset + _channelIndex * DFA_ParamBlockSize)

#define DFA_aActive                              0      // 2 Bits, Bit 7-6
#define     DFA_aActiveMask 0xC0
#define     DFA_aActiveShift 6
#define DFA_aStartPause                          0      // 2 Bits, Bit 5-4
#define     DFA_aStartPauseMask 0x30
#define     DFA_aStartPauseShift 4
#define DFA_aStateRestore                        0      // 2 Bits, Bit 3-2
#define     DFA_aStateRestoreMask 0x0C
#define     DFA_aStateRestoreShift 2
#define DFA_aStateSetting                        1      // 2 Bits, Bit 7-6
#define     DFA_aStateSettingMask 0xC0
#define     DFA_aStateSettingShift 6
#define DFA_aStateSettingSame                    1      // 2 Bits, Bit 5-4
#define     DFA_aStateSettingSameMask 0x30
#define     DFA_aStateSettingSameShift 4
#define DFA_aSymbolPairAB                        1      // 1 Bit, Bit 3
#define     DFA_aSymbolPairABMask 0x08
#define     DFA_aSymbolPairABShift 3
#define DFA_aSymbolPairCD                        1      // 1 Bit, Bit 2
#define     DFA_aSymbolPairCDMask 0x04
#define     DFA_aSymbolPairCDShift 2
#define DFA_aSymbolPairEF                        1      // 1 Bit, Bit 1
#define     DFA_aSymbolPairEFMask 0x02
#define     DFA_aSymbolPairEFShift 1
#define DFA_aSymbolPairGH                        1      // 1 Bit, Bit 0
#define     DFA_aSymbolPairGHMask 0x01
#define     DFA_aSymbolPairGHShift 0
#define DFA_az0                                  2      // 8 Bits, Bit 7-0
#define DFA_az0Fallback                          3      // uint8_t
#define DFA_aStartupDelayBase                    4      // 2 Bits, Bit 7-6
#define     DFA_aStartupDelayBaseMask 0xC0
#define     DFA_aStartupDelayBaseShift 6
#define DFA_aStartupDelayTime                    4      // 14 Bits, Bit 13-0
#define     DFA_aStartupDelayTimeMask 0x3FFF
#define     DFA_aStartupDelayTimeShift 0
#define DFA_aOutput1Dpt                          6      // 8 Bits, Bit 7-0
#define DFA_aOutput1IntervalBase                 7      // 2 Bits, Bit 7-6
#define     DFA_aOutput1IntervalBaseMask 0xC0
#define     DFA_aOutput1IntervalBaseShift 6
#define DFA_aOutput1IntervalTime                 7      // 14 Bits, Bit 13-0
#define     DFA_aOutput1IntervalTimeMask 0x3FFF
#define     DFA_aOutput1IntervalTimeShift 0
#define DFA_aOutput2Dpt                          9      // 8 Bits, Bit 7-0
#define DFA_aOutput2IntervalBase                10      // 2 Bits, Bit 7-6
#define     DFA_aOutput2IntervalBaseMask 0xC0
#define     DFA_aOutput2IntervalBaseShift 6
#define DFA_aOutput2IntervalTime                10      // 14 Bits, Bit 13-0
#define     DFA_aOutput2IntervalTimeMask 0x3FFF
#define     DFA_aOutput2IntervalTimeShift 0
#define DFA_aOutput3Dpt                         12      // 8 Bits, Bit 7-0
#define DFA_aOutput3IntervalBase                13      // 2 Bits, Bit 7-6
#define     DFA_aOutput3IntervalBaseMask 0xC0
#define     DFA_aOutput3IntervalBaseShift 6
#define DFA_aOutput3IntervalTime                13      // 14 Bits, Bit 13-0
#define     DFA_aOutput3IntervalTimeMask 0x3FFF
#define     DFA_aOutput3IntervalTimeShift 0
#define DFA_aOutput4Dpt                         15      // 8 Bits, Bit 7-0
#define DFA_aOutput4IntervalBase                16      // 2 Bits, Bit 7-6
#define     DFA_aOutput4IntervalBaseMask 0xC0
#define     DFA_aOutput4IntervalBaseShift 6
#define DFA_aOutput4IntervalTime                16      // 14 Bits, Bit 13-0
#define     DFA_aOutput4IntervalTimeMask 0x3FFF
#define     DFA_aOutput4IntervalTimeShift 0
#define DFA_aSymbolAInput                       18      // 2 Bits, Bit 7-6
#define     DFA_aSymbolAInputMask 0xC0
#define     DFA_aSymbolAInputShift 6
#define DFA_aSymbolAKoNumber                    19      // 15 Bits, Bit 15-1
#define     DFA_aSymbolAKoNumberMask 0xFFFE
#define     DFA_aSymbolAKoNumberShift 1
#define DFA_aSymbolALogicNumber                 19      // uint8_t
#define DFA_aSymbolATrigger                     21      // 2 Bits, Bit 7-6
#define     DFA_aSymbolATriggerMask 0xC0
#define     DFA_aSymbolATriggerShift 6
#define DFA_aSymbolBInput                       22      // 2 Bits, Bit 7-6
#define     DFA_aSymbolBInputMask 0xC0
#define     DFA_aSymbolBInputShift 6
#define DFA_aSymbolBKoNumber                    23      // 15 Bits, Bit 15-1
#define     DFA_aSymbolBKoNumberMask 0xFFFE
#define     DFA_aSymbolBKoNumberShift 1
#define DFA_aSymbolBLogicNumber                 23      // uint8_t
#define DFA_aSymbolBTrigger                     25      // 2 Bits, Bit 7-6
#define     DFA_aSymbolBTriggerMask 0xC0
#define     DFA_aSymbolBTriggerShift 6
#define DFA_aSymbolCInput                       26      // 2 Bits, Bit 7-6
#define     DFA_aSymbolCInputMask 0xC0
#define     DFA_aSymbolCInputShift 6
#define DFA_aSymbolCKoNumber                    27      // 15 Bits, Bit 15-1
#define     DFA_aSymbolCKoNumberMask 0xFFFE
#define     DFA_aSymbolCKoNumberShift 1
#define DFA_aSymbolCLogicNumber                 27      // uint8_t
#define DFA_aSymbolCTrigger                     29      // 2 Bits, Bit 7-6
#define     DFA_aSymbolCTriggerMask 0xC0
#define     DFA_aSymbolCTriggerShift 6
#define DFA_aSymbolDInput                       30      // 2 Bits, Bit 7-6
#define     DFA_aSymbolDInputMask 0xC0
#define     DFA_aSymbolDInputShift 6
#define DFA_aSymbolDKoNumber                    31      // 15 Bits, Bit 15-1
#define     DFA_aSymbolDKoNumberMask 0xFFFE
#define     DFA_aSymbolDKoNumberShift 1
#define DFA_aSymbolDLogicNumber                 31      // uint8_t
#define DFA_aSymbolDTrigger                     33      // 2 Bits, Bit 7-6
#define     DFA_aSymbolDTriggerMask 0xC0
#define     DFA_aSymbolDTriggerShift 6
#define DFA_aSymbolEInput                       34      // 2 Bits, Bit 7-6
#define     DFA_aSymbolEInputMask 0xC0
#define     DFA_aSymbolEInputShift 6
#define DFA_aSymbolEKoNumber                    35      // 15 Bits, Bit 15-1
#define     DFA_aSymbolEKoNumberMask 0xFFFE
#define     DFA_aSymbolEKoNumberShift 1
#define DFA_aSymbolELogicNumber                 35      // uint8_t
#define DFA_aSymbolETrigger                     37      // 2 Bits, Bit 7-6
#define     DFA_aSymbolETriggerMask 0xC0
#define     DFA_aSymbolETriggerShift 6
#define DFA_aSymbolFInput                       38      // 2 Bits, Bit 7-6
#define     DFA_aSymbolFInputMask 0xC0
#define     DFA_aSymbolFInputShift 6
#define DFA_aSymbolFKoNumber                    39      // 15 Bits, Bit 15-1
#define     DFA_aSymbolFKoNumberMask 0xFFFE
#define     DFA_aSymbolFKoNumberShift 1
#define DFA_aSymbolFLogicNumber                 39      // uint8_t
#define DFA_aSymbolFTrigger                     41      // 2 Bits, Bit 7-6
#define     DFA_aSymbolFTriggerMask 0xC0
#define     DFA_aSymbolFTriggerShift 6
#define DFA_aSymbolGInput                       42      // 2 Bits, Bit 7-6
#define     DFA_aSymbolGInputMask 0xC0
#define     DFA_aSymbolGInputShift 6
#define DFA_aSymbolGKoNumber                    43      // 15 Bits, Bit 15-1
#define     DFA_aSymbolGKoNumberMask 0xFFFE
#define     DFA_aSymbolGKoNumberShift 1
#define DFA_aSymbolGLogicNumber                 43      // uint8_t
#define DFA_aSymbolGTrigger                     45      // 2 Bits, Bit 7-6
#define     DFA_aSymbolGTriggerMask 0xC0
#define     DFA_aSymbolGTriggerShift 6
#define DFA_aSymbolHInput                       46      // 2 Bits, Bit 7-6
#define     DFA_aSymbolHInputMask 0xC0
#define     DFA_aSymbolHInputShift 6
#define DFA_aSymbolHKoNumber                    47      // 15 Bits, Bit 15-1
#define     DFA_aSymbolHKoNumberMask 0xFFFE
#define     DFA_aSymbolHKoNumberShift 1
#define DFA_aSymbolHLogicNumber                 47      // uint8_t
#define DFA_aSymbolHTrigger                     49      // 2 Bits, Bit 7-6
#define     DFA_aSymbolHTriggerMask 0xC0
#define     DFA_aSymbolHTriggerShift 6
#define DFA_aSymbolTInput                       50      // 2 Bits, Bit 7-6
#define     DFA_aSymbolTInputMask 0xC0
#define     DFA_aSymbolTInputShift 6
#define DFA_aSymbolTKoNumber                    51      // 15 Bits, Bit 15-1
#define     DFA_aSymbolTKoNumberMask 0xFFFE
#define     DFA_aSymbolTKoNumberShift 1
#define DFA_aSymbolTLogicNumber                 51      // uint8_t
#define DFA_aSymbolTTrigger                     53      // 2 Bits, Bit 7-6
#define     DFA_aSymbolTTriggerMask 0xC0
#define     DFA_aSymbolTTriggerShift 6
#define DFA_aCaLOG                              54      // uint8_t
#define DFA_aCaT                                55      // 8 Bits, Bit 7-0
#define DFA_aCaF                                56      // 8 Bits, Bit 7-0
#define DFA_aCaU                                57      // 8 Bits, Bit 7-0
#define DFA_aCbLOG                              58      // uint8_t
#define DFA_aCbT                                59      // 8 Bits, Bit 7-0
#define DFA_aCbF                                60      // 8 Bits, Bit 7-0
#define DFA_aCbU                                61      // 8 Bits, Bit 7-0
#define DFA_aCcLOG                              62      // uint8_t
#define DFA_aCcT                                63      // 8 Bits, Bit 7-0
#define DFA_aCcF                                64      // 8 Bits, Bit 7-0
#define DFA_aCcU                                65      // 8 Bits, Bit 7-0
#define DFA_aCdLOG                              66      // uint8_t
#define DFA_aCdT                                67      // 8 Bits, Bit 7-0
#define DFA_aCdF                                68      // 8 Bits, Bit 7-0
#define DFA_aCdU                                69      // 8 Bits, Bit 7-0
#define DFA_aCeLOG                              70      // uint8_t
#define DFA_aCeT                                71      // 8 Bits, Bit 7-0
#define DFA_aCeF                                72      // 8 Bits, Bit 7-0
#define DFA_aCeU                                73      // 8 Bits, Bit 7-0
#define DFA_aCfLOG                              74      // uint8_t
#define DFA_aCfT                                75      // 8 Bits, Bit 7-0
#define DFA_aCfF                                76      // 8 Bits, Bit 7-0
#define DFA_aCfU                                77      // 8 Bits, Bit 7-0
#define DFA_aCgLOG                              78      // uint8_t
#define DFA_aCgT                                79      // 8 Bits, Bit 7-0
#define DFA_aCgF                                80      // 8 Bits, Bit 7-0
#define DFA_aCgU                                81      // 8 Bits, Bit 7-0
#define DFA_aChLOG                              82      // uint8_t
#define DFA_aChT                                83      // 8 Bits, Bit 7-0
#define DFA_aChF                                84      // 8 Bits, Bit 7-0
#define DFA_aChU                                85      // 8 Bits, Bit 7-0
#define DFA_aCiLOG                              86      // uint8_t
#define DFA_aCiT                                87      // 8 Bits, Bit 7-0
#define DFA_aCiF                                88      // 8 Bits, Bit 7-0
#define DFA_aCiU                                89      // 8 Bits, Bit 7-0
#define DFA_aCjLOG                              90      // uint8_t
#define DFA_aCjT                                91      // 8 Bits, Bit 7-0
#define DFA_aCjF                                92      // 8 Bits, Bit 7-0
#define DFA_aCjU                                93      // 8 Bits, Bit 7-0
#define DFA_aCkLOG                              94      // uint8_t
#define DFA_aCkT                                95      // 8 Bits, Bit 7-0
#define DFA_aCkF                                96      // 8 Bits, Bit 7-0
#define DFA_aCkU                                97      // 8 Bits, Bit 7-0
#define DFA_aClLOG                              98      // uint8_t
#define DFA_aClT                                99      // 8 Bits, Bit 7-0
#define DFA_aClF                                100      // 8 Bits, Bit 7-0
#define DFA_aClU                                101      // 8 Bits, Bit 7-0
#define DFA_aCmLOG                              102      // uint8_t
#define DFA_aCmT                                103      // 8 Bits, Bit 7-0
#define DFA_aCmF                                104      // 8 Bits, Bit 7-0
#define DFA_aCmU                                105      // 8 Bits, Bit 7-0
#define DFA_aCnLOG                              106      // uint8_t
#define DFA_aCnT                                107      // 8 Bits, Bit 7-0
#define DFA_aCnF                                108      // 8 Bits, Bit 7-0
#define DFA_aCnU                                109      // 8 Bits, Bit 7-0
#define DFA_aCoLOG                              110      // uint8_t
#define DFA_aCoT                                111      // 8 Bits, Bit 7-0
#define DFA_aCoF                                112      // 8 Bits, Bit 7-0
#define DFA_aCoU                                113      // 8 Bits, Bit 7-0
#define DFA_aCpLOG                              114      // uint8_t
#define DFA_aCpT                                115      // 8 Bits, Bit 7-0
#define DFA_aCpF                                116      // 8 Bits, Bit 7-0
#define DFA_aCpU                                117      // 8 Bits, Bit 7-0
#define DFA_ad01A                               119      // 8 Bits, Bit 7-0
#define DFA_ad01B                               120      // 8 Bits, Bit 7-0
#define DFA_ad01C                               121      // 8 Bits, Bit 7-0
#define DFA_ad01D                               122      // 8 Bits, Bit 7-0
#define DFA_ad01E                               123      // 8 Bits, Bit 7-0
#define DFA_ad01F                               124      // 8 Bits, Bit 7-0
#define DFA_ad01G                               125      // 8 Bits, Bit 7-0
#define DFA_ad01H                               126      // 8 Bits, Bit 7-0
#define DFA_ad01T                               127      // 8 Bits, Bit 7-0
#define DFA_ad01TBase                           128      // 2 Bits, Bit 7-6
#define     DFA_ad01TBaseMask 0xC0
#define     DFA_ad01TBaseShift 6
#define DFA_ad01TTime                           128      // 14 Bits, Bit 13-0
#define     DFA_ad01TTimeMask 0x3FFF
#define     DFA_ad01TTimeShift 0
#define DFA_az01o1Send                          130      // 8 Bits, Bit 7-0
#define DFA_az01o1Dpt1                          131      // 8 Bits, Bit 7-0
#define DFA_az01o1Dpt2                          131      // 8 Bits, Bit 7-0
#define DFA_az01o1Dpt5                          131      // uint8_t
#define DFA_az01o1Dpt5001                       131      // uint8_t
#define DFA_az01o1Dpt6                          131      // int8_t
#define DFA_az01o1Dpt7                          131      // uint16_t
#define DFA_az01o1Dpt8                          131      // int16_t
#define DFA_az01o1Dpt9                          131      // float (2 Byte)
#define DFA_az01o1Dpt12                         131      // uint32_t
#define DFA_az01o1Dpt13                         131      // int32_t
#define DFA_az01o1Dpt14                         131      // float (4 Byte)
#define DFA_az01o1Dpt17                         131      // 8 Bits, Bit 7-0
#define DFA_az01o1Dpt232                        131      // 24 Bits, Bit 31-8
#define     DFA_az01o1Dpt232Mask 0xFFFFFF00
#define     DFA_az01o1Dpt232Shift 8
#define DFA_az01o2Send                          135      // 8 Bits, Bit 7-0
#define DFA_az01o2Dpt1                          136      // 8 Bits, Bit 7-0
#define DFA_az01o2Dpt2                          136      // 8 Bits, Bit 7-0
#define DFA_az01o2Dpt5                          136      // uint8_t
#define DFA_az01o2Dpt5001                       136      // uint8_t
#define DFA_az01o2Dpt6                          136      // int8_t
#define DFA_az01o2Dpt7                          136      // uint16_t
#define DFA_az01o2Dpt8                          136      // int16_t
#define DFA_az01o2Dpt9                          136      // float (2 Byte)
#define DFA_az01o2Dpt12                         136      // uint32_t
#define DFA_az01o2Dpt13                         136      // int32_t
#define DFA_az01o2Dpt14                         136      // float (4 Byte)
#define DFA_az01o2Dpt17                         136      // 8 Bits, Bit 7-0
#define DFA_az01o2Dpt232                        136      // 24 Bits, Bit 31-8
#define     DFA_az01o2Dpt232Mask 0xFFFFFF00
#define     DFA_az01o2Dpt232Shift 8
#define DFA_az01o3Send                          140      // 8 Bits, Bit 7-0
#define DFA_az01o3Dpt1                          141      // 8 Bits, Bit 7-0
#define DFA_az01o3Dpt2                          141      // 8 Bits, Bit 7-0
#define DFA_az01o3Dpt5                          141      // uint8_t
#define DFA_az01o3Dpt5001                       141      // uint8_t
#define DFA_az01o3Dpt6                          141      // int8_t
#define DFA_az01o3Dpt7                          141      // uint16_t
#define DFA_az01o3Dpt8                          141      // int16_t
#define DFA_az01o3Dpt9                          141      // float (2 Byte)
#define DFA_az01o3Dpt12                         141      // uint32_t
#define DFA_az01o3Dpt13                         141      // int32_t
#define DFA_az01o3Dpt14                         141      // float (4 Byte)
#define DFA_az01o3Dpt17                         141      // 8 Bits, Bit 7-0
#define DFA_az01o3Dpt232                        141      // 24 Bits, Bit 31-8
#define     DFA_az01o3Dpt232Mask 0xFFFFFF00
#define     DFA_az01o3Dpt232Shift 8
#define DFA_az01o4Send                          145      // 8 Bits, Bit 7-0
#define DFA_az01o4Dpt1                          146      // 8 Bits, Bit 7-0
#define DFA_az01o4Dpt2                          146      // 8 Bits, Bit 7-0
#define DFA_az01o4Dpt5                          146      // uint8_t
#define DFA_az01o4Dpt5001                       146      // uint8_t
#define DFA_az01o4Dpt6                          146      // int8_t
#define DFA_az01o4Dpt7                          146      // uint16_t
#define DFA_az01o4Dpt8                          146      // int16_t
#define DFA_az01o4Dpt9                          146      // float (2 Byte)
#define DFA_az01o4Dpt12                         146      // uint32_t
#define DFA_az01o4Dpt13                         146      // int32_t
#define DFA_az01o4Dpt14                         146      // float (4 Byte)
#define DFA_az01o4Dpt16                         146      // char*, 14 Byte
#define     DFA_az01o4Dpt16Length 14
#define DFA_az01o4Dpt17                         146      // 8 Bits, Bit 7-0
#define DFA_az01o4Dpt232                        146      // 24 Bits, Bit 31-8
#define     DFA_az01o4Dpt232Mask 0xFFFFFF00
#define     DFA_az01o4Dpt232Shift 8
#define DFA_ad02A                               161      // 8 Bits, Bit 7-0
#define DFA_ad02B                               162      // 8 Bits, Bit 7-0
#define DFA_ad02C                               163      // 8 Bits, Bit 7-0
#define DFA_ad02D                               164      // 8 Bits, Bit 7-0
#define DFA_ad02E                               165      // 8 Bits, Bit 7-0
#define DFA_ad02F                               166      // 8 Bits, Bit 7-0
#define DFA_ad02G                               167      // 8 Bits, Bit 7-0
#define DFA_ad02H                               168      // 8 Bits, Bit 7-0
#define DFA_ad02T                               169      // 8 Bits, Bit 7-0
#define DFA_ad02TBase                           170      // 2 Bits, Bit 7-6
#define     DFA_ad02TBaseMask 0xC0
#define     DFA_ad02TBaseShift 6
#define DFA_ad02TTime                           170      // 14 Bits, Bit 13-0
#define     DFA_ad02TTimeMask 0x3FFF
#define     DFA_ad02TTimeShift 0
#define DFA_az02o1Send                          172      // 8 Bits, Bit 7-0
#define DFA_az02o1Dpt1                          173      // 8 Bits, Bit 7-0
#define DFA_az02o1Dpt2                          173      // 8 Bits, Bit 7-0
#define DFA_az02o1Dpt5                          173      // uint8_t
#define DFA_az02o1Dpt5001                       173      // uint8_t
#define DFA_az02o1Dpt6                          173      // int8_t
#define DFA_az02o1Dpt7                          173      // uint16_t
#define DFA_az02o1Dpt8                          173      // int16_t
#define DFA_az02o1Dpt9                          173      // float (2 Byte)
#define DFA_az02o1Dpt12                         173      // uint32_t
#define DFA_az02o1Dpt13                         173      // int32_t
#define DFA_az02o1Dpt14                         173      // float (4 Byte)
#define DFA_az02o1Dpt17                         173      // 8 Bits, Bit 7-0
#define DFA_az02o1Dpt232                        173      // 24 Bits, Bit 31-8
#define     DFA_az02o1Dpt232Mask 0xFFFFFF00
#define     DFA_az02o1Dpt232Shift 8
#define DFA_az02o2Send                          177      // 8 Bits, Bit 7-0
#define DFA_az02o2Dpt1                          178      // 8 Bits, Bit 7-0
#define DFA_az02o2Dpt2                          178      // 8 Bits, Bit 7-0
#define DFA_az02o2Dpt5                          178      // uint8_t
#define DFA_az02o2Dpt5001                       178      // uint8_t
#define DFA_az02o2Dpt6                          178      // int8_t
#define DFA_az02o2Dpt7                          178      // uint16_t
#define DFA_az02o2Dpt8                          178      // int16_t
#define DFA_az02o2Dpt9                          178      // float (2 Byte)
#define DFA_az02o2Dpt12                         178      // uint32_t
#define DFA_az02o2Dpt13                         178      // int32_t
#define DFA_az02o2Dpt14                         178      // float (4 Byte)
#define DFA_az02o2Dpt17                         178      // 8 Bits, Bit 7-0
#define DFA_az02o2Dpt232                        178      // 24 Bits, Bit 31-8
#define     DFA_az02o2Dpt232Mask 0xFFFFFF00
#define     DFA_az02o2Dpt232Shift 8
#define DFA_az02o3Send                          182      // 8 Bits, Bit 7-0
#define DFA_az02o3Dpt1                          183      // 8 Bits, Bit 7-0
#define DFA_az02o3Dpt2                          183      // 8 Bits, Bit 7-0
#define DFA_az02o3Dpt5                          183      // uint8_t
#define DFA_az02o3Dpt5001                       183      // uint8_t
#define DFA_az02o3Dpt6                          183      // int8_t
#define DFA_az02o3Dpt7                          183      // uint16_t
#define DFA_az02o3Dpt8                          183      // int16_t
#define DFA_az02o3Dpt9                          183      // float (2 Byte)
#define DFA_az02o3Dpt12                         183      // uint32_t
#define DFA_az02o3Dpt13                         183      // int32_t
#define DFA_az02o3Dpt14                         183      // float (4 Byte)
#define DFA_az02o3Dpt17                         183      // 8 Bits, Bit 7-0
#define DFA_az02o3Dpt232                        183      // 24 Bits, Bit 31-8
#define     DFA_az02o3Dpt232Mask 0xFFFFFF00
#define     DFA_az02o3Dpt232Shift 8
#define DFA_az02o4Send                          187      // 8 Bits, Bit 7-0
#define DFA_az02o4Dpt1                          188      // 8 Bits, Bit 7-0
#define DFA_az02o4Dpt2                          188      // 8 Bits, Bit 7-0
#define DFA_az02o4Dpt5                          188      // uint8_t
#define DFA_az02o4Dpt5001                       188      // uint8_t
#define DFA_az02o4Dpt6                          188      // int8_t
#define DFA_az02o4Dpt7                          188      // uint16_t
#define DFA_az02o4Dpt8                          188      // int16_t
#define DFA_az02o4Dpt9                          188      // float (2 Byte)
#define DFA_az02o4Dpt12                         188      // uint32_t
#define DFA_az02o4Dpt13                         188      // int32_t
#define DFA_az02o4Dpt14                         188      // float (4 Byte)
#define DFA_az02o4Dpt16                         188      // char*, 14 Byte
#define     DFA_az02o4Dpt16Length 14
#define DFA_az02o4Dpt17                         188      // 8 Bits, Bit 7-0
#define DFA_az02o4Dpt232                        188      // 24 Bits, Bit 31-8
#define     DFA_az02o4Dpt232Mask 0xFFFFFF00
#define     DFA_az02o4Dpt232Shift 8
#define DFA_ad03A                               203      // 8 Bits, Bit 7-0
#define DFA_ad03B                               204      // 8 Bits, Bit 7-0
#define DFA_ad03C                               205      // 8 Bits, Bit 7-0
#define DFA_ad03D                               206      // 8 Bits, Bit 7-0
#define DFA_ad03E                               207      // 8 Bits, Bit 7-0
#define DFA_ad03F                               208      // 8 Bits, Bit 7-0
#define DFA_ad03G                               209      // 8 Bits, Bit 7-0
#define DFA_ad03H                               210      // 8 Bits, Bit 7-0
#define DFA_ad03T                               211      // 8 Bits, Bit 7-0
#define DFA_ad03TBase                           212      // 2 Bits, Bit 7-6
#define     DFA_ad03TBaseMask 0xC0
#define     DFA_ad03TBaseShift 6
#define DFA_ad03TTime                           212      // 14 Bits, Bit 13-0
#define     DFA_ad03TTimeMask 0x3FFF
#define     DFA_ad03TTimeShift 0
#define DFA_az03o1Send                          214      // 8 Bits, Bit 7-0
#define DFA_az03o1Dpt1                          215      // 8 Bits, Bit 7-0
#define DFA_az03o1Dpt2                          215      // 8 Bits, Bit 7-0
#define DFA_az03o1Dpt5                          215      // uint8_t
#define DFA_az03o1Dpt5001                       215      // uint8_t
#define DFA_az03o1Dpt6                          215      // int8_t
#define DFA_az03o1Dpt7                          215      // uint16_t
#define DFA_az03o1Dpt8                          215      // int16_t
#define DFA_az03o1Dpt9                          215      // float (2 Byte)
#define DFA_az03o1Dpt12                         215      // uint32_t
#define DFA_az03o1Dpt13                         215      // int32_t
#define DFA_az03o1Dpt14                         215      // float (4 Byte)
#define DFA_az03o1Dpt17                         215      // 8 Bits, Bit 7-0
#define DFA_az03o1Dpt232                        215      // 24 Bits, Bit 31-8
#define     DFA_az03o1Dpt232Mask 0xFFFFFF00
#define     DFA_az03o1Dpt232Shift 8
#define DFA_az03o2Send                          219      // 8 Bits, Bit 7-0
#define DFA_az03o2Dpt1                          220      // 8 Bits, Bit 7-0
#define DFA_az03o2Dpt2                          220      // 8 Bits, Bit 7-0
#define DFA_az03o2Dpt5                          220      // uint8_t
#define DFA_az03o2Dpt5001                       220      // uint8_t
#define DFA_az03o2Dpt6                          220      // int8_t
#define DFA_az03o2Dpt7                          220      // uint16_t
#define DFA_az03o2Dpt8                          220      // int16_t
#define DFA_az03o2Dpt9                          220      // float (2 Byte)
#define DFA_az03o2Dpt12                         220      // uint32_t
#define DFA_az03o2Dpt13                         220      // int32_t
#define DFA_az03o2Dpt14                         220      // float (4 Byte)
#define DFA_az03o2Dpt17                         220      // 8 Bits, Bit 7-0
#define DFA_az03o2Dpt232                        220      // 24 Bits, Bit 31-8
#define     DFA_az03o2Dpt232Mask 0xFFFFFF00
#define     DFA_az03o2Dpt232Shift 8
#define DFA_az03o3Send                          224      // 8 Bits, Bit 7-0
#define DFA_az03o3Dpt1                          225      // 8 Bits, Bit 7-0
#define DFA_az03o3Dpt2                          225      // 8 Bits, Bit 7-0
#define DFA_az03o3Dpt5                          225      // uint8_t
#define DFA_az03o3Dpt5001                       225      // uint8_t
#define DFA_az03o3Dpt6                          225      // int8_t
#define DFA_az03o3Dpt7                          225      // uint16_t
#define DFA_az03o3Dpt8                          225      // int16_t
#define DFA_az03o3Dpt9                          225      // float (2 Byte)
#define DFA_az03o3Dpt12                         225      // uint32_t
#define DFA_az03o3Dpt13                         225      // int32_t
#define DFA_az03o3Dpt14                         225      // float (4 Byte)
#define DFA_az03o3Dpt17                         225      // 8 Bits, Bit 7-0
#define DFA_az03o3Dpt232                        225      // 24 Bits, Bit 31-8
#define     DFA_az03o3Dpt232Mask 0xFFFFFF00
#define     DFA_az03o3Dpt232Shift 8
#define DFA_az03o4Send                          229      // 8 Bits, Bit 7-0
#define DFA_az03o4Dpt1                          230      // 8 Bits, Bit 7-0
#define DFA_az03o4Dpt2                          230      // 8 Bits, Bit 7-0
#define DFA_az03o4Dpt5                          230      // uint8_t
#define DFA_az03o4Dpt5001                       230      // uint8_t
#define DFA_az03o4Dpt6                          230      // int8_t
#define DFA_az03o4Dpt7                          230      // uint16_t
#define DFA_az03o4Dpt8                          230      // int16_t
#define DFA_az03o4Dpt9                          230      // float (2 Byte)
#define DFA_az03o4Dpt12                         230      // uint32_t
#define DFA_az03o4Dpt13                         230      // int32_t
#define DFA_az03o4Dpt14                         230      // float (4 Byte)
#define DFA_az03o4Dpt16                         230      // char*, 14 Byte
#define     DFA_az03o4Dpt16Length 14
#define DFA_az03o4Dpt17                         230      // 8 Bits, Bit 7-0
#define DFA_az03o4Dpt232                        230      // 24 Bits, Bit 31-8
#define     DFA_az03o4Dpt232Mask 0xFFFFFF00
#define     DFA_az03o4Dpt232Shift 8
#define DFA_ad04A                               245      // 8 Bits, Bit 7-0
#define DFA_ad04B                               246      // 8 Bits, Bit 7-0
#define DFA_ad04C                               247      // 8 Bits, Bit 7-0
#define DFA_ad04D                               248      // 8 Bits, Bit 7-0
#define DFA_ad04E                               249      // 8 Bits, Bit 7-0
#define DFA_ad04F                               250      // 8 Bits, Bit 7-0
#define DFA_ad04G                               251      // 8 Bits, Bit 7-0
#define DFA_ad04H                               252      // 8 Bits, Bit 7-0
#define DFA_ad04T                               253      // 8 Bits, Bit 7-0
#define DFA_ad04TBase                           254      // 2 Bits, Bit 7-6
#define     DFA_ad04TBaseMask 0xC0
#define     DFA_ad04TBaseShift 6
#define DFA_ad04TTime                           254      // 14 Bits, Bit 13-0
#define     DFA_ad04TTimeMask 0x3FFF
#define     DFA_ad04TTimeShift 0
#define DFA_az04o1Send                          256      // 8 Bits, Bit 7-0
#define DFA_az04o1Dpt1                          257      // 8 Bits, Bit 7-0
#define DFA_az04o1Dpt2                          257      // 8 Bits, Bit 7-0
#define DFA_az04o1Dpt5                          257      // uint8_t
#define DFA_az04o1Dpt5001                       257      // uint8_t
#define DFA_az04o1Dpt6                          257      // int8_t
#define DFA_az04o1Dpt7                          257      // uint16_t
#define DFA_az04o1Dpt8                          257      // int16_t
#define DFA_az04o1Dpt9                          257      // float (2 Byte)
#define DFA_az04o1Dpt12                         257      // uint32_t
#define DFA_az04o1Dpt13                         257      // int32_t
#define DFA_az04o1Dpt14                         257      // float (4 Byte)
#define DFA_az04o1Dpt17                         257      // 8 Bits, Bit 7-0
#define DFA_az04o1Dpt232                        257      // 24 Bits, Bit 31-8
#define     DFA_az04o1Dpt232Mask 0xFFFFFF00
#define     DFA_az04o1Dpt232Shift 8
#define DFA_az04o2Send                          261      // 8 Bits, Bit 7-0
#define DFA_az04o2Dpt1                          262      // 8 Bits, Bit 7-0
#define DFA_az04o2Dpt2                          262      // 8 Bits, Bit 7-0
#define DFA_az04o2Dpt5                          262      // uint8_t
#define DFA_az04o2Dpt5001                       262      // uint8_t
#define DFA_az04o2Dpt6                          262      // int8_t
#define DFA_az04o2Dpt7                          262      // uint16_t
#define DFA_az04o2Dpt8                          262      // int16_t
#define DFA_az04o2Dpt9                          262      // float (2 Byte)
#define DFA_az04o2Dpt12                         262      // uint32_t
#define DFA_az04o2Dpt13                         262      // int32_t
#define DFA_az04o2Dpt14                         262      // float (4 Byte)
#define DFA_az04o2Dpt17                         262      // 8 Bits, Bit 7-0
#define DFA_az04o2Dpt232                        262      // 24 Bits, Bit 31-8
#define     DFA_az04o2Dpt232Mask 0xFFFFFF00
#define     DFA_az04o2Dpt232Shift 8
#define DFA_az04o3Send                          266      // 8 Bits, Bit 7-0
#define DFA_az04o3Dpt1                          267      // 8 Bits, Bit 7-0
#define DFA_az04o3Dpt2                          267      // 8 Bits, Bit 7-0
#define DFA_az04o3Dpt5                          267      // uint8_t
#define DFA_az04o3Dpt5001                       267      // uint8_t
#define DFA_az04o3Dpt6                          267      // int8_t
#define DFA_az04o3Dpt7                          267      // uint16_t
#define DFA_az04o3Dpt8                          267      // int16_t
#define DFA_az04o3Dpt9                          267      // float (2 Byte)
#define DFA_az04o3Dpt12                         267      // uint32_t
#define DFA_az04o3Dpt13                         267      // int32_t
#define DFA_az04o3Dpt14                         267      // float (4 Byte)
#define DFA_az04o3Dpt17                         267      // 8 Bits, Bit 7-0
#define DFA_az04o3Dpt232                        267      // 24 Bits, Bit 31-8
#define     DFA_az04o3Dpt232Mask 0xFFFFFF00
#define     DFA_az04o3Dpt232Shift 8
#define DFA_az04o4Send                          271      // 8 Bits, Bit 7-0
#define DFA_az04o4Dpt1                          272      // 8 Bits, Bit 7-0
#define DFA_az04o4Dpt2                          272      // 8 Bits, Bit 7-0
#define DFA_az04o4Dpt5                          272      // uint8_t
#define DFA_az04o4Dpt5001                       272      // uint8_t
#define DFA_az04o4Dpt6                          272      // int8_t
#define DFA_az04o4Dpt7                          272      // uint16_t
#define DFA_az04o4Dpt8                          272      // int16_t
#define DFA_az04o4Dpt9                          272      // float (2 Byte)
#define DFA_az04o4Dpt12                         272      // uint32_t
#define DFA_az04o4Dpt13                         272      // int32_t
#define DFA_az04o4Dpt14                         272      // float (4 Byte)
#define DFA_az04o4Dpt16                         272      // char*, 14 Byte
#define     DFA_az04o4Dpt16Length 14
#define DFA_az04o4Dpt17                         272      // 8 Bits, Bit 7-0
#define DFA_az04o4Dpt232                        272      // 24 Bits, Bit 31-8
#define     DFA_az04o4Dpt232Mask 0xFFFFFF00
#define     DFA_az04o4Dpt232Shift 8
#define DFA_ad05A                               287      // 8 Bits, Bit 7-0
#define DFA_ad05B                               288      // 8 Bits, Bit 7-0
#define DFA_ad05C                               289      // 8 Bits, Bit 7-0
#define DFA_ad05D                               290      // 8 Bits, Bit 7-0
#define DFA_ad05E                               291      // 8 Bits, Bit 7-0
#define DFA_ad05F                               292      // 8 Bits, Bit 7-0
#define DFA_ad05G                               293      // 8 Bits, Bit 7-0
#define DFA_ad05H                               294      // 8 Bits, Bit 7-0
#define DFA_ad05T                               295      // 8 Bits, Bit 7-0
#define DFA_ad05TBase                           296      // 2 Bits, Bit 7-6
#define     DFA_ad05TBaseMask 0xC0
#define     DFA_ad05TBaseShift 6
#define DFA_ad05TTime                           296      // 14 Bits, Bit 13-0
#define     DFA_ad05TTimeMask 0x3FFF
#define     DFA_ad05TTimeShift 0
#define DFA_az05o1Send                          298      // 8 Bits, Bit 7-0
#define DFA_az05o1Dpt1                          299      // 8 Bits, Bit 7-0
#define DFA_az05o1Dpt2                          299      // 8 Bits, Bit 7-0
#define DFA_az05o1Dpt5                          299      // uint8_t
#define DFA_az05o1Dpt5001                       299      // uint8_t
#define DFA_az05o1Dpt6                          299      // int8_t
#define DFA_az05o1Dpt7                          299      // uint16_t
#define DFA_az05o1Dpt8                          299      // int16_t
#define DFA_az05o1Dpt9                          299      // float (2 Byte)
#define DFA_az05o1Dpt12                         299      // uint32_t
#define DFA_az05o1Dpt13                         299      // int32_t
#define DFA_az05o1Dpt14                         299      // float (4 Byte)
#define DFA_az05o1Dpt17                         299      // 8 Bits, Bit 7-0
#define DFA_az05o1Dpt232                        299      // 24 Bits, Bit 31-8
#define     DFA_az05o1Dpt232Mask 0xFFFFFF00
#define     DFA_az05o1Dpt232Shift 8
#define DFA_az05o2Send                          303      // 8 Bits, Bit 7-0
#define DFA_az05o2Dpt1                          304      // 8 Bits, Bit 7-0
#define DFA_az05o2Dpt2                          304      // 8 Bits, Bit 7-0
#define DFA_az05o2Dpt5                          304      // uint8_t
#define DFA_az05o2Dpt5001                       304      // uint8_t
#define DFA_az05o2Dpt6                          304      // int8_t
#define DFA_az05o2Dpt7                          304      // uint16_t
#define DFA_az05o2Dpt8                          304      // int16_t
#define DFA_az05o2Dpt9                          304      // float (2 Byte)
#define DFA_az05o2Dpt12                         304      // uint32_t
#define DFA_az05o2Dpt13                         304      // int32_t
#define DFA_az05o2Dpt14                         304      // float (4 Byte)
#define DFA_az05o2Dpt17                         304      // 8 Bits, Bit 7-0
#define DFA_az05o2Dpt232                        304      // 24 Bits, Bit 31-8
#define     DFA_az05o2Dpt232Mask 0xFFFFFF00
#define     DFA_az05o2Dpt232Shift 8
#define DFA_az05o3Send                          308      // 8 Bits, Bit 7-0
#define DFA_az05o3Dpt1                          309      // 8 Bits, Bit 7-0
#define DFA_az05o3Dpt2                          309      // 8 Bits, Bit 7-0
#define DFA_az05o3Dpt5                          309      // uint8_t
#define DFA_az05o3Dpt5001                       309      // uint8_t
#define DFA_az05o3Dpt6                          309      // int8_t
#define DFA_az05o3Dpt7                          309      // uint16_t
#define DFA_az05o3Dpt8                          309      // int16_t
#define DFA_az05o3Dpt9                          309      // float (2 Byte)
#define DFA_az05o3Dpt12                         309      // uint32_t
#define DFA_az05o3Dpt13                         309      // int32_t
#define DFA_az05o3Dpt14                         309      // float (4 Byte)
#define DFA_az05o3Dpt17                         309      // 8 Bits, Bit 7-0
#define DFA_az05o3Dpt232                        309      // 24 Bits, Bit 31-8
#define     DFA_az05o3Dpt232Mask 0xFFFFFF00
#define     DFA_az05o3Dpt232Shift 8
#define DFA_az05o4Send                          313      // 8 Bits, Bit 7-0
#define DFA_az05o4Dpt1                          314      // 8 Bits, Bit 7-0
#define DFA_az05o4Dpt2                          314      // 8 Bits, Bit 7-0
#define DFA_az05o4Dpt5                          314      // uint8_t
#define DFA_az05o4Dpt5001                       314      // uint8_t
#define DFA_az05o4Dpt6                          314      // int8_t
#define DFA_az05o4Dpt7                          314      // uint16_t
#define DFA_az05o4Dpt8                          314      // int16_t
#define DFA_az05o4Dpt9                          314      // float (2 Byte)
#define DFA_az05o4Dpt12                         314      // uint32_t
#define DFA_az05o4Dpt13                         314      // int32_t
#define DFA_az05o4Dpt14                         314      // float (4 Byte)
#define DFA_az05o4Dpt16                         314      // char*, 14 Byte
#define     DFA_az05o4Dpt16Length 14
#define DFA_az05o4Dpt17                         314      // 8 Bits, Bit 7-0
#define DFA_az05o4Dpt232                        314      // 24 Bits, Bit 31-8
#define     DFA_az05o4Dpt232Mask 0xFFFFFF00
#define     DFA_az05o4Dpt232Shift 8
#define DFA_ad06A                               329      // 8 Bits, Bit 7-0
#define DFA_ad06B                               330      // 8 Bits, Bit 7-0
#define DFA_ad06C                               331      // 8 Bits, Bit 7-0
#define DFA_ad06D                               332      // 8 Bits, Bit 7-0
#define DFA_ad06E                               333      // 8 Bits, Bit 7-0
#define DFA_ad06F                               334      // 8 Bits, Bit 7-0
#define DFA_ad06G                               335      // 8 Bits, Bit 7-0
#define DFA_ad06H                               336      // 8 Bits, Bit 7-0
#define DFA_ad06T                               337      // 8 Bits, Bit 7-0
#define DFA_ad06TBase                           338      // 2 Bits, Bit 7-6
#define     DFA_ad06TBaseMask 0xC0
#define     DFA_ad06TBaseShift 6
#define DFA_ad06TTime                           338      // 14 Bits, Bit 13-0
#define     DFA_ad06TTimeMask 0x3FFF
#define     DFA_ad06TTimeShift 0
#define DFA_az06o1Send                          340      // 8 Bits, Bit 7-0
#define DFA_az06o1Dpt1                          341      // 8 Bits, Bit 7-0
#define DFA_az06o1Dpt2                          341      // 8 Bits, Bit 7-0
#define DFA_az06o1Dpt5                          341      // uint8_t
#define DFA_az06o1Dpt5001                       341      // uint8_t
#define DFA_az06o1Dpt6                          341      // int8_t
#define DFA_az06o1Dpt7                          341      // uint16_t
#define DFA_az06o1Dpt8                          341      // int16_t
#define DFA_az06o1Dpt9                          341      // float (2 Byte)
#define DFA_az06o1Dpt12                         341      // uint32_t
#define DFA_az06o1Dpt13                         341      // int32_t
#define DFA_az06o1Dpt14                         341      // float (4 Byte)
#define DFA_az06o1Dpt17                         341      // 8 Bits, Bit 7-0
#define DFA_az06o1Dpt232                        341      // 24 Bits, Bit 31-8
#define     DFA_az06o1Dpt232Mask 0xFFFFFF00
#define     DFA_az06o1Dpt232Shift 8
#define DFA_az06o2Send                          345      // 8 Bits, Bit 7-0
#define DFA_az06o2Dpt1                          346      // 8 Bits, Bit 7-0
#define DFA_az06o2Dpt2                          346      // 8 Bits, Bit 7-0
#define DFA_az06o2Dpt5                          346      // uint8_t
#define DFA_az06o2Dpt5001                       346      // uint8_t
#define DFA_az06o2Dpt6                          346      // int8_t
#define DFA_az06o2Dpt7                          346      // uint16_t
#define DFA_az06o2Dpt8                          346      // int16_t
#define DFA_az06o2Dpt9                          346      // float (2 Byte)
#define DFA_az06o2Dpt12                         346      // uint32_t
#define DFA_az06o2Dpt13                         346      // int32_t
#define DFA_az06o2Dpt14                         346      // float (4 Byte)
#define DFA_az06o2Dpt17                         346      // 8 Bits, Bit 7-0
#define DFA_az06o2Dpt232                        346      // 24 Bits, Bit 31-8
#define     DFA_az06o2Dpt232Mask 0xFFFFFF00
#define     DFA_az06o2Dpt232Shift 8
#define DFA_az06o3Send                          350      // 8 Bits, Bit 7-0
#define DFA_az06o3Dpt1                          351      // 8 Bits, Bit 7-0
#define DFA_az06o3Dpt2                          351      // 8 Bits, Bit 7-0
#define DFA_az06o3Dpt5                          351      // uint8_t
#define DFA_az06o3Dpt5001                       351      // uint8_t
#define DFA_az06o3Dpt6                          351      // int8_t
#define DFA_az06o3Dpt7                          351      // uint16_t
#define DFA_az06o3Dpt8                          351      // int16_t
#define DFA_az06o3Dpt9                          351      // float (2 Byte)
#define DFA_az06o3Dpt12                         351      // uint32_t
#define DFA_az06o3Dpt13                         351      // int32_t
#define DFA_az06o3Dpt14                         351      // float (4 Byte)
#define DFA_az06o3Dpt17                         351      // 8 Bits, Bit 7-0
#define DFA_az06o3Dpt232                        351      // 24 Bits, Bit 31-8
#define     DFA_az06o3Dpt232Mask 0xFFFFFF00
#define     DFA_az06o3Dpt232Shift 8
#define DFA_az06o4Send                          355      // 8 Bits, Bit 7-0
#define DFA_az06o4Dpt1                          356      // 8 Bits, Bit 7-0
#define DFA_az06o4Dpt2                          356      // 8 Bits, Bit 7-0
#define DFA_az06o4Dpt5                          356      // uint8_t
#define DFA_az06o4Dpt5001                       356      // uint8_t
#define DFA_az06o4Dpt6                          356      // int8_t
#define DFA_az06o4Dpt7                          356      // uint16_t
#define DFA_az06o4Dpt8                          356      // int16_t
#define DFA_az06o4Dpt9                          356      // float (2 Byte)
#define DFA_az06o4Dpt12                         356      // uint32_t
#define DFA_az06o4Dpt13                         356      // int32_t
#define DFA_az06o4Dpt14                         356      // float (4 Byte)
#define DFA_az06o4Dpt16                         356      // char*, 14 Byte
#define     DFA_az06o4Dpt16Length 14
#define DFA_az06o4Dpt17                         356      // 8 Bits, Bit 7-0
#define DFA_az06o4Dpt232                        356      // 24 Bits, Bit 31-8
#define     DFA_az06o4Dpt232Mask 0xFFFFFF00
#define     DFA_az06o4Dpt232Shift 8
#define DFA_ad07A                               371      // 8 Bits, Bit 7-0
#define DFA_ad07B                               372      // 8 Bits, Bit 7-0
#define DFA_ad07C                               373      // 8 Bits, Bit 7-0
#define DFA_ad07D                               374      // 8 Bits, Bit 7-0
#define DFA_ad07E                               375      // 8 Bits, Bit 7-0
#define DFA_ad07F                               376      // 8 Bits, Bit 7-0
#define DFA_ad07G                               377      // 8 Bits, Bit 7-0
#define DFA_ad07H                               378      // 8 Bits, Bit 7-0
#define DFA_ad07T                               379      // 8 Bits, Bit 7-0
#define DFA_ad07TBase                           380      // 2 Bits, Bit 7-6
#define     DFA_ad07TBaseMask 0xC0
#define     DFA_ad07TBaseShift 6
#define DFA_ad07TTime                           380      // 14 Bits, Bit 13-0
#define     DFA_ad07TTimeMask 0x3FFF
#define     DFA_ad07TTimeShift 0
#define DFA_az07o1Send                          382      // 8 Bits, Bit 7-0
#define DFA_az07o1Dpt1                          383      // 8 Bits, Bit 7-0
#define DFA_az07o1Dpt2                          383      // 8 Bits, Bit 7-0
#define DFA_az07o1Dpt5                          383      // uint8_t
#define DFA_az07o1Dpt5001                       383      // uint8_t
#define DFA_az07o1Dpt6                          383      // int8_t
#define DFA_az07o1Dpt7                          383      // uint16_t
#define DFA_az07o1Dpt8                          383      // int16_t
#define DFA_az07o1Dpt9                          383      // float (2 Byte)
#define DFA_az07o1Dpt12                         383      // uint32_t
#define DFA_az07o1Dpt13                         383      // int32_t
#define DFA_az07o1Dpt14                         383      // float (4 Byte)
#define DFA_az07o1Dpt17                         383      // 8 Bits, Bit 7-0
#define DFA_az07o1Dpt232                        383      // 24 Bits, Bit 31-8
#define     DFA_az07o1Dpt232Mask 0xFFFFFF00
#define     DFA_az07o1Dpt232Shift 8
#define DFA_az07o2Send                          387      // 8 Bits, Bit 7-0
#define DFA_az07o2Dpt1                          388      // 8 Bits, Bit 7-0
#define DFA_az07o2Dpt2                          388      // 8 Bits, Bit 7-0
#define DFA_az07o2Dpt5                          388      // uint8_t
#define DFA_az07o2Dpt5001                       388      // uint8_t
#define DFA_az07o2Dpt6                          388      // int8_t
#define DFA_az07o2Dpt7                          388      // uint16_t
#define DFA_az07o2Dpt8                          388      // int16_t
#define DFA_az07o2Dpt9                          388      // float (2 Byte)
#define DFA_az07o2Dpt12                         388      // uint32_t
#define DFA_az07o2Dpt13                         388      // int32_t
#define DFA_az07o2Dpt14                         388      // float (4 Byte)
#define DFA_az07o2Dpt17                         388      // 8 Bits, Bit 7-0
#define DFA_az07o2Dpt232                        388      // 24 Bits, Bit 31-8
#define     DFA_az07o2Dpt232Mask 0xFFFFFF00
#define     DFA_az07o2Dpt232Shift 8
#define DFA_az07o3Send                          392      // 8 Bits, Bit 7-0
#define DFA_az07o3Dpt1                          393      // 8 Bits, Bit 7-0
#define DFA_az07o3Dpt2                          393      // 8 Bits, Bit 7-0
#define DFA_az07o3Dpt5                          393      // uint8_t
#define DFA_az07o3Dpt5001                       393      // uint8_t
#define DFA_az07o3Dpt6                          393      // int8_t
#define DFA_az07o3Dpt7                          393      // uint16_t
#define DFA_az07o3Dpt8                          393      // int16_t
#define DFA_az07o3Dpt9                          393      // float (2 Byte)
#define DFA_az07o3Dpt12                         393      // uint32_t
#define DFA_az07o3Dpt13                         393      // int32_t
#define DFA_az07o3Dpt14                         393      // float (4 Byte)
#define DFA_az07o3Dpt17                         393      // 8 Bits, Bit 7-0
#define DFA_az07o3Dpt232                        393      // 24 Bits, Bit 31-8
#define     DFA_az07o3Dpt232Mask 0xFFFFFF00
#define     DFA_az07o3Dpt232Shift 8
#define DFA_az07o4Send                          397      // 8 Bits, Bit 7-0
#define DFA_az07o4Dpt1                          398      // 8 Bits, Bit 7-0
#define DFA_az07o4Dpt2                          398      // 8 Bits, Bit 7-0
#define DFA_az07o4Dpt5                          398      // uint8_t
#define DFA_az07o4Dpt5001                       398      // uint8_t
#define DFA_az07o4Dpt6                          398      // int8_t
#define DFA_az07o4Dpt7                          398      // uint16_t
#define DFA_az07o4Dpt8                          398      // int16_t
#define DFA_az07o4Dpt9                          398      // float (2 Byte)
#define DFA_az07o4Dpt12                         398      // uint32_t
#define DFA_az07o4Dpt13                         398      // int32_t
#define DFA_az07o4Dpt14                         398      // float (4 Byte)
#define DFA_az07o4Dpt16                         398      // char*, 14 Byte
#define     DFA_az07o4Dpt16Length 14
#define DFA_az07o4Dpt17                         398      // 8 Bits, Bit 7-0
#define DFA_az07o4Dpt232                        398      // 24 Bits, Bit 31-8
#define     DFA_az07o4Dpt232Mask 0xFFFFFF00
#define     DFA_az07o4Dpt232Shift 8
#define DFA_ad08A                               413      // 8 Bits, Bit 7-0
#define DFA_ad08B                               414      // 8 Bits, Bit 7-0
#define DFA_ad08C                               415      // 8 Bits, Bit 7-0
#define DFA_ad08D                               416      // 8 Bits, Bit 7-0
#define DFA_ad08E                               417      // 8 Bits, Bit 7-0
#define DFA_ad08F                               418      // 8 Bits, Bit 7-0
#define DFA_ad08G                               419      // 8 Bits, Bit 7-0
#define DFA_ad08H                               420      // 8 Bits, Bit 7-0
#define DFA_ad08T                               421      // 8 Bits, Bit 7-0
#define DFA_ad08TBase                           422      // 2 Bits, Bit 7-6
#define     DFA_ad08TBaseMask 0xC0
#define     DFA_ad08TBaseShift 6
#define DFA_ad08TTime                           422      // 14 Bits, Bit 13-0
#define     DFA_ad08TTimeMask 0x3FFF
#define     DFA_ad08TTimeShift 0
#define DFA_az08o1Send                          424      // 8 Bits, Bit 7-0
#define DFA_az08o1Dpt1                          425      // 8 Bits, Bit 7-0
#define DFA_az08o1Dpt2                          425      // 8 Bits, Bit 7-0
#define DFA_az08o1Dpt5                          425      // uint8_t
#define DFA_az08o1Dpt5001                       425      // uint8_t
#define DFA_az08o1Dpt6                          425      // int8_t
#define DFA_az08o1Dpt7                          425      // uint16_t
#define DFA_az08o1Dpt8                          425      // int16_t
#define DFA_az08o1Dpt9                          425      // float (2 Byte)
#define DFA_az08o1Dpt12                         425      // uint32_t
#define DFA_az08o1Dpt13                         425      // int32_t
#define DFA_az08o1Dpt14                         425      // float (4 Byte)
#define DFA_az08o1Dpt17                         425      // 8 Bits, Bit 7-0
#define DFA_az08o1Dpt232                        425      // 24 Bits, Bit 31-8
#define     DFA_az08o1Dpt232Mask 0xFFFFFF00
#define     DFA_az08o1Dpt232Shift 8
#define DFA_az08o2Send                          429      // 8 Bits, Bit 7-0
#define DFA_az08o2Dpt1                          430      // 8 Bits, Bit 7-0
#define DFA_az08o2Dpt2                          430      // 8 Bits, Bit 7-0
#define DFA_az08o2Dpt5                          430      // uint8_t
#define DFA_az08o2Dpt5001                       430      // uint8_t
#define DFA_az08o2Dpt6                          430      // int8_t
#define DFA_az08o2Dpt7                          430      // uint16_t
#define DFA_az08o2Dpt8                          430      // int16_t
#define DFA_az08o2Dpt9                          430      // float (2 Byte)
#define DFA_az08o2Dpt12                         430      // uint32_t
#define DFA_az08o2Dpt13                         430      // int32_t
#define DFA_az08o2Dpt14                         430      // float (4 Byte)
#define DFA_az08o2Dpt17                         430      // 8 Bits, Bit 7-0
#define DFA_az08o2Dpt232                        430      // 24 Bits, Bit 31-8
#define     DFA_az08o2Dpt232Mask 0xFFFFFF00
#define     DFA_az08o2Dpt232Shift 8
#define DFA_az08o3Send                          434      // 8 Bits, Bit 7-0
#define DFA_az08o3Dpt1                          435      // 8 Bits, Bit 7-0
#define DFA_az08o3Dpt2                          435      // 8 Bits, Bit 7-0
#define DFA_az08o3Dpt5                          435      // uint8_t
#define DFA_az08o3Dpt5001                       435      // uint8_t
#define DFA_az08o3Dpt6                          435      // int8_t
#define DFA_az08o3Dpt7                          435      // uint16_t
#define DFA_az08o3Dpt8                          435      // int16_t
#define DFA_az08o3Dpt9                          435      // float (2 Byte)
#define DFA_az08o3Dpt12                         435      // uint32_t
#define DFA_az08o3Dpt13                         435      // int32_t
#define DFA_az08o3Dpt14                         435      // float (4 Byte)
#define DFA_az08o3Dpt17                         435      // 8 Bits, Bit 7-0
#define DFA_az08o3Dpt232                        435      // 24 Bits, Bit 31-8
#define     DFA_az08o3Dpt232Mask 0xFFFFFF00
#define     DFA_az08o3Dpt232Shift 8
#define DFA_az08o4Send                          439      // 8 Bits, Bit 7-0
#define DFA_az08o4Dpt1                          440      // 8 Bits, Bit 7-0
#define DFA_az08o4Dpt2                          440      // 8 Bits, Bit 7-0
#define DFA_az08o4Dpt5                          440      // uint8_t
#define DFA_az08o4Dpt5001                       440      // uint8_t
#define DFA_az08o4Dpt6                          440      // int8_t
#define DFA_az08o4Dpt7                          440      // uint16_t
#define DFA_az08o4Dpt8                          440      // int16_t
#define DFA_az08o4Dpt9                          440      // float (2 Byte)
#define DFA_az08o4Dpt12                         440      // uint32_t
#define DFA_az08o4Dpt13                         440      // int32_t
#define DFA_az08o4Dpt14                         440      // float (4 Byte)
#define DFA_az08o4Dpt16                         440      // char*, 14 Byte
#define     DFA_az08o4Dpt16Length 14
#define DFA_az08o4Dpt17                         440      // 8 Bits, Bit 7-0
#define DFA_az08o4Dpt232                        440      // 24 Bits, Bit 31-8
#define     DFA_az08o4Dpt232Mask 0xFFFFFF00
#define     DFA_az08o4Dpt232Shift 8
#define DFA_ad09A                               455      // 8 Bits, Bit 7-0
#define DFA_ad09B                               456      // 8 Bits, Bit 7-0
#define DFA_ad09C                               457      // 8 Bits, Bit 7-0
#define DFA_ad09D                               458      // 8 Bits, Bit 7-0
#define DFA_ad09E                               459      // 8 Bits, Bit 7-0
#define DFA_ad09F                               460      // 8 Bits, Bit 7-0
#define DFA_ad09G                               461      // 8 Bits, Bit 7-0
#define DFA_ad09H                               462      // 8 Bits, Bit 7-0
#define DFA_ad09T                               463      // 8 Bits, Bit 7-0
#define DFA_ad09TBase                           464      // 2 Bits, Bit 7-6
#define     DFA_ad09TBaseMask 0xC0
#define     DFA_ad09TBaseShift 6
#define DFA_ad09TTime                           464      // 14 Bits, Bit 13-0
#define     DFA_ad09TTimeMask 0x3FFF
#define     DFA_ad09TTimeShift 0
#define DFA_az09o1Send                          466      // 8 Bits, Bit 7-0
#define DFA_az09o1Dpt1                          467      // 8 Bits, Bit 7-0
#define DFA_az09o1Dpt2                          467      // 8 Bits, Bit 7-0
#define DFA_az09o1Dpt5                          467      // uint8_t
#define DFA_az09o1Dpt5001                       467      // uint8_t
#define DFA_az09o1Dpt6                          467      // int8_t
#define DFA_az09o1Dpt7                          467      // uint16_t
#define DFA_az09o1Dpt8                          467      // int16_t
#define DFA_az09o1Dpt9                          467      // float (2 Byte)
#define DFA_az09o1Dpt12                         467      // uint32_t
#define DFA_az09o1Dpt13                         467      // int32_t
#define DFA_az09o1Dpt14                         467      // float (4 Byte)
#define DFA_az09o1Dpt17                         467      // 8 Bits, Bit 7-0
#define DFA_az09o1Dpt232                        467      // 24 Bits, Bit 31-8
#define     DFA_az09o1Dpt232Mask 0xFFFFFF00
#define     DFA_az09o1Dpt232Shift 8
#define DFA_az09o2Send                          471      // 8 Bits, Bit 7-0
#define DFA_az09o2Dpt1                          472      // 8 Bits, Bit 7-0
#define DFA_az09o2Dpt2                          472      // 8 Bits, Bit 7-0
#define DFA_az09o2Dpt5                          472      // uint8_t
#define DFA_az09o2Dpt5001                       472      // uint8_t
#define DFA_az09o2Dpt6                          472      // int8_t
#define DFA_az09o2Dpt7                          472      // uint16_t
#define DFA_az09o2Dpt8                          472      // int16_t
#define DFA_az09o2Dpt9                          472      // float (2 Byte)
#define DFA_az09o2Dpt12                         472      // uint32_t
#define DFA_az09o2Dpt13                         472      // int32_t
#define DFA_az09o2Dpt14                         472      // float (4 Byte)
#define DFA_az09o2Dpt17                         472      // 8 Bits, Bit 7-0
#define DFA_az09o2Dpt232                        472      // 24 Bits, Bit 31-8
#define     DFA_az09o2Dpt232Mask 0xFFFFFF00
#define     DFA_az09o2Dpt232Shift 8
#define DFA_az09o3Send                          476      // 8 Bits, Bit 7-0
#define DFA_az09o3Dpt1                          477      // 8 Bits, Bit 7-0
#define DFA_az09o3Dpt2                          477      // 8 Bits, Bit 7-0
#define DFA_az09o3Dpt5                          477      // uint8_t
#define DFA_az09o3Dpt5001                       477      // uint8_t
#define DFA_az09o3Dpt6                          477      // int8_t
#define DFA_az09o3Dpt7                          477      // uint16_t
#define DFA_az09o3Dpt8                          477      // int16_t
#define DFA_az09o3Dpt9                          477      // float (2 Byte)
#define DFA_az09o3Dpt12                         477      // uint32_t
#define DFA_az09o3Dpt13                         477      // int32_t
#define DFA_az09o3Dpt14                         477      // float (4 Byte)
#define DFA_az09o3Dpt17                         477      // 8 Bits, Bit 7-0
#define DFA_az09o3Dpt232                        477      // 24 Bits, Bit 31-8
#define     DFA_az09o3Dpt232Mask 0xFFFFFF00
#define     DFA_az09o3Dpt232Shift 8
#define DFA_az09o4Send                          481      // 8 Bits, Bit 7-0
#define DFA_az09o4Dpt1                          482      // 8 Bits, Bit 7-0
#define DFA_az09o4Dpt2                          482      // 8 Bits, Bit 7-0
#define DFA_az09o4Dpt5                          482      // uint8_t
#define DFA_az09o4Dpt5001                       482      // uint8_t
#define DFA_az09o4Dpt6                          482      // int8_t
#define DFA_az09o4Dpt7                          482      // uint16_t
#define DFA_az09o4Dpt8                          482      // int16_t
#define DFA_az09o4Dpt9                          482      // float (2 Byte)
#define DFA_az09o4Dpt12                         482      // uint32_t
#define DFA_az09o4Dpt13                         482      // int32_t
#define DFA_az09o4Dpt14                         482      // float (4 Byte)
#define DFA_az09o4Dpt16                         482      // char*, 14 Byte
#define     DFA_az09o4Dpt16Length 14
#define DFA_az09o4Dpt17                         482      // 8 Bits, Bit 7-0
#define DFA_az09o4Dpt232                        482      // 24 Bits, Bit 31-8
#define     DFA_az09o4Dpt232Mask 0xFFFFFF00
#define     DFA_az09o4Dpt232Shift 8
#define DFA_ad10A                               497      // 8 Bits, Bit 7-0
#define DFA_ad10B                               498      // 8 Bits, Bit 7-0
#define DFA_ad10C                               499      // 8 Bits, Bit 7-0
#define DFA_ad10D                               500      // 8 Bits, Bit 7-0
#define DFA_ad10E                               501      // 8 Bits, Bit 7-0
#define DFA_ad10F                               502      // 8 Bits, Bit 7-0
#define DFA_ad10G                               503      // 8 Bits, Bit 7-0
#define DFA_ad10H                               504      // 8 Bits, Bit 7-0
#define DFA_ad10T                               505      // 8 Bits, Bit 7-0
#define DFA_ad10TBase                           506      // 2 Bits, Bit 7-6
#define     DFA_ad10TBaseMask 0xC0
#define     DFA_ad10TBaseShift 6
#define DFA_ad10TTime                           506      // 14 Bits, Bit 13-0
#define     DFA_ad10TTimeMask 0x3FFF
#define     DFA_ad10TTimeShift 0
#define DFA_az10o1Send                          508      // 8 Bits, Bit 7-0
#define DFA_az10o1Dpt1                          509      // 8 Bits, Bit 7-0
#define DFA_az10o1Dpt2                          509      // 8 Bits, Bit 7-0
#define DFA_az10o1Dpt5                          509      // uint8_t
#define DFA_az10o1Dpt5001                       509      // uint8_t
#define DFA_az10o1Dpt6                          509      // int8_t
#define DFA_az10o1Dpt7                          509      // uint16_t
#define DFA_az10o1Dpt8                          509      // int16_t
#define DFA_az10o1Dpt9                          509      // float (2 Byte)
#define DFA_az10o1Dpt12                         509      // uint32_t
#define DFA_az10o1Dpt13                         509      // int32_t
#define DFA_az10o1Dpt14                         509      // float (4 Byte)
#define DFA_az10o1Dpt17                         509      // 8 Bits, Bit 7-0
#define DFA_az10o1Dpt232                        509      // 24 Bits, Bit 31-8
#define     DFA_az10o1Dpt232Mask 0xFFFFFF00
#define     DFA_az10o1Dpt232Shift 8
#define DFA_az10o2Send                          513      // 8 Bits, Bit 7-0
#define DFA_az10o2Dpt1                          514      // 8 Bits, Bit 7-0
#define DFA_az10o2Dpt2                          514      // 8 Bits, Bit 7-0
#define DFA_az10o2Dpt5                          514      // uint8_t
#define DFA_az10o2Dpt5001                       514      // uint8_t
#define DFA_az10o2Dpt6                          514      // int8_t
#define DFA_az10o2Dpt7                          514      // uint16_t
#define DFA_az10o2Dpt8                          514      // int16_t
#define DFA_az10o2Dpt9                          514      // float (2 Byte)
#define DFA_az10o2Dpt12                         514      // uint32_t
#define DFA_az10o2Dpt13                         514      // int32_t
#define DFA_az10o2Dpt14                         514      // float (4 Byte)
#define DFA_az10o2Dpt17                         514      // 8 Bits, Bit 7-0
#define DFA_az10o2Dpt232                        514      // 24 Bits, Bit 31-8
#define     DFA_az10o2Dpt232Mask 0xFFFFFF00
#define     DFA_az10o2Dpt232Shift 8
#define DFA_az10o3Send                          518      // 8 Bits, Bit 7-0
#define DFA_az10o3Dpt1                          519      // 8 Bits, Bit 7-0
#define DFA_az10o3Dpt2                          519      // 8 Bits, Bit 7-0
#define DFA_az10o3Dpt5                          519      // uint8_t
#define DFA_az10o3Dpt5001                       519      // uint8_t
#define DFA_az10o3Dpt6                          519      // int8_t
#define DFA_az10o3Dpt7                          519      // uint16_t
#define DFA_az10o3Dpt8                          519      // int16_t
#define DFA_az10o3Dpt9                          519      // float (2 Byte)
#define DFA_az10o3Dpt12                         519      // uint32_t
#define DFA_az10o3Dpt13                         519      // int32_t
#define DFA_az10o3Dpt14                         519      // float (4 Byte)
#define DFA_az10o3Dpt17                         519      // 8 Bits, Bit 7-0
#define DFA_az10o3Dpt232                        519      // 24 Bits, Bit 31-8
#define     DFA_az10o3Dpt232Mask 0xFFFFFF00
#define     DFA_az10o3Dpt232Shift 8
#define DFA_az10o4Send                          523      // 8 Bits, Bit 7-0
#define DFA_az10o4Dpt1                          524      // 8 Bits, Bit 7-0
#define DFA_az10o4Dpt2                          524      // 8 Bits, Bit 7-0
#define DFA_az10o4Dpt5                          524      // uint8_t
#define DFA_az10o4Dpt5001                       524      // uint8_t
#define DFA_az10o4Dpt6                          524      // int8_t
#define DFA_az10o4Dpt7                          524      // uint16_t
#define DFA_az10o4Dpt8                          524      // int16_t
#define DFA_az10o4Dpt9                          524      // float (2 Byte)
#define DFA_az10o4Dpt12                         524      // uint32_t
#define DFA_az10o4Dpt13                         524      // int32_t
#define DFA_az10o4Dpt14                         524      // float (4 Byte)
#define DFA_az10o4Dpt16                         524      // char*, 14 Byte
#define     DFA_az10o4Dpt16Length 14
#define DFA_az10o4Dpt17                         524      // 8 Bits, Bit 7-0
#define DFA_az10o4Dpt232                        524      // 24 Bits, Bit 31-8
#define     DFA_az10o4Dpt232Mask 0xFFFFFF00
#define     DFA_az10o4Dpt232Shift 8
#define DFA_ad11A                               539      // 8 Bits, Bit 7-0
#define DFA_ad11B                               540      // 8 Bits, Bit 7-0
#define DFA_ad11C                               541      // 8 Bits, Bit 7-0
#define DFA_ad11D                               542      // 8 Bits, Bit 7-0
#define DFA_ad11E                               543      // 8 Bits, Bit 7-0
#define DFA_ad11F                               544      // 8 Bits, Bit 7-0
#define DFA_ad11G                               545      // 8 Bits, Bit 7-0
#define DFA_ad11H                               546      // 8 Bits, Bit 7-0
#define DFA_ad11T                               547      // 8 Bits, Bit 7-0
#define DFA_ad11TBase                           548      // 2 Bits, Bit 7-6
#define     DFA_ad11TBaseMask 0xC0
#define     DFA_ad11TBaseShift 6
#define DFA_ad11TTime                           548      // 14 Bits, Bit 13-0
#define     DFA_ad11TTimeMask 0x3FFF
#define     DFA_ad11TTimeShift 0
#define DFA_az11o1Send                          550      // 8 Bits, Bit 7-0
#define DFA_az11o1Dpt1                          551      // 8 Bits, Bit 7-0
#define DFA_az11o1Dpt2                          551      // 8 Bits, Bit 7-0
#define DFA_az11o1Dpt5                          551      // uint8_t
#define DFA_az11o1Dpt5001                       551      // uint8_t
#define DFA_az11o1Dpt6                          551      // int8_t
#define DFA_az11o1Dpt7                          551      // uint16_t
#define DFA_az11o1Dpt8                          551      // int16_t
#define DFA_az11o1Dpt9                          551      // float (2 Byte)
#define DFA_az11o1Dpt12                         551      // uint32_t
#define DFA_az11o1Dpt13                         551      // int32_t
#define DFA_az11o1Dpt14                         551      // float (4 Byte)
#define DFA_az11o1Dpt17                         551      // 8 Bits, Bit 7-0
#define DFA_az11o1Dpt232                        551      // 24 Bits, Bit 31-8
#define     DFA_az11o1Dpt232Mask 0xFFFFFF00
#define     DFA_az11o1Dpt232Shift 8
#define DFA_az11o2Send                          555      // 8 Bits, Bit 7-0
#define DFA_az11o2Dpt1                          556      // 8 Bits, Bit 7-0
#define DFA_az11o2Dpt2                          556      // 8 Bits, Bit 7-0
#define DFA_az11o2Dpt5                          556      // uint8_t
#define DFA_az11o2Dpt5001                       556      // uint8_t
#define DFA_az11o2Dpt6                          556      // int8_t
#define DFA_az11o2Dpt7                          556      // uint16_t
#define DFA_az11o2Dpt8                          556      // int16_t
#define DFA_az11o2Dpt9                          556      // float (2 Byte)
#define DFA_az11o2Dpt12                         556      // uint32_t
#define DFA_az11o2Dpt13                         556      // int32_t
#define DFA_az11o2Dpt14                         556      // float (4 Byte)
#define DFA_az11o2Dpt17                         556      // 8 Bits, Bit 7-0
#define DFA_az11o2Dpt232                        556      // 24 Bits, Bit 31-8
#define     DFA_az11o2Dpt232Mask 0xFFFFFF00
#define     DFA_az11o2Dpt232Shift 8
#define DFA_az11o3Send                          560      // 8 Bits, Bit 7-0
#define DFA_az11o3Dpt1                          561      // 8 Bits, Bit 7-0
#define DFA_az11o3Dpt2                          561      // 8 Bits, Bit 7-0
#define DFA_az11o3Dpt5                          561      // uint8_t
#define DFA_az11o3Dpt5001                       561      // uint8_t
#define DFA_az11o3Dpt6                          561      // int8_t
#define DFA_az11o3Dpt7                          561      // uint16_t
#define DFA_az11o3Dpt8                          561      // int16_t
#define DFA_az11o3Dpt9                          561      // float (2 Byte)
#define DFA_az11o3Dpt12                         561      // uint32_t
#define DFA_az11o3Dpt13                         561      // int32_t
#define DFA_az11o3Dpt14                         561      // float (4 Byte)
#define DFA_az11o3Dpt17                         561      // 8 Bits, Bit 7-0
#define DFA_az11o3Dpt232                        561      // 24 Bits, Bit 31-8
#define     DFA_az11o3Dpt232Mask 0xFFFFFF00
#define     DFA_az11o3Dpt232Shift 8
#define DFA_az11o4Send                          565      // 8 Bits, Bit 7-0
#define DFA_az11o4Dpt1                          566      // 8 Bits, Bit 7-0
#define DFA_az11o4Dpt2                          566      // 8 Bits, Bit 7-0
#define DFA_az11o4Dpt5                          566      // uint8_t
#define DFA_az11o4Dpt5001                       566      // uint8_t
#define DFA_az11o4Dpt6                          566      // int8_t
#define DFA_az11o4Dpt7                          566      // uint16_t
#define DFA_az11o4Dpt8                          566      // int16_t
#define DFA_az11o4Dpt9                          566      // float (2 Byte)
#define DFA_az11o4Dpt12                         566      // uint32_t
#define DFA_az11o4Dpt13                         566      // int32_t
#define DFA_az11o4Dpt14                         566      // float (4 Byte)
#define DFA_az11o4Dpt16                         566      // char*, 14 Byte
#define     DFA_az11o4Dpt16Length 14
#define DFA_az11o4Dpt17                         566      // 8 Bits, Bit 7-0
#define DFA_az11o4Dpt232                        566      // 24 Bits, Bit 31-8
#define     DFA_az11o4Dpt232Mask 0xFFFFFF00
#define     DFA_az11o4Dpt232Shift 8
#define DFA_ad12A                               581      // 8 Bits, Bit 7-0
#define DFA_ad12B                               582      // 8 Bits, Bit 7-0
#define DFA_ad12C                               583      // 8 Bits, Bit 7-0
#define DFA_ad12D                               584      // 8 Bits, Bit 7-0
#define DFA_ad12E                               585      // 8 Bits, Bit 7-0
#define DFA_ad12F                               586      // 8 Bits, Bit 7-0
#define DFA_ad12G                               587      // 8 Bits, Bit 7-0
#define DFA_ad12H                               588      // 8 Bits, Bit 7-0
#define DFA_ad12T                               589      // 8 Bits, Bit 7-0
#define DFA_ad12TBase                           590      // 2 Bits, Bit 7-6
#define     DFA_ad12TBaseMask 0xC0
#define     DFA_ad12TBaseShift 6
#define DFA_ad12TTime                           590      // 14 Bits, Bit 13-0
#define     DFA_ad12TTimeMask 0x3FFF
#define     DFA_ad12TTimeShift 0
#define DFA_az12o1Send                          592      // 8 Bits, Bit 7-0
#define DFA_az12o1Dpt1                          593      // 8 Bits, Bit 7-0
#define DFA_az12o1Dpt2                          593      // 8 Bits, Bit 7-0
#define DFA_az12o1Dpt5                          593      // uint8_t
#define DFA_az12o1Dpt5001                       593      // uint8_t
#define DFA_az12o1Dpt6                          593      // int8_t
#define DFA_az12o1Dpt7                          593      // uint16_t
#define DFA_az12o1Dpt8                          593      // int16_t
#define DFA_az12o1Dpt9                          593      // float (2 Byte)
#define DFA_az12o1Dpt12                         593      // uint32_t
#define DFA_az12o1Dpt13                         593      // int32_t
#define DFA_az12o1Dpt14                         593      // float (4 Byte)
#define DFA_az12o1Dpt17                         593      // 8 Bits, Bit 7-0
#define DFA_az12o1Dpt232                        593      // 24 Bits, Bit 31-8
#define     DFA_az12o1Dpt232Mask 0xFFFFFF00
#define     DFA_az12o1Dpt232Shift 8
#define DFA_az12o2Send                          597      // 8 Bits, Bit 7-0
#define DFA_az12o2Dpt1                          598      // 8 Bits, Bit 7-0
#define DFA_az12o2Dpt2                          598      // 8 Bits, Bit 7-0
#define DFA_az12o2Dpt5                          598      // uint8_t
#define DFA_az12o2Dpt5001                       598      // uint8_t
#define DFA_az12o2Dpt6                          598      // int8_t
#define DFA_az12o2Dpt7                          598      // uint16_t
#define DFA_az12o2Dpt8                          598      // int16_t
#define DFA_az12o2Dpt9                          598      // float (2 Byte)
#define DFA_az12o2Dpt12                         598      // uint32_t
#define DFA_az12o2Dpt13                         598      // int32_t
#define DFA_az12o2Dpt14                         598      // float (4 Byte)
#define DFA_az12o2Dpt17                         598      // 8 Bits, Bit 7-0
#define DFA_az12o2Dpt232                        598      // 24 Bits, Bit 31-8
#define     DFA_az12o2Dpt232Mask 0xFFFFFF00
#define     DFA_az12o2Dpt232Shift 8
#define DFA_az12o3Send                          602      // 8 Bits, Bit 7-0
#define DFA_az12o3Dpt1                          603      // 8 Bits, Bit 7-0
#define DFA_az12o3Dpt2                          603      // 8 Bits, Bit 7-0
#define DFA_az12o3Dpt5                          603      // uint8_t
#define DFA_az12o3Dpt5001                       603      // uint8_t
#define DFA_az12o3Dpt6                          603      // int8_t
#define DFA_az12o3Dpt7                          603      // uint16_t
#define DFA_az12o3Dpt8                          603      // int16_t
#define DFA_az12o3Dpt9                          603      // float (2 Byte)
#define DFA_az12o3Dpt12                         603      // uint32_t
#define DFA_az12o3Dpt13                         603      // int32_t
#define DFA_az12o3Dpt14                         603      // float (4 Byte)
#define DFA_az12o3Dpt17                         603      // 8 Bits, Bit 7-0
#define DFA_az12o3Dpt232                        603      // 24 Bits, Bit 31-8
#define     DFA_az12o3Dpt232Mask 0xFFFFFF00
#define     DFA_az12o3Dpt232Shift 8
#define DFA_az12o4Send                          607      // 8 Bits, Bit 7-0
#define DFA_az12o4Dpt1                          608      // 8 Bits, Bit 7-0
#define DFA_az12o4Dpt2                          608      // 8 Bits, Bit 7-0
#define DFA_az12o4Dpt5                          608      // uint8_t
#define DFA_az12o4Dpt5001                       608      // uint8_t
#define DFA_az12o4Dpt6                          608      // int8_t
#define DFA_az12o4Dpt7                          608      // uint16_t
#define DFA_az12o4Dpt8                          608      // int16_t
#define DFA_az12o4Dpt9                          608      // float (2 Byte)
#define DFA_az12o4Dpt12                         608      // uint32_t
#define DFA_az12o4Dpt13                         608      // int32_t
#define DFA_az12o4Dpt14                         608      // float (4 Byte)
#define DFA_az12o4Dpt16                         608      // char*, 14 Byte
#define     DFA_az12o4Dpt16Length 14
#define DFA_az12o4Dpt17                         608      // 8 Bits, Bit 7-0
#define DFA_az12o4Dpt232                        608      // 24 Bits, Bit 31-8
#define     DFA_az12o4Dpt232Mask 0xFFFFFF00
#define     DFA_az12o4Dpt232Shift 8
#define DFA_ad13A                               623      // 8 Bits, Bit 7-0
#define DFA_ad13B                               624      // 8 Bits, Bit 7-0
#define DFA_ad13C                               625      // 8 Bits, Bit 7-0
#define DFA_ad13D                               626      // 8 Bits, Bit 7-0
#define DFA_ad13E                               627      // 8 Bits, Bit 7-0
#define DFA_ad13F                               628      // 8 Bits, Bit 7-0
#define DFA_ad13G                               629      // 8 Bits, Bit 7-0
#define DFA_ad13H                               630      // 8 Bits, Bit 7-0
#define DFA_ad13T                               631      // 8 Bits, Bit 7-0
#define DFA_ad13TBase                           632      // 2 Bits, Bit 7-6
#define     DFA_ad13TBaseMask 0xC0
#define     DFA_ad13TBaseShift 6
#define DFA_ad13TTime                           632      // 14 Bits, Bit 13-0
#define     DFA_ad13TTimeMask 0x3FFF
#define     DFA_ad13TTimeShift 0
#define DFA_az13o1Send                          634      // 8 Bits, Bit 7-0
#define DFA_az13o1Dpt1                          635      // 8 Bits, Bit 7-0
#define DFA_az13o1Dpt2                          635      // 8 Bits, Bit 7-0
#define DFA_az13o1Dpt5                          635      // uint8_t
#define DFA_az13o1Dpt5001                       635      // uint8_t
#define DFA_az13o1Dpt6                          635      // int8_t
#define DFA_az13o1Dpt7                          635      // uint16_t
#define DFA_az13o1Dpt8                          635      // int16_t
#define DFA_az13o1Dpt9                          635      // float (2 Byte)
#define DFA_az13o1Dpt12                         635      // uint32_t
#define DFA_az13o1Dpt13                         635      // int32_t
#define DFA_az13o1Dpt14                         635      // float (4 Byte)
#define DFA_az13o1Dpt17                         635      // 8 Bits, Bit 7-0
#define DFA_az13o1Dpt232                        635      // 24 Bits, Bit 31-8
#define     DFA_az13o1Dpt232Mask 0xFFFFFF00
#define     DFA_az13o1Dpt232Shift 8
#define DFA_az13o2Send                          639      // 8 Bits, Bit 7-0
#define DFA_az13o2Dpt1                          640      // 8 Bits, Bit 7-0
#define DFA_az13o2Dpt2                          640      // 8 Bits, Bit 7-0
#define DFA_az13o2Dpt5                          640      // uint8_t
#define DFA_az13o2Dpt5001                       640      // uint8_t
#define DFA_az13o2Dpt6                          640      // int8_t
#define DFA_az13o2Dpt7                          640      // uint16_t
#define DFA_az13o2Dpt8                          640      // int16_t
#define DFA_az13o2Dpt9                          640      // float (2 Byte)
#define DFA_az13o2Dpt12                         640      // uint32_t
#define DFA_az13o2Dpt13                         640      // int32_t
#define DFA_az13o2Dpt14                         640      // float (4 Byte)
#define DFA_az13o2Dpt17                         640      // 8 Bits, Bit 7-0
#define DFA_az13o2Dpt232                        640      // 24 Bits, Bit 31-8
#define     DFA_az13o2Dpt232Mask 0xFFFFFF00
#define     DFA_az13o2Dpt232Shift 8
#define DFA_az13o3Send                          644      // 8 Bits, Bit 7-0
#define DFA_az13o3Dpt1                          645      // 8 Bits, Bit 7-0
#define DFA_az13o3Dpt2                          645      // 8 Bits, Bit 7-0
#define DFA_az13o3Dpt5                          645      // uint8_t
#define DFA_az13o3Dpt5001                       645      // uint8_t
#define DFA_az13o3Dpt6                          645      // int8_t
#define DFA_az13o3Dpt7                          645      // uint16_t
#define DFA_az13o3Dpt8                          645      // int16_t
#define DFA_az13o3Dpt9                          645      // float (2 Byte)
#define DFA_az13o3Dpt12                         645      // uint32_t
#define DFA_az13o3Dpt13                         645      // int32_t
#define DFA_az13o3Dpt14                         645      // float (4 Byte)
#define DFA_az13o3Dpt17                         645      // 8 Bits, Bit 7-0
#define DFA_az13o3Dpt232                        645      // 24 Bits, Bit 31-8
#define     DFA_az13o3Dpt232Mask 0xFFFFFF00
#define     DFA_az13o3Dpt232Shift 8
#define DFA_az13o4Send                          649      // 8 Bits, Bit 7-0
#define DFA_az13o4Dpt1                          650      // 8 Bits, Bit 7-0
#define DFA_az13o4Dpt2                          650      // 8 Bits, Bit 7-0
#define DFA_az13o4Dpt5                          650      // uint8_t
#define DFA_az13o4Dpt5001                       650      // uint8_t
#define DFA_az13o4Dpt6                          650      // int8_t
#define DFA_az13o4Dpt7                          650      // uint16_t
#define DFA_az13o4Dpt8                          650      // int16_t
#define DFA_az13o4Dpt9                          650      // float (2 Byte)
#define DFA_az13o4Dpt12                         650      // uint32_t
#define DFA_az13o4Dpt13                         650      // int32_t
#define DFA_az13o4Dpt14                         650      // float (4 Byte)
#define DFA_az13o4Dpt16                         650      // char*, 14 Byte
#define     DFA_az13o4Dpt16Length 14
#define DFA_az13o4Dpt17                         650      // 8 Bits, Bit 7-0
#define DFA_az13o4Dpt232                        650      // 24 Bits, Bit 31-8
#define     DFA_az13o4Dpt232Mask 0xFFFFFF00
#define     DFA_az13o4Dpt232Shift 8
#define DFA_ad14A                               665      // 8 Bits, Bit 7-0
#define DFA_ad14B                               666      // 8 Bits, Bit 7-0
#define DFA_ad14C                               667      // 8 Bits, Bit 7-0
#define DFA_ad14D                               668      // 8 Bits, Bit 7-0
#define DFA_ad14E                               669      // 8 Bits, Bit 7-0
#define DFA_ad14F                               670      // 8 Bits, Bit 7-0
#define DFA_ad14G                               671      // 8 Bits, Bit 7-0
#define DFA_ad14H                               672      // 8 Bits, Bit 7-0
#define DFA_ad14T                               673      // 8 Bits, Bit 7-0
#define DFA_ad14TBase                           674      // 2 Bits, Bit 7-6
#define     DFA_ad14TBaseMask 0xC0
#define     DFA_ad14TBaseShift 6
#define DFA_ad14TTime                           674      // 14 Bits, Bit 13-0
#define     DFA_ad14TTimeMask 0x3FFF
#define     DFA_ad14TTimeShift 0
#define DFA_az14o1Send                          676      // 8 Bits, Bit 7-0
#define DFA_az14o1Dpt1                          677      // 8 Bits, Bit 7-0
#define DFA_az14o1Dpt2                          677      // 8 Bits, Bit 7-0
#define DFA_az14o1Dpt5                          677      // uint8_t
#define DFA_az14o1Dpt5001                       677      // uint8_t
#define DFA_az14o1Dpt6                          677      // int8_t
#define DFA_az14o1Dpt7                          677      // uint16_t
#define DFA_az14o1Dpt8                          677      // int16_t
#define DFA_az14o1Dpt9                          677      // float (2 Byte)
#define DFA_az14o1Dpt12                         677      // uint32_t
#define DFA_az14o1Dpt13                         677      // int32_t
#define DFA_az14o1Dpt14                         677      // float (4 Byte)
#define DFA_az14o1Dpt17                         677      // 8 Bits, Bit 7-0
#define DFA_az14o1Dpt232                        677      // 24 Bits, Bit 31-8
#define     DFA_az14o1Dpt232Mask 0xFFFFFF00
#define     DFA_az14o1Dpt232Shift 8
#define DFA_az14o2Send                          681      // 8 Bits, Bit 7-0
#define DFA_az14o2Dpt1                          682      // 8 Bits, Bit 7-0
#define DFA_az14o2Dpt2                          682      // 8 Bits, Bit 7-0
#define DFA_az14o2Dpt5                          682      // uint8_t
#define DFA_az14o2Dpt5001                       682      // uint8_t
#define DFA_az14o2Dpt6                          682      // int8_t
#define DFA_az14o2Dpt7                          682      // uint16_t
#define DFA_az14o2Dpt8                          682      // int16_t
#define DFA_az14o2Dpt9                          682      // float (2 Byte)
#define DFA_az14o2Dpt12                         682      // uint32_t
#define DFA_az14o2Dpt13                         682      // int32_t
#define DFA_az14o2Dpt14                         682      // float (4 Byte)
#define DFA_az14o2Dpt17                         682      // 8 Bits, Bit 7-0
#define DFA_az14o2Dpt232                        682      // 24 Bits, Bit 31-8
#define     DFA_az14o2Dpt232Mask 0xFFFFFF00
#define     DFA_az14o2Dpt232Shift 8
#define DFA_az14o3Send                          686      // 8 Bits, Bit 7-0
#define DFA_az14o3Dpt1                          687      // 8 Bits, Bit 7-0
#define DFA_az14o3Dpt2                          687      // 8 Bits, Bit 7-0
#define DFA_az14o3Dpt5                          687      // uint8_t
#define DFA_az14o3Dpt5001                       687      // uint8_t
#define DFA_az14o3Dpt6                          687      // int8_t
#define DFA_az14o3Dpt7                          687      // uint16_t
#define DFA_az14o3Dpt8                          687      // int16_t
#define DFA_az14o3Dpt9                          687      // float (2 Byte)
#define DFA_az14o3Dpt12                         687      // uint32_t
#define DFA_az14o3Dpt13                         687      // int32_t
#define DFA_az14o3Dpt14                         687      // float (4 Byte)
#define DFA_az14o3Dpt17                         687      // 8 Bits, Bit 7-0
#define DFA_az14o3Dpt232                        687      // 24 Bits, Bit 31-8
#define     DFA_az14o3Dpt232Mask 0xFFFFFF00
#define     DFA_az14o3Dpt232Shift 8
#define DFA_az14o4Send                          691      // 8 Bits, Bit 7-0
#define DFA_az14o4Dpt1                          692      // 8 Bits, Bit 7-0
#define DFA_az14o4Dpt2                          692      // 8 Bits, Bit 7-0
#define DFA_az14o4Dpt5                          692      // uint8_t
#define DFA_az14o4Dpt5001                       692      // uint8_t
#define DFA_az14o4Dpt6                          692      // int8_t
#define DFA_az14o4Dpt7                          692      // uint16_t
#define DFA_az14o4Dpt8                          692      // int16_t
#define DFA_az14o4Dpt9                          692      // float (2 Byte)
#define DFA_az14o4Dpt12                         692      // uint32_t
#define DFA_az14o4Dpt13                         692      // int32_t
#define DFA_az14o4Dpt14                         692      // float (4 Byte)
#define DFA_az14o4Dpt16                         692      // char*, 14 Byte
#define     DFA_az14o4Dpt16Length 14
#define DFA_az14o4Dpt17                         692      // 8 Bits, Bit 7-0
#define DFA_az14o4Dpt232                        692      // 24 Bits, Bit 31-8
#define     DFA_az14o4Dpt232Mask 0xFFFFFF00
#define     DFA_az14o4Dpt232Shift 8
#define DFA_ad15A                               707      // 8 Bits, Bit 7-0
#define DFA_ad15B                               708      // 8 Bits, Bit 7-0
#define DFA_ad15C                               709      // 8 Bits, Bit 7-0
#define DFA_ad15D                               710      // 8 Bits, Bit 7-0
#define DFA_ad15E                               711      // 8 Bits, Bit 7-0
#define DFA_ad15F                               712      // 8 Bits, Bit 7-0
#define DFA_ad15G                               713      // 8 Bits, Bit 7-0
#define DFA_ad15H                               714      // 8 Bits, Bit 7-0
#define DFA_ad15T                               715      // 8 Bits, Bit 7-0
#define DFA_ad15TBase                           716      // 2 Bits, Bit 7-6
#define     DFA_ad15TBaseMask 0xC0
#define     DFA_ad15TBaseShift 6
#define DFA_ad15TTime                           716      // 14 Bits, Bit 13-0
#define     DFA_ad15TTimeMask 0x3FFF
#define     DFA_ad15TTimeShift 0
#define DFA_az15o1Send                          718      // 8 Bits, Bit 7-0
#define DFA_az15o1Dpt1                          719      // 8 Bits, Bit 7-0
#define DFA_az15o1Dpt2                          719      // 8 Bits, Bit 7-0
#define DFA_az15o1Dpt5                          719      // uint8_t
#define DFA_az15o1Dpt5001                       719      // uint8_t
#define DFA_az15o1Dpt6                          719      // int8_t
#define DFA_az15o1Dpt7                          719      // uint16_t
#define DFA_az15o1Dpt8                          719      // int16_t
#define DFA_az15o1Dpt9                          719      // float (2 Byte)
#define DFA_az15o1Dpt12                         719      // uint32_t
#define DFA_az15o1Dpt13                         719      // int32_t
#define DFA_az15o1Dpt14                         719      // float (4 Byte)
#define DFA_az15o1Dpt17                         719      // 8 Bits, Bit 7-0
#define DFA_az15o1Dpt232                        719      // 24 Bits, Bit 31-8
#define     DFA_az15o1Dpt232Mask 0xFFFFFF00
#define     DFA_az15o1Dpt232Shift 8
#define DFA_az15o2Send                          723      // 8 Bits, Bit 7-0
#define DFA_az15o2Dpt1                          724      // 8 Bits, Bit 7-0
#define DFA_az15o2Dpt2                          724      // 8 Bits, Bit 7-0
#define DFA_az15o2Dpt5                          724      // uint8_t
#define DFA_az15o2Dpt5001                       724      // uint8_t
#define DFA_az15o2Dpt6                          724      // int8_t
#define DFA_az15o2Dpt7                          724      // uint16_t
#define DFA_az15o2Dpt8                          724      // int16_t
#define DFA_az15o2Dpt9                          724      // float (2 Byte)
#define DFA_az15o2Dpt12                         724      // uint32_t
#define DFA_az15o2Dpt13                         724      // int32_t
#define DFA_az15o2Dpt14                         724      // float (4 Byte)
#define DFA_az15o2Dpt17                         724      // 8 Bits, Bit 7-0
#define DFA_az15o2Dpt232                        724      // 24 Bits, Bit 31-8
#define     DFA_az15o2Dpt232Mask 0xFFFFFF00
#define     DFA_az15o2Dpt232Shift 8
#define DFA_az15o3Send                          728      // 8 Bits, Bit 7-0
#define DFA_az15o3Dpt1                          729      // 8 Bits, Bit 7-0
#define DFA_az15o3Dpt2                          729      // 8 Bits, Bit 7-0
#define DFA_az15o3Dpt5                          729      // uint8_t
#define DFA_az15o3Dpt5001                       729      // uint8_t
#define DFA_az15o3Dpt6                          729      // int8_t
#define DFA_az15o3Dpt7                          729      // uint16_t
#define DFA_az15o3Dpt8                          729      // int16_t
#define DFA_az15o3Dpt9                          729      // float (2 Byte)
#define DFA_az15o3Dpt12                         729      // uint32_t
#define DFA_az15o3Dpt13                         729      // int32_t
#define DFA_az15o3Dpt14                         729      // float (4 Byte)
#define DFA_az15o3Dpt17                         729      // 8 Bits, Bit 7-0
#define DFA_az15o3Dpt232                        729      // 24 Bits, Bit 31-8
#define     DFA_az15o3Dpt232Mask 0xFFFFFF00
#define     DFA_az15o3Dpt232Shift 8
#define DFA_az15o4Send                          733      // 8 Bits, Bit 7-0
#define DFA_az15o4Dpt1                          734      // 8 Bits, Bit 7-0
#define DFA_az15o4Dpt2                          734      // 8 Bits, Bit 7-0
#define DFA_az15o4Dpt5                          734      // uint8_t
#define DFA_az15o4Dpt5001                       734      // uint8_t
#define DFA_az15o4Dpt6                          734      // int8_t
#define DFA_az15o4Dpt7                          734      // uint16_t
#define DFA_az15o4Dpt8                          734      // int16_t
#define DFA_az15o4Dpt9                          734      // float (2 Byte)
#define DFA_az15o4Dpt12                         734      // uint32_t
#define DFA_az15o4Dpt13                         734      // int32_t
#define DFA_az15o4Dpt14                         734      // float (4 Byte)
#define DFA_az15o4Dpt16                         734      // char*, 14 Byte
#define     DFA_az15o4Dpt16Length 14
#define DFA_az15o4Dpt17                         734      // 8 Bits, Bit 7-0
#define DFA_az15o4Dpt232                        734      // 24 Bits, Bit 31-8
#define     DFA_az15o4Dpt232Mask 0xFFFFFF00
#define     DFA_az15o4Dpt232Shift 8
#define DFA_ad16A                               749      // 8 Bits, Bit 7-0
#define DFA_ad16B                               750      // 8 Bits, Bit 7-0
#define DFA_ad16C                               751      // 8 Bits, Bit 7-0
#define DFA_ad16D                               752      // 8 Bits, Bit 7-0
#define DFA_ad16E                               753      // 8 Bits, Bit 7-0
#define DFA_ad16F                               754      // 8 Bits, Bit 7-0
#define DFA_ad16G                               755      // 8 Bits, Bit 7-0
#define DFA_ad16H                               756      // 8 Bits, Bit 7-0
#define DFA_ad16T                               757      // 8 Bits, Bit 7-0
#define DFA_ad16TBase                           758      // 2 Bits, Bit 7-6
#define     DFA_ad16TBaseMask 0xC0
#define     DFA_ad16TBaseShift 6
#define DFA_ad16TTime                           758      // 14 Bits, Bit 13-0
#define     DFA_ad16TTimeMask 0x3FFF
#define     DFA_ad16TTimeShift 0
#define DFA_az16o1Send                          760      // 8 Bits, Bit 7-0
#define DFA_az16o1Dpt1                          761      // 8 Bits, Bit 7-0
#define DFA_az16o1Dpt2                          761      // 8 Bits, Bit 7-0
#define DFA_az16o1Dpt5                          761      // uint8_t
#define DFA_az16o1Dpt5001                       761      // uint8_t
#define DFA_az16o1Dpt6                          761      // int8_t
#define DFA_az16o1Dpt7                          761      // uint16_t
#define DFA_az16o1Dpt8                          761      // int16_t
#define DFA_az16o1Dpt9                          761      // float (2 Byte)
#define DFA_az16o1Dpt12                         761      // uint32_t
#define DFA_az16o1Dpt13                         761      // int32_t
#define DFA_az16o1Dpt14                         761      // float (4 Byte)
#define DFA_az16o1Dpt17                         761      // 8 Bits, Bit 7-0
#define DFA_az16o1Dpt232                        761      // 24 Bits, Bit 31-8
#define     DFA_az16o1Dpt232Mask 0xFFFFFF00
#define     DFA_az16o1Dpt232Shift 8
#define DFA_az16o2Send                          765      // 8 Bits, Bit 7-0
#define DFA_az16o2Dpt1                          766      // 8 Bits, Bit 7-0
#define DFA_az16o2Dpt2                          766      // 8 Bits, Bit 7-0
#define DFA_az16o2Dpt5                          766      // uint8_t
#define DFA_az16o2Dpt5001                       766      // uint8_t
#define DFA_az16o2Dpt6                          766      // int8_t
#define DFA_az16o2Dpt7                          766      // uint16_t
#define DFA_az16o2Dpt8                          766      // int16_t
#define DFA_az16o2Dpt9                          766      // float (2 Byte)
#define DFA_az16o2Dpt12                         766      // uint32_t
#define DFA_az16o2Dpt13                         766      // int32_t
#define DFA_az16o2Dpt14                         766      // float (4 Byte)
#define DFA_az16o2Dpt17                         766      // 8 Bits, Bit 7-0
#define DFA_az16o2Dpt232                        766      // 24 Bits, Bit 31-8
#define     DFA_az16o2Dpt232Mask 0xFFFFFF00
#define     DFA_az16o2Dpt232Shift 8
#define DFA_az16o3Send                          770      // 8 Bits, Bit 7-0
#define DFA_az16o3Dpt1                          771      // 8 Bits, Bit 7-0
#define DFA_az16o3Dpt2                          771      // 8 Bits, Bit 7-0
#define DFA_az16o3Dpt5                          771      // uint8_t
#define DFA_az16o3Dpt5001                       771      // uint8_t
#define DFA_az16o3Dpt6                          771      // int8_t
#define DFA_az16o3Dpt7                          771      // uint16_t
#define DFA_az16o3Dpt8                          771      // int16_t
#define DFA_az16o3Dpt9                          771      // float (2 Byte)
#define DFA_az16o3Dpt12                         771      // uint32_t
#define DFA_az16o3Dpt13                         771      // int32_t
#define DFA_az16o3Dpt14                         771      // float (4 Byte)
#define DFA_az16o3Dpt17                         771      // 8 Bits, Bit 7-0
#define DFA_az16o3Dpt232                        771      // 24 Bits, Bit 31-8
#define     DFA_az16o3Dpt232Mask 0xFFFFFF00
#define     DFA_az16o3Dpt232Shift 8
#define DFA_az16o4Send                          775      // 8 Bits, Bit 7-0
#define DFA_az16o4Dpt1                          776      // 8 Bits, Bit 7-0
#define DFA_az16o4Dpt2                          776      // 8 Bits, Bit 7-0
#define DFA_az16o4Dpt5                          776      // uint8_t
#define DFA_az16o4Dpt5001                       776      // uint8_t
#define DFA_az16o4Dpt6                          776      // int8_t
#define DFA_az16o4Dpt7                          776      // uint16_t
#define DFA_az16o4Dpt8                          776      // int16_t
#define DFA_az16o4Dpt9                          776      // float (2 Byte)
#define DFA_az16o4Dpt12                         776      // uint32_t
#define DFA_az16o4Dpt13                         776      // int32_t
#define DFA_az16o4Dpt14                         776      // float (4 Byte)
#define DFA_az16o4Dpt16                         776      // char*, 14 Byte
#define     DFA_az16o4Dpt16Length 14
#define DFA_az16o4Dpt17                         776      // 8 Bits, Bit 7-0
#define DFA_az16o4Dpt232                        776      // 24 Bits, Bit 31-8
#define     DFA_az16o4Dpt232Mask 0xFFFFFF00
#define     DFA_az16o4Dpt232Shift 8

// Kanal verwenden?
#define ParamDFA_aActive                             ((knx.paramByte(DFA_ParamCalcIndex(DFA_aActive)) & DFA_aActiveMask) >> DFA_aActiveShift)
// Pausieren erlauben
#define ParamDFA_aStartPause                         ((knx.paramByte(DFA_ParamCalcIndex(DFA_aStartPause)) & DFA_aStartPauseMask) >> DFA_aStartPauseShift)
// Rekonstruktion bei erneutem Start
#define ParamDFA_aStateRestore                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aStateRestore)) & DFA_aStateRestoreMask) >> DFA_aStateRestoreShift)
// Direktes Setzen von Zustand erlauben?
#define ParamDFA_aStateSetting                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aStateSetting)) & DFA_aStateSettingMask) >> DFA_aStateSettingShift)
// Erneutes Setzen von aktuellem Zustand
#define ParamDFA_aStateSettingSame                   ((knx.paramByte(DFA_ParamCalcIndex(DFA_aStateSettingSame)) & DFA_aStateSettingSameMask) >> DFA_aStateSettingSameShift)
// Kombination A/B
#define ParamDFA_aSymbolPairAB                       ((bool)(knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolPairAB)) & DFA_aSymbolPairABMask))
// Kombination C/D
#define ParamDFA_aSymbolPairCD                       ((bool)(knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolPairCD)) & DFA_aSymbolPairCDMask))
// Kombination E/F
#define ParamDFA_aSymbolPairEF                       ((bool)(knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolPairEF)) & DFA_aSymbolPairEFMask))
// Kombination G/H
#define ParamDFA_aSymbolPairGH                       ((bool)(knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolPairGH)) & DFA_aSymbolPairGHMask))
// Startzustand oder bedingter Übergang
#define ParamDFA_az0                                 (knx.paramByte(DFA_ParamCalcIndex(DFA_az0)))
// ... bei erfolgloser Auswertung
#define ParamDFA_az0Fallback                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az0Fallback)))
// Einschaltverzögerung Zeitbasis
#define ParamDFA_aStartupDelayBase                   ((knx.paramByte(DFA_ParamCalcIndex(DFA_aStartupDelayBase)) & DFA_aStartupDelayBaseMask) >> DFA_aStartupDelayBaseShift)
// Einschaltverzögerung Zeit
#define ParamDFA_aStartupDelayTime                   (knx.paramWord(DFA_ParamCalcIndex(DFA_aStartupDelayTime)) & DFA_aStartupDelayTimeMask)
// Einschaltverzögerung Zeit (in Millisekunden)
#define ParamDFA_aStartupDelayTimeMS                 (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_aStartupDelayTime))))
// Datentyp Ausgabe 1
#define ParamDFA_aOutput1Dpt                         (knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput1Dpt)))
// Sendeintervall Zeitbasis
#define ParamDFA_aOutput1IntervalBase                ((knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput1IntervalBase)) & DFA_aOutput1IntervalBaseMask) >> DFA_aOutput1IntervalBaseShift)
// Sendeintervall Zeit
#define ParamDFA_aOutput1IntervalTime                (knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput1IntervalTime)) & DFA_aOutput1IntervalTimeMask)
// Sendeintervall Zeit (in Millisekunden)
#define ParamDFA_aOutput1IntervalTimeMS              (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput1IntervalTime))))
// Datentyp Ausgabe 2
#define ParamDFA_aOutput2Dpt                         (knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput2Dpt)))
// Sendeintervall Zeitbasis
#define ParamDFA_aOutput2IntervalBase                ((knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput2IntervalBase)) & DFA_aOutput2IntervalBaseMask) >> DFA_aOutput2IntervalBaseShift)
// Sendeintervall Zeit
#define ParamDFA_aOutput2IntervalTime                (knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput2IntervalTime)) & DFA_aOutput2IntervalTimeMask)
// Sendeintervall Zeit (in Millisekunden)
#define ParamDFA_aOutput2IntervalTimeMS              (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput2IntervalTime))))
// Datentyp Ausgabe 3
#define ParamDFA_aOutput3Dpt                         (knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput3Dpt)))
// Sendeintervall Zeitbasis
#define ParamDFA_aOutput3IntervalBase                ((knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput3IntervalBase)) & DFA_aOutput3IntervalBaseMask) >> DFA_aOutput3IntervalBaseShift)
// Sendeintervall Zeit
#define ParamDFA_aOutput3IntervalTime                (knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput3IntervalTime)) & DFA_aOutput3IntervalTimeMask)
// Sendeintervall Zeit (in Millisekunden)
#define ParamDFA_aOutput3IntervalTimeMS              (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput3IntervalTime))))
// Datentyp Ausgabe 4
#define ParamDFA_aOutput4Dpt                         (knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput4Dpt)))
// Sendeintervall Zeitbasis
#define ParamDFA_aOutput4IntervalBase                ((knx.paramByte(DFA_ParamCalcIndex(DFA_aOutput4IntervalBase)) & DFA_aOutput4IntervalBaseMask) >> DFA_aOutput4IntervalBaseShift)
// Sendeintervall Zeit
#define ParamDFA_aOutput4IntervalTime                (knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput4IntervalTime)) & DFA_aOutput4IntervalTimeMask)
// Sendeintervall Zeit (in Millisekunden)
#define ParamDFA_aOutput4IntervalTimeMS              (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_aOutput4IntervalTime))))
// KO Eingabe 1
#define ParamDFA_aSymbolAInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolAInput)) & DFA_aSymbolAInputMask) >> DFA_aSymbolAInputShift)
// KO-Nummer Eingabe 1
#define ParamDFA_aSymbolAKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolAKoNumber)) & DFA_aSymbolAKoNumberMask) >> DFA_aSymbolAKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 1
#define ParamDFA_aSymbolALogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolALogicNumber)))
// Eingabewert 1
#define ParamDFA_aSymbolATrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolATrigger)) & DFA_aSymbolATriggerMask) >> DFA_aSymbolATriggerShift)
// KO Eingabe 2
#define ParamDFA_aSymbolBInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolBInput)) & DFA_aSymbolBInputMask) >> DFA_aSymbolBInputShift)
// KO-Nummer Eingabe 2
#define ParamDFA_aSymbolBKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolBKoNumber)) & DFA_aSymbolBKoNumberMask) >> DFA_aSymbolBKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 2
#define ParamDFA_aSymbolBLogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolBLogicNumber)))
// Eingabewert 2
#define ParamDFA_aSymbolBTrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolBTrigger)) & DFA_aSymbolBTriggerMask) >> DFA_aSymbolBTriggerShift)
// KO Eingabe 3
#define ParamDFA_aSymbolCInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolCInput)) & DFA_aSymbolCInputMask) >> DFA_aSymbolCInputShift)
// KO-Nummer Eingabe 3
#define ParamDFA_aSymbolCKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolCKoNumber)) & DFA_aSymbolCKoNumberMask) >> DFA_aSymbolCKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 3
#define ParamDFA_aSymbolCLogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolCLogicNumber)))
// Eingabewert 3
#define ParamDFA_aSymbolCTrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolCTrigger)) & DFA_aSymbolCTriggerMask) >> DFA_aSymbolCTriggerShift)
// KO Eingabe 4
#define ParamDFA_aSymbolDInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolDInput)) & DFA_aSymbolDInputMask) >> DFA_aSymbolDInputShift)
// KO-Nummer Eingabe 4
#define ParamDFA_aSymbolDKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolDKoNumber)) & DFA_aSymbolDKoNumberMask) >> DFA_aSymbolDKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 4
#define ParamDFA_aSymbolDLogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolDLogicNumber)))
// Eingabewert 4
#define ParamDFA_aSymbolDTrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolDTrigger)) & DFA_aSymbolDTriggerMask) >> DFA_aSymbolDTriggerShift)
// KO Eingabe 5
#define ParamDFA_aSymbolEInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolEInput)) & DFA_aSymbolEInputMask) >> DFA_aSymbolEInputShift)
// KO-Nummer Eingabe 5
#define ParamDFA_aSymbolEKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolEKoNumber)) & DFA_aSymbolEKoNumberMask) >> DFA_aSymbolEKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 5
#define ParamDFA_aSymbolELogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolELogicNumber)))
// Eingabewert 5
#define ParamDFA_aSymbolETrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolETrigger)) & DFA_aSymbolETriggerMask) >> DFA_aSymbolETriggerShift)
// KO Eingabe 6
#define ParamDFA_aSymbolFInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolFInput)) & DFA_aSymbolFInputMask) >> DFA_aSymbolFInputShift)
// KO-Nummer Eingabe 6
#define ParamDFA_aSymbolFKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolFKoNumber)) & DFA_aSymbolFKoNumberMask) >> DFA_aSymbolFKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 6
#define ParamDFA_aSymbolFLogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolFLogicNumber)))
// Eingabewert 6
#define ParamDFA_aSymbolFTrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolFTrigger)) & DFA_aSymbolFTriggerMask) >> DFA_aSymbolFTriggerShift)
// KO Eingabe 7
#define ParamDFA_aSymbolGInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolGInput)) & DFA_aSymbolGInputMask) >> DFA_aSymbolGInputShift)
// KO-Nummer Eingabe 7
#define ParamDFA_aSymbolGKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolGKoNumber)) & DFA_aSymbolGKoNumberMask) >> DFA_aSymbolGKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 7
#define ParamDFA_aSymbolGLogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolGLogicNumber)))
// Eingabewert 7
#define ParamDFA_aSymbolGTrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolGTrigger)) & DFA_aSymbolGTriggerMask) >> DFA_aSymbolGTriggerShift)
// KO Eingabe 8
#define ParamDFA_aSymbolHInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolHInput)) & DFA_aSymbolHInputMask) >> DFA_aSymbolHInputShift)
// KO-Nummer Eingabe 8
#define ParamDFA_aSymbolHKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolHKoNumber)) & DFA_aSymbolHKoNumberMask) >> DFA_aSymbolHKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer Eingabe 8
#define ParamDFA_aSymbolHLogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolHLogicNumber)))
// Eingabewert 8
#define ParamDFA_aSymbolHTrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolHTrigger)) & DFA_aSymbolHTriggerMask) >> DFA_aSymbolHTriggerShift)
// Direktes Auslösen von Timeout (Symbol T)
#define ParamDFA_aSymbolTInput                       ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolTInput)) & DFA_aSymbolTInputMask) >> DFA_aSymbolTInputShift)
// KO-Nummer für Symbol T
#define ParamDFA_aSymbolTKoNumber                    ((knx.paramWord(DFA_ParamCalcIndex(DFA_aSymbolTKoNumber)) & DFA_aSymbolTKoNumberMask) >> DFA_aSymbolTKoNumberShift)
// Logik-Kanal-Ausgangs-Nummer für Symbol T
#define ParamDFA_aSymbolTLogicNumber                 (knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolTLogicNumber)))
// Eingabewert zum Auslösen von Timeout
#define ParamDFA_aSymbolTTrigger                     ((knx.paramByte(DFA_ParamCalcIndex(DFA_aSymbolTTrigger)) & DFA_aSymbolTTriggerMask) >> DFA_aSymbolTTriggerShift)
// Bedingungsauswertung 1 - Logikkanal
#define ParamDFA_aCaLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCaLOG)))
// Bedingungsauswertung 1 - Folgezustand bei 1
#define ParamDFA_aCaT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCaT)))
// Bedingungsauswertung 1 - Folgezustand bei 0
#define ParamDFA_aCaF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCaF)))
// Bedingungsauswertung 1 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCaU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCaU)))
// Bedingungsauswertung 2 - Logikkanal
#define ParamDFA_aCbLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCbLOG)))
// Bedingungsauswertung 2 - Folgezustand bei 1
#define ParamDFA_aCbT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCbT)))
// Bedingungsauswertung 2 - Folgezustand bei 0
#define ParamDFA_aCbF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCbF)))
// Bedingungsauswertung 2 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCbU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCbU)))
// Bedingungsauswertung 3 - Logikkanal
#define ParamDFA_aCcLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCcLOG)))
// Bedingungsauswertung 3 - Folgezustand bei 1
#define ParamDFA_aCcT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCcT)))
// Bedingungsauswertung 3 - Folgezustand bei 0
#define ParamDFA_aCcF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCcF)))
// Bedingungsauswertung 3 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCcU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCcU)))
// Bedingungsauswertung 4 - Logikkanal
#define ParamDFA_aCdLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCdLOG)))
// Bedingungsauswertung 4 - Folgezustand bei 1
#define ParamDFA_aCdT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCdT)))
// Bedingungsauswertung 4 - Folgezustand bei 0
#define ParamDFA_aCdF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCdF)))
// Bedingungsauswertung 4 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCdU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCdU)))
// Bedingungsauswertung 5 - Logikkanal
#define ParamDFA_aCeLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCeLOG)))
// Bedingungsauswertung 5 - Folgezustand bei 1
#define ParamDFA_aCeT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCeT)))
// Bedingungsauswertung 5 - Folgezustand bei 0
#define ParamDFA_aCeF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCeF)))
// Bedingungsauswertung 5 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCeU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCeU)))
// Bedingungsauswertung 6 - Logikkanal
#define ParamDFA_aCfLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCfLOG)))
// Bedingungsauswertung 6 - Folgezustand bei 1
#define ParamDFA_aCfT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCfT)))
// Bedingungsauswertung 6 - Folgezustand bei 0
#define ParamDFA_aCfF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCfF)))
// Bedingungsauswertung 6 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCfU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCfU)))
// Bedingungsauswertung 7 - Logikkanal
#define ParamDFA_aCgLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCgLOG)))
// Bedingungsauswertung 7 - Folgezustand bei 1
#define ParamDFA_aCgT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCgT)))
// Bedingungsauswertung 7 - Folgezustand bei 0
#define ParamDFA_aCgF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCgF)))
// Bedingungsauswertung 7 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCgU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCgU)))
// Bedingungsauswertung 8 - Logikkanal
#define ParamDFA_aChLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aChLOG)))
// Bedingungsauswertung 8 - Folgezustand bei 1
#define ParamDFA_aChT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aChT)))
// Bedingungsauswertung 8 - Folgezustand bei 0
#define ParamDFA_aChF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aChF)))
// Bedingungsauswertung 8 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aChU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aChU)))
// Bedingungsauswertung 9 - Logikkanal
#define ParamDFA_aCiLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCiLOG)))
// Bedingungsauswertung 9 - Folgezustand bei 1
#define ParamDFA_aCiT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCiT)))
// Bedingungsauswertung 9 - Folgezustand bei 0
#define ParamDFA_aCiF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCiF)))
// Bedingungsauswertung 9 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCiU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCiU)))
// Bedingungsauswertung 10 - Logikkanal
#define ParamDFA_aCjLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCjLOG)))
// Bedingungsauswertung 10 - Folgezustand bei 1
#define ParamDFA_aCjT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCjT)))
// Bedingungsauswertung 10 - Folgezustand bei 0
#define ParamDFA_aCjF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCjF)))
// Bedingungsauswertung 10 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCjU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCjU)))
// Bedingungsauswertung 11 - Logikkanal
#define ParamDFA_aCkLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCkLOG)))
// Bedingungsauswertung 11 - Folgezustand bei 1
#define ParamDFA_aCkT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCkT)))
// Bedingungsauswertung 11 - Folgezustand bei 0
#define ParamDFA_aCkF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCkF)))
// Bedingungsauswertung 11 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCkU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCkU)))
// Bedingungsauswertung 12 - Logikkanal
#define ParamDFA_aClLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aClLOG)))
// Bedingungsauswertung 12 - Folgezustand bei 1
#define ParamDFA_aClT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aClT)))
// Bedingungsauswertung 12 - Folgezustand bei 0
#define ParamDFA_aClF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aClF)))
// Bedingungsauswertung 12 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aClU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aClU)))
// Bedingungsauswertung 13 - Logikkanal
#define ParamDFA_aCmLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCmLOG)))
// Bedingungsauswertung 13 - Folgezustand bei 1
#define ParamDFA_aCmT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCmT)))
// Bedingungsauswertung 13 - Folgezustand bei 0
#define ParamDFA_aCmF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCmF)))
// Bedingungsauswertung 13 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCmU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCmU)))
// Bedingungsauswertung 14 - Logikkanal
#define ParamDFA_aCnLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCnLOG)))
// Bedingungsauswertung 14 - Folgezustand bei 1
#define ParamDFA_aCnT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCnT)))
// Bedingungsauswertung 14 - Folgezustand bei 0
#define ParamDFA_aCnF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCnF)))
// Bedingungsauswertung 14 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCnU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCnU)))
// Bedingungsauswertung 15 - Logikkanal
#define ParamDFA_aCoLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCoLOG)))
// Bedingungsauswertung 15 - Folgezustand bei 1
#define ParamDFA_aCoT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCoT)))
// Bedingungsauswertung 15 - Folgezustand bei 0
#define ParamDFA_aCoF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCoF)))
// Bedingungsauswertung 15 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCoU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCoU)))
// Bedingungsauswertung 16 - Logikkanal
#define ParamDFA_aCpLOG                              (knx.paramByte(DFA_ParamCalcIndex(DFA_aCpLOG)))
// Bedingungsauswertung 16 - Folgezustand bei 1
#define ParamDFA_aCpT                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCpT)))
// Bedingungsauswertung 16 - Folgezustand bei 0
#define ParamDFA_aCpF                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCpF)))
// Bedingungsauswertung 16 - Folgezustand bei UNDEFINIERT
#define ParamDFA_aCpU                                (knx.paramByte(DFA_ParamCalcIndex(DFA_aCpU)))
// trans(01,1)
#define ParamDFA_ad01A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01A)))
// trans(01,2)
#define ParamDFA_ad01B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01B)))
// trans(01,3)
#define ParamDFA_ad01C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01C)))
// trans(01,4)
#define ParamDFA_ad01D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01D)))
// trans(01,5)
#define ParamDFA_ad01E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01E)))
// trans(01,6)
#define ParamDFA_ad01F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01F)))
// trans(01,7)
#define ParamDFA_ad01G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01G)))
// trans(01,8)
#define ParamDFA_ad01H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01H)))
// trans(01,timeout)
#define ParamDFA_ad01T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad01T)))
// Zeitbasis
#define ParamDFA_ad01TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad01TBase)) & DFA_ad01TBaseMask) >> DFA_ad01TBaseShift)
// Zeit
#define ParamDFA_ad01TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad01TTime)) & DFA_ad01TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad01TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad01TTime))))
// Sendeverhalten Zustand 1
#define ParamDFA_az01o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o1Send)))
// Ausgabewert Zustand 1 (DPT 1)
#define ParamDFA_az01o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o1Dpt1)))
// Ausgabewert Zustand 1 (DPT 2)
#define ParamDFA_az01o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o1Dpt2)))
// Ausgabewert Zustand 1 (DPT 5)
#define ParamDFA_az01o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o1Dpt5)))
// Ausgabewert Zustand 1 (DPT 5.001)
#define ParamDFA_az01o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o1Dpt5001)))
// Ausgabewert Zustand 1 (DPT 6)
#define ParamDFA_az01o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az01o1Dpt6)))
// Ausgabewert Zustand 1 (DPT 7)
#define ParamDFA_az01o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az01o1Dpt7)))
// Ausgabewert Zustand 1 (DPT 8)
#define ParamDFA_az01o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az01o1Dpt8)))
// Ausgabewert Zustand 1 (DPT 9)
#define ParamDFA_az01o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 1 (DPT 12)
#define ParamDFA_az01o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az01o1Dpt12)))
// Ausgabewert Zustand 1 (DPT 13)
#define ParamDFA_az01o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az01o1Dpt13)))
// Ausgabewert Zustand 1 (DPT 14)
#define ParamDFA_az01o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 1 (DPT 17)
#define ParamDFA_az01o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o1Dpt17)))
// Ausgabewert Zustand 1 (DPT 232)
#define ParamDFA_az01o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az01o1Dpt232)) & DFA_az01o1Dpt232Mask) >> DFA_az01o1Dpt232Shift)
// Sendeverhalten Zustand 1
#define ParamDFA_az01o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o2Send)))
// Ausgabewert Zustand 1 (DPT 1)
#define ParamDFA_az01o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o2Dpt1)))
// Ausgabewert Zustand 1 (DPT 2)
#define ParamDFA_az01o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o2Dpt2)))
// Ausgabewert Zustand 1 (DPT 5)
#define ParamDFA_az01o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o2Dpt5)))
// Ausgabewert Zustand 1 (DPT 5.001)
#define ParamDFA_az01o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o2Dpt5001)))
// Ausgabewert Zustand 1 (DPT 6)
#define ParamDFA_az01o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az01o2Dpt6)))
// Ausgabewert Zustand 1 (DPT 7)
#define ParamDFA_az01o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az01o2Dpt7)))
// Ausgabewert Zustand 1 (DPT 8)
#define ParamDFA_az01o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az01o2Dpt8)))
// Ausgabewert Zustand 1 (DPT 9)
#define ParamDFA_az01o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 1 (DPT 12)
#define ParamDFA_az01o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az01o2Dpt12)))
// Ausgabewert Zustand 1 (DPT 13)
#define ParamDFA_az01o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az01o2Dpt13)))
// Ausgabewert Zustand 1 (DPT 14)
#define ParamDFA_az01o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 1 (DPT 17)
#define ParamDFA_az01o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o2Dpt17)))
// Ausgabewert Zustand 1 (DPT 232)
#define ParamDFA_az01o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az01o2Dpt232)) & DFA_az01o2Dpt232Mask) >> DFA_az01o2Dpt232Shift)
// Sendeverhalten Zustand 1
#define ParamDFA_az01o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o3Send)))
// Ausgabewert Zustand 1 (DPT 1)
#define ParamDFA_az01o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o3Dpt1)))
// Ausgabewert Zustand 1 (DPT 2)
#define ParamDFA_az01o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o3Dpt2)))
// Ausgabewert Zustand 1 (DPT 5)
#define ParamDFA_az01o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o3Dpt5)))
// Ausgabewert Zustand 1 (DPT 5.001)
#define ParamDFA_az01o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o3Dpt5001)))
// Ausgabewert Zustand 1 (DPT 6)
#define ParamDFA_az01o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az01o3Dpt6)))
// Ausgabewert Zustand 1 (DPT 7)
#define ParamDFA_az01o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az01o3Dpt7)))
// Ausgabewert Zustand 1 (DPT 8)
#define ParamDFA_az01o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az01o3Dpt8)))
// Ausgabewert Zustand 1 (DPT 9)
#define ParamDFA_az01o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 1 (DPT 12)
#define ParamDFA_az01o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az01o3Dpt12)))
// Ausgabewert Zustand 1 (DPT 13)
#define ParamDFA_az01o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az01o3Dpt13)))
// Ausgabewert Zustand 1 (DPT 14)
#define ParamDFA_az01o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 1 (DPT 17)
#define ParamDFA_az01o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o3Dpt17)))
// Ausgabewert Zustand 1 (DPT 232)
#define ParamDFA_az01o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az01o3Dpt232)) & DFA_az01o3Dpt232Mask) >> DFA_az01o3Dpt232Shift)
// Sendeverhalten Zustand 1
#define ParamDFA_az01o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o4Send)))
// Ausgabewert Zustand 1 (DPT 1)
#define ParamDFA_az01o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o4Dpt1)))
// Ausgabewert Zustand 1 (DPT 2)
#define ParamDFA_az01o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o4Dpt2)))
// Ausgabewert Zustand 1 (DPT 5)
#define ParamDFA_az01o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o4Dpt5)))
// Ausgabewert Zustand 1 (DPT 5.001)
#define ParamDFA_az01o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o4Dpt5001)))
// Ausgabewert Zustand 1 (DPT 6)
#define ParamDFA_az01o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az01o4Dpt6)))
// Ausgabewert Zustand 1 (DPT 7)
#define ParamDFA_az01o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az01o4Dpt7)))
// Ausgabewert Zustand 1 (DPT 8)
#define ParamDFA_az01o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az01o4Dpt8)))
// Ausgabewert Zustand 1 (DPT 9)
#define ParamDFA_az01o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 1 (DPT 12)
#define ParamDFA_az01o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az01o4Dpt12)))
// Ausgabewert Zustand 1 (DPT 13)
#define ParamDFA_az01o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az01o4Dpt13)))
// Ausgabewert Zustand 1 (DPT 14)
#define ParamDFA_az01o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az01o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 1 (DPT 16)
#define ParamDFA_az01o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az01o4Dpt16)))
#define ParamDFA_az01o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az01o4Dpt16), DFA_az01o4Dpt16Length))
// Ausgabewert Zustand 1 (DPT 17)
#define ParamDFA_az01o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az01o4Dpt17)))
// Ausgabewert Zustand 1 (DPT 232)
#define ParamDFA_az01o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az01o4Dpt232)) & DFA_az01o4Dpt232Mask) >> DFA_az01o4Dpt232Shift)
// trans(02,1)
#define ParamDFA_ad02A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02A)))
// trans(02,2)
#define ParamDFA_ad02B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02B)))
// trans(02,3)
#define ParamDFA_ad02C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02C)))
// trans(02,4)
#define ParamDFA_ad02D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02D)))
// trans(02,5)
#define ParamDFA_ad02E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02E)))
// trans(02,6)
#define ParamDFA_ad02F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02F)))
// trans(02,7)
#define ParamDFA_ad02G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02G)))
// trans(02,8)
#define ParamDFA_ad02H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02H)))
// trans(02,timeout)
#define ParamDFA_ad02T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad02T)))
// Zeitbasis
#define ParamDFA_ad02TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad02TBase)) & DFA_ad02TBaseMask) >> DFA_ad02TBaseShift)
// Zeit
#define ParamDFA_ad02TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad02TTime)) & DFA_ad02TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad02TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad02TTime))))
// Sendeverhalten Zustand 2
#define ParamDFA_az02o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o1Send)))
// Ausgabewert Zustand 2 (DPT 1)
#define ParamDFA_az02o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o1Dpt1)))
// Ausgabewert Zustand 2 (DPT 2)
#define ParamDFA_az02o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o1Dpt2)))
// Ausgabewert Zustand 2 (DPT 5)
#define ParamDFA_az02o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o1Dpt5)))
// Ausgabewert Zustand 2 (DPT 5.001)
#define ParamDFA_az02o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o1Dpt5001)))
// Ausgabewert Zustand 2 (DPT 6)
#define ParamDFA_az02o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az02o1Dpt6)))
// Ausgabewert Zustand 2 (DPT 7)
#define ParamDFA_az02o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az02o1Dpt7)))
// Ausgabewert Zustand 2 (DPT 8)
#define ParamDFA_az02o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az02o1Dpt8)))
// Ausgabewert Zustand 2 (DPT 9)
#define ParamDFA_az02o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 2 (DPT 12)
#define ParamDFA_az02o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az02o1Dpt12)))
// Ausgabewert Zustand 2 (DPT 13)
#define ParamDFA_az02o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az02o1Dpt13)))
// Ausgabewert Zustand 2 (DPT 14)
#define ParamDFA_az02o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 2 (DPT 17)
#define ParamDFA_az02o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o1Dpt17)))
// Ausgabewert Zustand 2 (DPT 232)
#define ParamDFA_az02o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az02o1Dpt232)) & DFA_az02o1Dpt232Mask) >> DFA_az02o1Dpt232Shift)
// Sendeverhalten Zustand 2
#define ParamDFA_az02o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o2Send)))
// Ausgabewert Zustand 2 (DPT 1)
#define ParamDFA_az02o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o2Dpt1)))
// Ausgabewert Zustand 2 (DPT 2)
#define ParamDFA_az02o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o2Dpt2)))
// Ausgabewert Zustand 2 (DPT 5)
#define ParamDFA_az02o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o2Dpt5)))
// Ausgabewert Zustand 2 (DPT 5.001)
#define ParamDFA_az02o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o2Dpt5001)))
// Ausgabewert Zustand 2 (DPT 6)
#define ParamDFA_az02o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az02o2Dpt6)))
// Ausgabewert Zustand 2 (DPT 7)
#define ParamDFA_az02o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az02o2Dpt7)))
// Ausgabewert Zustand 2 (DPT 8)
#define ParamDFA_az02o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az02o2Dpt8)))
// Ausgabewert Zustand 2 (DPT 9)
#define ParamDFA_az02o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 2 (DPT 12)
#define ParamDFA_az02o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az02o2Dpt12)))
// Ausgabewert Zustand 2 (DPT 13)
#define ParamDFA_az02o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az02o2Dpt13)))
// Ausgabewert Zustand 2 (DPT 14)
#define ParamDFA_az02o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 2 (DPT 17)
#define ParamDFA_az02o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o2Dpt17)))
// Ausgabewert Zustand 2 (DPT 232)
#define ParamDFA_az02o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az02o2Dpt232)) & DFA_az02o2Dpt232Mask) >> DFA_az02o2Dpt232Shift)
// Sendeverhalten Zustand 2
#define ParamDFA_az02o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o3Send)))
// Ausgabewert Zustand 2 (DPT 1)
#define ParamDFA_az02o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o3Dpt1)))
// Ausgabewert Zustand 2 (DPT 2)
#define ParamDFA_az02o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o3Dpt2)))
// Ausgabewert Zustand 2 (DPT 5)
#define ParamDFA_az02o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o3Dpt5)))
// Ausgabewert Zustand 2 (DPT 5.001)
#define ParamDFA_az02o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o3Dpt5001)))
// Ausgabewert Zustand 2 (DPT 6)
#define ParamDFA_az02o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az02o3Dpt6)))
// Ausgabewert Zustand 2 (DPT 7)
#define ParamDFA_az02o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az02o3Dpt7)))
// Ausgabewert Zustand 2 (DPT 8)
#define ParamDFA_az02o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az02o3Dpt8)))
// Ausgabewert Zustand 2 (DPT 9)
#define ParamDFA_az02o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 2 (DPT 12)
#define ParamDFA_az02o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az02o3Dpt12)))
// Ausgabewert Zustand 2 (DPT 13)
#define ParamDFA_az02o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az02o3Dpt13)))
// Ausgabewert Zustand 2 (DPT 14)
#define ParamDFA_az02o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 2 (DPT 17)
#define ParamDFA_az02o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o3Dpt17)))
// Ausgabewert Zustand 2 (DPT 232)
#define ParamDFA_az02o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az02o3Dpt232)) & DFA_az02o3Dpt232Mask) >> DFA_az02o3Dpt232Shift)
// Sendeverhalten Zustand 2
#define ParamDFA_az02o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o4Send)))
// Ausgabewert Zustand 2 (DPT 1)
#define ParamDFA_az02o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o4Dpt1)))
// Ausgabewert Zustand 2 (DPT 2)
#define ParamDFA_az02o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o4Dpt2)))
// Ausgabewert Zustand 2 (DPT 5)
#define ParamDFA_az02o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o4Dpt5)))
// Ausgabewert Zustand 2 (DPT 5.001)
#define ParamDFA_az02o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o4Dpt5001)))
// Ausgabewert Zustand 2 (DPT 6)
#define ParamDFA_az02o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az02o4Dpt6)))
// Ausgabewert Zustand 2 (DPT 7)
#define ParamDFA_az02o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az02o4Dpt7)))
// Ausgabewert Zustand 2 (DPT 8)
#define ParamDFA_az02o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az02o4Dpt8)))
// Ausgabewert Zustand 2 (DPT 9)
#define ParamDFA_az02o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 2 (DPT 12)
#define ParamDFA_az02o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az02o4Dpt12)))
// Ausgabewert Zustand 2 (DPT 13)
#define ParamDFA_az02o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az02o4Dpt13)))
// Ausgabewert Zustand 2 (DPT 14)
#define ParamDFA_az02o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az02o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 2 (DPT 16)
#define ParamDFA_az02o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az02o4Dpt16)))
#define ParamDFA_az02o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az02o4Dpt16), DFA_az02o4Dpt16Length))
// Ausgabewert Zustand 2 (DPT 17)
#define ParamDFA_az02o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az02o4Dpt17)))
// Ausgabewert Zustand 2 (DPT 232)
#define ParamDFA_az02o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az02o4Dpt232)) & DFA_az02o4Dpt232Mask) >> DFA_az02o4Dpt232Shift)
// trans(03,1)
#define ParamDFA_ad03A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03A)))
// trans(03,2)
#define ParamDFA_ad03B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03B)))
// trans(03,3)
#define ParamDFA_ad03C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03C)))
// trans(03,4)
#define ParamDFA_ad03D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03D)))
// trans(03,5)
#define ParamDFA_ad03E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03E)))
// trans(03,6)
#define ParamDFA_ad03F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03F)))
// trans(03,7)
#define ParamDFA_ad03G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03G)))
// trans(03,8)
#define ParamDFA_ad03H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03H)))
// trans(03,timeout)
#define ParamDFA_ad03T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad03T)))
// Zeitbasis
#define ParamDFA_ad03TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad03TBase)) & DFA_ad03TBaseMask) >> DFA_ad03TBaseShift)
// Zeit
#define ParamDFA_ad03TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad03TTime)) & DFA_ad03TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad03TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad03TTime))))
// Sendeverhalten Zustand 3
#define ParamDFA_az03o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o1Send)))
// Ausgabewert Zustand 3 (DPT 1)
#define ParamDFA_az03o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o1Dpt1)))
// Ausgabewert Zustand 3 (DPT 2)
#define ParamDFA_az03o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o1Dpt2)))
// Ausgabewert Zustand 3 (DPT 5)
#define ParamDFA_az03o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o1Dpt5)))
// Ausgabewert Zustand 3 (DPT 5.001)
#define ParamDFA_az03o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o1Dpt5001)))
// Ausgabewert Zustand 3 (DPT 6)
#define ParamDFA_az03o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az03o1Dpt6)))
// Ausgabewert Zustand 3 (DPT 7)
#define ParamDFA_az03o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az03o1Dpt7)))
// Ausgabewert Zustand 3 (DPT 8)
#define ParamDFA_az03o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az03o1Dpt8)))
// Ausgabewert Zustand 3 (DPT 9)
#define ParamDFA_az03o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 3 (DPT 12)
#define ParamDFA_az03o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az03o1Dpt12)))
// Ausgabewert Zustand 3 (DPT 13)
#define ParamDFA_az03o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az03o1Dpt13)))
// Ausgabewert Zustand 3 (DPT 14)
#define ParamDFA_az03o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 3 (DPT 17)
#define ParamDFA_az03o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o1Dpt17)))
// Ausgabewert Zustand 3 (DPT 232)
#define ParamDFA_az03o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az03o1Dpt232)) & DFA_az03o1Dpt232Mask) >> DFA_az03o1Dpt232Shift)
// Sendeverhalten Zustand 3
#define ParamDFA_az03o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o2Send)))
// Ausgabewert Zustand 3 (DPT 1)
#define ParamDFA_az03o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o2Dpt1)))
// Ausgabewert Zustand 3 (DPT 2)
#define ParamDFA_az03o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o2Dpt2)))
// Ausgabewert Zustand 3 (DPT 5)
#define ParamDFA_az03o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o2Dpt5)))
// Ausgabewert Zustand 3 (DPT 5.001)
#define ParamDFA_az03o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o2Dpt5001)))
// Ausgabewert Zustand 3 (DPT 6)
#define ParamDFA_az03o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az03o2Dpt6)))
// Ausgabewert Zustand 3 (DPT 7)
#define ParamDFA_az03o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az03o2Dpt7)))
// Ausgabewert Zustand 3 (DPT 8)
#define ParamDFA_az03o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az03o2Dpt8)))
// Ausgabewert Zustand 3 (DPT 9)
#define ParamDFA_az03o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 3 (DPT 12)
#define ParamDFA_az03o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az03o2Dpt12)))
// Ausgabewert Zustand 3 (DPT 13)
#define ParamDFA_az03o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az03o2Dpt13)))
// Ausgabewert Zustand 3 (DPT 14)
#define ParamDFA_az03o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 3 (DPT 17)
#define ParamDFA_az03o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o2Dpt17)))
// Ausgabewert Zustand 3 (DPT 232)
#define ParamDFA_az03o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az03o2Dpt232)) & DFA_az03o2Dpt232Mask) >> DFA_az03o2Dpt232Shift)
// Sendeverhalten Zustand 3
#define ParamDFA_az03o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o3Send)))
// Ausgabewert Zustand 3 (DPT 1)
#define ParamDFA_az03o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o3Dpt1)))
// Ausgabewert Zustand 3 (DPT 2)
#define ParamDFA_az03o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o3Dpt2)))
// Ausgabewert Zustand 3 (DPT 5)
#define ParamDFA_az03o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o3Dpt5)))
// Ausgabewert Zustand 3 (DPT 5.001)
#define ParamDFA_az03o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o3Dpt5001)))
// Ausgabewert Zustand 3 (DPT 6)
#define ParamDFA_az03o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az03o3Dpt6)))
// Ausgabewert Zustand 3 (DPT 7)
#define ParamDFA_az03o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az03o3Dpt7)))
// Ausgabewert Zustand 3 (DPT 8)
#define ParamDFA_az03o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az03o3Dpt8)))
// Ausgabewert Zustand 3 (DPT 9)
#define ParamDFA_az03o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 3 (DPT 12)
#define ParamDFA_az03o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az03o3Dpt12)))
// Ausgabewert Zustand 3 (DPT 13)
#define ParamDFA_az03o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az03o3Dpt13)))
// Ausgabewert Zustand 3 (DPT 14)
#define ParamDFA_az03o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 3 (DPT 17)
#define ParamDFA_az03o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o3Dpt17)))
// Ausgabewert Zustand 3 (DPT 232)
#define ParamDFA_az03o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az03o3Dpt232)) & DFA_az03o3Dpt232Mask) >> DFA_az03o3Dpt232Shift)
// Sendeverhalten Zustand 3
#define ParamDFA_az03o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o4Send)))
// Ausgabewert Zustand 3 (DPT 1)
#define ParamDFA_az03o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o4Dpt1)))
// Ausgabewert Zustand 3 (DPT 2)
#define ParamDFA_az03o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o4Dpt2)))
// Ausgabewert Zustand 3 (DPT 5)
#define ParamDFA_az03o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o4Dpt5)))
// Ausgabewert Zustand 3 (DPT 5.001)
#define ParamDFA_az03o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o4Dpt5001)))
// Ausgabewert Zustand 3 (DPT 6)
#define ParamDFA_az03o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az03o4Dpt6)))
// Ausgabewert Zustand 3 (DPT 7)
#define ParamDFA_az03o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az03o4Dpt7)))
// Ausgabewert Zustand 3 (DPT 8)
#define ParamDFA_az03o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az03o4Dpt8)))
// Ausgabewert Zustand 3 (DPT 9)
#define ParamDFA_az03o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 3 (DPT 12)
#define ParamDFA_az03o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az03o4Dpt12)))
// Ausgabewert Zustand 3 (DPT 13)
#define ParamDFA_az03o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az03o4Dpt13)))
// Ausgabewert Zustand 3 (DPT 14)
#define ParamDFA_az03o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az03o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 3 (DPT 16)
#define ParamDFA_az03o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az03o4Dpt16)))
#define ParamDFA_az03o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az03o4Dpt16), DFA_az03o4Dpt16Length))
// Ausgabewert Zustand 3 (DPT 17)
#define ParamDFA_az03o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az03o4Dpt17)))
// Ausgabewert Zustand 3 (DPT 232)
#define ParamDFA_az03o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az03o4Dpt232)) & DFA_az03o4Dpt232Mask) >> DFA_az03o4Dpt232Shift)
// trans(04,1)
#define ParamDFA_ad04A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04A)))
// trans(04,2)
#define ParamDFA_ad04B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04B)))
// trans(04,3)
#define ParamDFA_ad04C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04C)))
// trans(04,4)
#define ParamDFA_ad04D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04D)))
// trans(04,5)
#define ParamDFA_ad04E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04E)))
// trans(04,6)
#define ParamDFA_ad04F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04F)))
// trans(04,7)
#define ParamDFA_ad04G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04G)))
// trans(04,8)
#define ParamDFA_ad04H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04H)))
// trans(04,timeout)
#define ParamDFA_ad04T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad04T)))
// Zeitbasis
#define ParamDFA_ad04TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad04TBase)) & DFA_ad04TBaseMask) >> DFA_ad04TBaseShift)
// Zeit
#define ParamDFA_ad04TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad04TTime)) & DFA_ad04TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad04TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad04TTime))))
// Sendeverhalten Zustand 4
#define ParamDFA_az04o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o1Send)))
// Ausgabewert Zustand 4 (DPT 1)
#define ParamDFA_az04o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o1Dpt1)))
// Ausgabewert Zustand 4 (DPT 2)
#define ParamDFA_az04o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o1Dpt2)))
// Ausgabewert Zustand 4 (DPT 5)
#define ParamDFA_az04o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o1Dpt5)))
// Ausgabewert Zustand 4 (DPT 5.001)
#define ParamDFA_az04o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o1Dpt5001)))
// Ausgabewert Zustand 4 (DPT 6)
#define ParamDFA_az04o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az04o1Dpt6)))
// Ausgabewert Zustand 4 (DPT 7)
#define ParamDFA_az04o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az04o1Dpt7)))
// Ausgabewert Zustand 4 (DPT 8)
#define ParamDFA_az04o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az04o1Dpt8)))
// Ausgabewert Zustand 4 (DPT 9)
#define ParamDFA_az04o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 4 (DPT 12)
#define ParamDFA_az04o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az04o1Dpt12)))
// Ausgabewert Zustand 4 (DPT 13)
#define ParamDFA_az04o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az04o1Dpt13)))
// Ausgabewert Zustand 4 (DPT 14)
#define ParamDFA_az04o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 4 (DPT 17)
#define ParamDFA_az04o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o1Dpt17)))
// Ausgabewert Zustand 4 (DPT 232)
#define ParamDFA_az04o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az04o1Dpt232)) & DFA_az04o1Dpt232Mask) >> DFA_az04o1Dpt232Shift)
// Sendeverhalten Zustand 4
#define ParamDFA_az04o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o2Send)))
// Ausgabewert Zustand 4 (DPT 1)
#define ParamDFA_az04o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o2Dpt1)))
// Ausgabewert Zustand 4 (DPT 2)
#define ParamDFA_az04o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o2Dpt2)))
// Ausgabewert Zustand 4 (DPT 5)
#define ParamDFA_az04o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o2Dpt5)))
// Ausgabewert Zustand 4 (DPT 5.001)
#define ParamDFA_az04o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o2Dpt5001)))
// Ausgabewert Zustand 4 (DPT 6)
#define ParamDFA_az04o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az04o2Dpt6)))
// Ausgabewert Zustand 4 (DPT 7)
#define ParamDFA_az04o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az04o2Dpt7)))
// Ausgabewert Zustand 4 (DPT 8)
#define ParamDFA_az04o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az04o2Dpt8)))
// Ausgabewert Zustand 4 (DPT 9)
#define ParamDFA_az04o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 4 (DPT 12)
#define ParamDFA_az04o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az04o2Dpt12)))
// Ausgabewert Zustand 4 (DPT 13)
#define ParamDFA_az04o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az04o2Dpt13)))
// Ausgabewert Zustand 4 (DPT 14)
#define ParamDFA_az04o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 4 (DPT 17)
#define ParamDFA_az04o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o2Dpt17)))
// Ausgabewert Zustand 4 (DPT 232)
#define ParamDFA_az04o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az04o2Dpt232)) & DFA_az04o2Dpt232Mask) >> DFA_az04o2Dpt232Shift)
// Sendeverhalten Zustand 4
#define ParamDFA_az04o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o3Send)))
// Ausgabewert Zustand 4 (DPT 1)
#define ParamDFA_az04o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o3Dpt1)))
// Ausgabewert Zustand 4 (DPT 2)
#define ParamDFA_az04o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o3Dpt2)))
// Ausgabewert Zustand 4 (DPT 5)
#define ParamDFA_az04o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o3Dpt5)))
// Ausgabewert Zustand 4 (DPT 5.001)
#define ParamDFA_az04o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o3Dpt5001)))
// Ausgabewert Zustand 4 (DPT 6)
#define ParamDFA_az04o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az04o3Dpt6)))
// Ausgabewert Zustand 4 (DPT 7)
#define ParamDFA_az04o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az04o3Dpt7)))
// Ausgabewert Zustand 4 (DPT 8)
#define ParamDFA_az04o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az04o3Dpt8)))
// Ausgabewert Zustand 4 (DPT 9)
#define ParamDFA_az04o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 4 (DPT 12)
#define ParamDFA_az04o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az04o3Dpt12)))
// Ausgabewert Zustand 4 (DPT 13)
#define ParamDFA_az04o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az04o3Dpt13)))
// Ausgabewert Zustand 4 (DPT 14)
#define ParamDFA_az04o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 4 (DPT 17)
#define ParamDFA_az04o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o3Dpt17)))
// Ausgabewert Zustand 4 (DPT 232)
#define ParamDFA_az04o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az04o3Dpt232)) & DFA_az04o3Dpt232Mask) >> DFA_az04o3Dpt232Shift)
// Sendeverhalten Zustand 4
#define ParamDFA_az04o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o4Send)))
// Ausgabewert Zustand 4 (DPT 1)
#define ParamDFA_az04o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o4Dpt1)))
// Ausgabewert Zustand 4 (DPT 2)
#define ParamDFA_az04o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o4Dpt2)))
// Ausgabewert Zustand 4 (DPT 5)
#define ParamDFA_az04o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o4Dpt5)))
// Ausgabewert Zustand 4 (DPT 5.001)
#define ParamDFA_az04o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o4Dpt5001)))
// Ausgabewert Zustand 4 (DPT 6)
#define ParamDFA_az04o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az04o4Dpt6)))
// Ausgabewert Zustand 4 (DPT 7)
#define ParamDFA_az04o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az04o4Dpt7)))
// Ausgabewert Zustand 4 (DPT 8)
#define ParamDFA_az04o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az04o4Dpt8)))
// Ausgabewert Zustand 4 (DPT 9)
#define ParamDFA_az04o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 4 (DPT 12)
#define ParamDFA_az04o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az04o4Dpt12)))
// Ausgabewert Zustand 4 (DPT 13)
#define ParamDFA_az04o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az04o4Dpt13)))
// Ausgabewert Zustand 4 (DPT 14)
#define ParamDFA_az04o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az04o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 4 (DPT 16)
#define ParamDFA_az04o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az04o4Dpt16)))
#define ParamDFA_az04o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az04o4Dpt16), DFA_az04o4Dpt16Length))
// Ausgabewert Zustand 4 (DPT 17)
#define ParamDFA_az04o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az04o4Dpt17)))
// Ausgabewert Zustand 4 (DPT 232)
#define ParamDFA_az04o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az04o4Dpt232)) & DFA_az04o4Dpt232Mask) >> DFA_az04o4Dpt232Shift)
// trans(05,1)
#define ParamDFA_ad05A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05A)))
// trans(05,2)
#define ParamDFA_ad05B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05B)))
// trans(05,3)
#define ParamDFA_ad05C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05C)))
// trans(05,4)
#define ParamDFA_ad05D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05D)))
// trans(05,5)
#define ParamDFA_ad05E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05E)))
// trans(05,6)
#define ParamDFA_ad05F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05F)))
// trans(05,7)
#define ParamDFA_ad05G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05G)))
// trans(05,8)
#define ParamDFA_ad05H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05H)))
// trans(05,timeout)
#define ParamDFA_ad05T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad05T)))
// Zeitbasis
#define ParamDFA_ad05TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad05TBase)) & DFA_ad05TBaseMask) >> DFA_ad05TBaseShift)
// Zeit
#define ParamDFA_ad05TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad05TTime)) & DFA_ad05TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad05TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad05TTime))))
// Sendeverhalten Zustand 5
#define ParamDFA_az05o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o1Send)))
// Ausgabewert Zustand 5 (DPT 1)
#define ParamDFA_az05o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o1Dpt1)))
// Ausgabewert Zustand 5 (DPT 2)
#define ParamDFA_az05o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o1Dpt2)))
// Ausgabewert Zustand 5 (DPT 5)
#define ParamDFA_az05o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o1Dpt5)))
// Ausgabewert Zustand 5 (DPT 5.001)
#define ParamDFA_az05o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o1Dpt5001)))
// Ausgabewert Zustand 5 (DPT 6)
#define ParamDFA_az05o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az05o1Dpt6)))
// Ausgabewert Zustand 5 (DPT 7)
#define ParamDFA_az05o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az05o1Dpt7)))
// Ausgabewert Zustand 5 (DPT 8)
#define ParamDFA_az05o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az05o1Dpt8)))
// Ausgabewert Zustand 5 (DPT 9)
#define ParamDFA_az05o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 5 (DPT 12)
#define ParamDFA_az05o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az05o1Dpt12)))
// Ausgabewert Zustand 5 (DPT 13)
#define ParamDFA_az05o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az05o1Dpt13)))
// Ausgabewert Zustand 5 (DPT 14)
#define ParamDFA_az05o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 5 (DPT 17)
#define ParamDFA_az05o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o1Dpt17)))
// Ausgabewert Zustand 5 (DPT 232)
#define ParamDFA_az05o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az05o1Dpt232)) & DFA_az05o1Dpt232Mask) >> DFA_az05o1Dpt232Shift)
// Sendeverhalten Zustand 5
#define ParamDFA_az05o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o2Send)))
// Ausgabewert Zustand 5 (DPT 1)
#define ParamDFA_az05o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o2Dpt1)))
// Ausgabewert Zustand 5 (DPT 2)
#define ParamDFA_az05o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o2Dpt2)))
// Ausgabewert Zustand 5 (DPT 5)
#define ParamDFA_az05o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o2Dpt5)))
// Ausgabewert Zustand 5 (DPT 5.001)
#define ParamDFA_az05o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o2Dpt5001)))
// Ausgabewert Zustand 5 (DPT 6)
#define ParamDFA_az05o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az05o2Dpt6)))
// Ausgabewert Zustand 5 (DPT 7)
#define ParamDFA_az05o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az05o2Dpt7)))
// Ausgabewert Zustand 5 (DPT 8)
#define ParamDFA_az05o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az05o2Dpt8)))
// Ausgabewert Zustand 5 (DPT 9)
#define ParamDFA_az05o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 5 (DPT 12)
#define ParamDFA_az05o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az05o2Dpt12)))
// Ausgabewert Zustand 5 (DPT 13)
#define ParamDFA_az05o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az05o2Dpt13)))
// Ausgabewert Zustand 5 (DPT 14)
#define ParamDFA_az05o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 5 (DPT 17)
#define ParamDFA_az05o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o2Dpt17)))
// Ausgabewert Zustand 5 (DPT 232)
#define ParamDFA_az05o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az05o2Dpt232)) & DFA_az05o2Dpt232Mask) >> DFA_az05o2Dpt232Shift)
// Sendeverhalten Zustand 5
#define ParamDFA_az05o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o3Send)))
// Ausgabewert Zustand 5 (DPT 1)
#define ParamDFA_az05o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o3Dpt1)))
// Ausgabewert Zustand 5 (DPT 2)
#define ParamDFA_az05o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o3Dpt2)))
// Ausgabewert Zustand 5 (DPT 5)
#define ParamDFA_az05o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o3Dpt5)))
// Ausgabewert Zustand 5 (DPT 5.001)
#define ParamDFA_az05o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o3Dpt5001)))
// Ausgabewert Zustand 5 (DPT 6)
#define ParamDFA_az05o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az05o3Dpt6)))
// Ausgabewert Zustand 5 (DPT 7)
#define ParamDFA_az05o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az05o3Dpt7)))
// Ausgabewert Zustand 5 (DPT 8)
#define ParamDFA_az05o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az05o3Dpt8)))
// Ausgabewert Zustand 5 (DPT 9)
#define ParamDFA_az05o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 5 (DPT 12)
#define ParamDFA_az05o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az05o3Dpt12)))
// Ausgabewert Zustand 5 (DPT 13)
#define ParamDFA_az05o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az05o3Dpt13)))
// Ausgabewert Zustand 5 (DPT 14)
#define ParamDFA_az05o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 5 (DPT 17)
#define ParamDFA_az05o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o3Dpt17)))
// Ausgabewert Zustand 5 (DPT 232)
#define ParamDFA_az05o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az05o3Dpt232)) & DFA_az05o3Dpt232Mask) >> DFA_az05o3Dpt232Shift)
// Sendeverhalten Zustand 5
#define ParamDFA_az05o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o4Send)))
// Ausgabewert Zustand 5 (DPT 1)
#define ParamDFA_az05o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o4Dpt1)))
// Ausgabewert Zustand 5 (DPT 2)
#define ParamDFA_az05o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o4Dpt2)))
// Ausgabewert Zustand 5 (DPT 5)
#define ParamDFA_az05o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o4Dpt5)))
// Ausgabewert Zustand 5 (DPT 5.001)
#define ParamDFA_az05o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o4Dpt5001)))
// Ausgabewert Zustand 5 (DPT 6)
#define ParamDFA_az05o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az05o4Dpt6)))
// Ausgabewert Zustand 5 (DPT 7)
#define ParamDFA_az05o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az05o4Dpt7)))
// Ausgabewert Zustand 5 (DPT 8)
#define ParamDFA_az05o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az05o4Dpt8)))
// Ausgabewert Zustand 5 (DPT 9)
#define ParamDFA_az05o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 5 (DPT 12)
#define ParamDFA_az05o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az05o4Dpt12)))
// Ausgabewert Zustand 5 (DPT 13)
#define ParamDFA_az05o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az05o4Dpt13)))
// Ausgabewert Zustand 5 (DPT 14)
#define ParamDFA_az05o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az05o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 5 (DPT 16)
#define ParamDFA_az05o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az05o4Dpt16)))
#define ParamDFA_az05o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az05o4Dpt16), DFA_az05o4Dpt16Length))
// Ausgabewert Zustand 5 (DPT 17)
#define ParamDFA_az05o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az05o4Dpt17)))
// Ausgabewert Zustand 5 (DPT 232)
#define ParamDFA_az05o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az05o4Dpt232)) & DFA_az05o4Dpt232Mask) >> DFA_az05o4Dpt232Shift)
// trans(06,1)
#define ParamDFA_ad06A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06A)))
// trans(06,2)
#define ParamDFA_ad06B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06B)))
// trans(06,3)
#define ParamDFA_ad06C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06C)))
// trans(06,4)
#define ParamDFA_ad06D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06D)))
// trans(06,5)
#define ParamDFA_ad06E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06E)))
// trans(06,6)
#define ParamDFA_ad06F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06F)))
// trans(06,7)
#define ParamDFA_ad06G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06G)))
// trans(06,8)
#define ParamDFA_ad06H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06H)))
// trans(06,timeout)
#define ParamDFA_ad06T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad06T)))
// Zeitbasis
#define ParamDFA_ad06TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad06TBase)) & DFA_ad06TBaseMask) >> DFA_ad06TBaseShift)
// Zeit
#define ParamDFA_ad06TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad06TTime)) & DFA_ad06TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad06TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad06TTime))))
// Sendeverhalten Zustand 6
#define ParamDFA_az06o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o1Send)))
// Ausgabewert Zustand 6 (DPT 1)
#define ParamDFA_az06o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o1Dpt1)))
// Ausgabewert Zustand 6 (DPT 2)
#define ParamDFA_az06o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o1Dpt2)))
// Ausgabewert Zustand 6 (DPT 5)
#define ParamDFA_az06o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o1Dpt5)))
// Ausgabewert Zustand 6 (DPT 5.001)
#define ParamDFA_az06o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o1Dpt5001)))
// Ausgabewert Zustand 6 (DPT 6)
#define ParamDFA_az06o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az06o1Dpt6)))
// Ausgabewert Zustand 6 (DPT 7)
#define ParamDFA_az06o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az06o1Dpt7)))
// Ausgabewert Zustand 6 (DPT 8)
#define ParamDFA_az06o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az06o1Dpt8)))
// Ausgabewert Zustand 6 (DPT 9)
#define ParamDFA_az06o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 6 (DPT 12)
#define ParamDFA_az06o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az06o1Dpt12)))
// Ausgabewert Zustand 6 (DPT 13)
#define ParamDFA_az06o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az06o1Dpt13)))
// Ausgabewert Zustand 6 (DPT 14)
#define ParamDFA_az06o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 6 (DPT 17)
#define ParamDFA_az06o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o1Dpt17)))
// Ausgabewert Zustand 6 (DPT 232)
#define ParamDFA_az06o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az06o1Dpt232)) & DFA_az06o1Dpt232Mask) >> DFA_az06o1Dpt232Shift)
// Sendeverhalten Zustand 6
#define ParamDFA_az06o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o2Send)))
// Ausgabewert Zustand 6 (DPT 1)
#define ParamDFA_az06o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o2Dpt1)))
// Ausgabewert Zustand 6 (DPT 2)
#define ParamDFA_az06o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o2Dpt2)))
// Ausgabewert Zustand 6 (DPT 5)
#define ParamDFA_az06o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o2Dpt5)))
// Ausgabewert Zustand 6 (DPT 5.001)
#define ParamDFA_az06o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o2Dpt5001)))
// Ausgabewert Zustand 6 (DPT 6)
#define ParamDFA_az06o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az06o2Dpt6)))
// Ausgabewert Zustand 6 (DPT 7)
#define ParamDFA_az06o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az06o2Dpt7)))
// Ausgabewert Zustand 6 (DPT 8)
#define ParamDFA_az06o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az06o2Dpt8)))
// Ausgabewert Zustand 6 (DPT 9)
#define ParamDFA_az06o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 6 (DPT 12)
#define ParamDFA_az06o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az06o2Dpt12)))
// Ausgabewert Zustand 6 (DPT 13)
#define ParamDFA_az06o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az06o2Dpt13)))
// Ausgabewert Zustand 6 (DPT 14)
#define ParamDFA_az06o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 6 (DPT 17)
#define ParamDFA_az06o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o2Dpt17)))
// Ausgabewert Zustand 6 (DPT 232)
#define ParamDFA_az06o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az06o2Dpt232)) & DFA_az06o2Dpt232Mask) >> DFA_az06o2Dpt232Shift)
// Sendeverhalten Zustand 6
#define ParamDFA_az06o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o3Send)))
// Ausgabewert Zustand 6 (DPT 1)
#define ParamDFA_az06o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o3Dpt1)))
// Ausgabewert Zustand 6 (DPT 2)
#define ParamDFA_az06o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o3Dpt2)))
// Ausgabewert Zustand 6 (DPT 5)
#define ParamDFA_az06o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o3Dpt5)))
// Ausgabewert Zustand 6 (DPT 5.001)
#define ParamDFA_az06o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o3Dpt5001)))
// Ausgabewert Zustand 6 (DPT 6)
#define ParamDFA_az06o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az06o3Dpt6)))
// Ausgabewert Zustand 6 (DPT 7)
#define ParamDFA_az06o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az06o3Dpt7)))
// Ausgabewert Zustand 6 (DPT 8)
#define ParamDFA_az06o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az06o3Dpt8)))
// Ausgabewert Zustand 6 (DPT 9)
#define ParamDFA_az06o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 6 (DPT 12)
#define ParamDFA_az06o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az06o3Dpt12)))
// Ausgabewert Zustand 6 (DPT 13)
#define ParamDFA_az06o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az06o3Dpt13)))
// Ausgabewert Zustand 6 (DPT 14)
#define ParamDFA_az06o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 6 (DPT 17)
#define ParamDFA_az06o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o3Dpt17)))
// Ausgabewert Zustand 6 (DPT 232)
#define ParamDFA_az06o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az06o3Dpt232)) & DFA_az06o3Dpt232Mask) >> DFA_az06o3Dpt232Shift)
// Sendeverhalten Zustand 6
#define ParamDFA_az06o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o4Send)))
// Ausgabewert Zustand 6 (DPT 1)
#define ParamDFA_az06o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o4Dpt1)))
// Ausgabewert Zustand 6 (DPT 2)
#define ParamDFA_az06o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o4Dpt2)))
// Ausgabewert Zustand 6 (DPT 5)
#define ParamDFA_az06o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o4Dpt5)))
// Ausgabewert Zustand 6 (DPT 5.001)
#define ParamDFA_az06o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o4Dpt5001)))
// Ausgabewert Zustand 6 (DPT 6)
#define ParamDFA_az06o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az06o4Dpt6)))
// Ausgabewert Zustand 6 (DPT 7)
#define ParamDFA_az06o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az06o4Dpt7)))
// Ausgabewert Zustand 6 (DPT 8)
#define ParamDFA_az06o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az06o4Dpt8)))
// Ausgabewert Zustand 6 (DPT 9)
#define ParamDFA_az06o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 6 (DPT 12)
#define ParamDFA_az06o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az06o4Dpt12)))
// Ausgabewert Zustand 6 (DPT 13)
#define ParamDFA_az06o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az06o4Dpt13)))
// Ausgabewert Zustand 6 (DPT 14)
#define ParamDFA_az06o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az06o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 6 (DPT 16)
#define ParamDFA_az06o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az06o4Dpt16)))
#define ParamDFA_az06o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az06o4Dpt16), DFA_az06o4Dpt16Length))
// Ausgabewert Zustand 6 (DPT 17)
#define ParamDFA_az06o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az06o4Dpt17)))
// Ausgabewert Zustand 6 (DPT 232)
#define ParamDFA_az06o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az06o4Dpt232)) & DFA_az06o4Dpt232Mask) >> DFA_az06o4Dpt232Shift)
// trans(07,1)
#define ParamDFA_ad07A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07A)))
// trans(07,2)
#define ParamDFA_ad07B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07B)))
// trans(07,3)
#define ParamDFA_ad07C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07C)))
// trans(07,4)
#define ParamDFA_ad07D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07D)))
// trans(07,5)
#define ParamDFA_ad07E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07E)))
// trans(07,6)
#define ParamDFA_ad07F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07F)))
// trans(07,7)
#define ParamDFA_ad07G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07G)))
// trans(07,8)
#define ParamDFA_ad07H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07H)))
// trans(07,timeout)
#define ParamDFA_ad07T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad07T)))
// Zeitbasis
#define ParamDFA_ad07TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad07TBase)) & DFA_ad07TBaseMask) >> DFA_ad07TBaseShift)
// Zeit
#define ParamDFA_ad07TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad07TTime)) & DFA_ad07TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad07TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad07TTime))))
// Sendeverhalten Zustand 7
#define ParamDFA_az07o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o1Send)))
// Ausgabewert Zustand 7 (DPT 1)
#define ParamDFA_az07o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o1Dpt1)))
// Ausgabewert Zustand 7 (DPT 2)
#define ParamDFA_az07o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o1Dpt2)))
// Ausgabewert Zustand 7 (DPT 5)
#define ParamDFA_az07o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o1Dpt5)))
// Ausgabewert Zustand 7 (DPT 5.001)
#define ParamDFA_az07o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o1Dpt5001)))
// Ausgabewert Zustand 7 (DPT 6)
#define ParamDFA_az07o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az07o1Dpt6)))
// Ausgabewert Zustand 7 (DPT 7)
#define ParamDFA_az07o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az07o1Dpt7)))
// Ausgabewert Zustand 7 (DPT 8)
#define ParamDFA_az07o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az07o1Dpt8)))
// Ausgabewert Zustand 7 (DPT 9)
#define ParamDFA_az07o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 7 (DPT 12)
#define ParamDFA_az07o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az07o1Dpt12)))
// Ausgabewert Zustand 7 (DPT 13)
#define ParamDFA_az07o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az07o1Dpt13)))
// Ausgabewert Zustand 7 (DPT 14)
#define ParamDFA_az07o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 7 (DPT 17)
#define ParamDFA_az07o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o1Dpt17)))
// Ausgabewert Zustand 7 (DPT 232)
#define ParamDFA_az07o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az07o1Dpt232)) & DFA_az07o1Dpt232Mask) >> DFA_az07o1Dpt232Shift)
// Sendeverhalten Zustand 7
#define ParamDFA_az07o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o2Send)))
// Ausgabewert Zustand 7 (DPT 1)
#define ParamDFA_az07o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o2Dpt1)))
// Ausgabewert Zustand 7 (DPT 2)
#define ParamDFA_az07o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o2Dpt2)))
// Ausgabewert Zustand 7 (DPT 5)
#define ParamDFA_az07o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o2Dpt5)))
// Ausgabewert Zustand 7 (DPT 5.001)
#define ParamDFA_az07o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o2Dpt5001)))
// Ausgabewert Zustand 7 (DPT 6)
#define ParamDFA_az07o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az07o2Dpt6)))
// Ausgabewert Zustand 7 (DPT 7)
#define ParamDFA_az07o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az07o2Dpt7)))
// Ausgabewert Zustand 7 (DPT 8)
#define ParamDFA_az07o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az07o2Dpt8)))
// Ausgabewert Zustand 7 (DPT 9)
#define ParamDFA_az07o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 7 (DPT 12)
#define ParamDFA_az07o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az07o2Dpt12)))
// Ausgabewert Zustand 7 (DPT 13)
#define ParamDFA_az07o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az07o2Dpt13)))
// Ausgabewert Zustand 7 (DPT 14)
#define ParamDFA_az07o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 7 (DPT 17)
#define ParamDFA_az07o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o2Dpt17)))
// Ausgabewert Zustand 7 (DPT 232)
#define ParamDFA_az07o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az07o2Dpt232)) & DFA_az07o2Dpt232Mask) >> DFA_az07o2Dpt232Shift)
// Sendeverhalten Zustand 7
#define ParamDFA_az07o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o3Send)))
// Ausgabewert Zustand 7 (DPT 1)
#define ParamDFA_az07o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o3Dpt1)))
// Ausgabewert Zustand 7 (DPT 2)
#define ParamDFA_az07o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o3Dpt2)))
// Ausgabewert Zustand 7 (DPT 5)
#define ParamDFA_az07o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o3Dpt5)))
// Ausgabewert Zustand 7 (DPT 5.001)
#define ParamDFA_az07o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o3Dpt5001)))
// Ausgabewert Zustand 7 (DPT 6)
#define ParamDFA_az07o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az07o3Dpt6)))
// Ausgabewert Zustand 7 (DPT 7)
#define ParamDFA_az07o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az07o3Dpt7)))
// Ausgabewert Zustand 7 (DPT 8)
#define ParamDFA_az07o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az07o3Dpt8)))
// Ausgabewert Zustand 7 (DPT 9)
#define ParamDFA_az07o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 7 (DPT 12)
#define ParamDFA_az07o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az07o3Dpt12)))
// Ausgabewert Zustand 7 (DPT 13)
#define ParamDFA_az07o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az07o3Dpt13)))
// Ausgabewert Zustand 7 (DPT 14)
#define ParamDFA_az07o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 7 (DPT 17)
#define ParamDFA_az07o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o3Dpt17)))
// Ausgabewert Zustand 7 (DPT 232)
#define ParamDFA_az07o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az07o3Dpt232)) & DFA_az07o3Dpt232Mask) >> DFA_az07o3Dpt232Shift)
// Sendeverhalten Zustand 7
#define ParamDFA_az07o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o4Send)))
// Ausgabewert Zustand 7 (DPT 1)
#define ParamDFA_az07o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o4Dpt1)))
// Ausgabewert Zustand 7 (DPT 2)
#define ParamDFA_az07o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o4Dpt2)))
// Ausgabewert Zustand 7 (DPT 5)
#define ParamDFA_az07o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o4Dpt5)))
// Ausgabewert Zustand 7 (DPT 5.001)
#define ParamDFA_az07o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o4Dpt5001)))
// Ausgabewert Zustand 7 (DPT 6)
#define ParamDFA_az07o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az07o4Dpt6)))
// Ausgabewert Zustand 7 (DPT 7)
#define ParamDFA_az07o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az07o4Dpt7)))
// Ausgabewert Zustand 7 (DPT 8)
#define ParamDFA_az07o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az07o4Dpt8)))
// Ausgabewert Zustand 7 (DPT 9)
#define ParamDFA_az07o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 7 (DPT 12)
#define ParamDFA_az07o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az07o4Dpt12)))
// Ausgabewert Zustand 7 (DPT 13)
#define ParamDFA_az07o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az07o4Dpt13)))
// Ausgabewert Zustand 7 (DPT 14)
#define ParamDFA_az07o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az07o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 7 (DPT 16)
#define ParamDFA_az07o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az07o4Dpt16)))
#define ParamDFA_az07o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az07o4Dpt16), DFA_az07o4Dpt16Length))
// Ausgabewert Zustand 7 (DPT 17)
#define ParamDFA_az07o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az07o4Dpt17)))
// Ausgabewert Zustand 7 (DPT 232)
#define ParamDFA_az07o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az07o4Dpt232)) & DFA_az07o4Dpt232Mask) >> DFA_az07o4Dpt232Shift)
// trans(08,1)
#define ParamDFA_ad08A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08A)))
// trans(08,2)
#define ParamDFA_ad08B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08B)))
// trans(08,3)
#define ParamDFA_ad08C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08C)))
// trans(08,4)
#define ParamDFA_ad08D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08D)))
// trans(08,5)
#define ParamDFA_ad08E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08E)))
// trans(08,6)
#define ParamDFA_ad08F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08F)))
// trans(08,7)
#define ParamDFA_ad08G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08G)))
// trans(08,8)
#define ParamDFA_ad08H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08H)))
// trans(08,timeout)
#define ParamDFA_ad08T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad08T)))
// Zeitbasis
#define ParamDFA_ad08TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad08TBase)) & DFA_ad08TBaseMask) >> DFA_ad08TBaseShift)
// Zeit
#define ParamDFA_ad08TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad08TTime)) & DFA_ad08TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad08TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad08TTime))))
// Sendeverhalten Zustand 8
#define ParamDFA_az08o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o1Send)))
// Ausgabewert Zustand 8 (DPT 1)
#define ParamDFA_az08o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o1Dpt1)))
// Ausgabewert Zustand 8 (DPT 2)
#define ParamDFA_az08o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o1Dpt2)))
// Ausgabewert Zustand 8 (DPT 5)
#define ParamDFA_az08o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o1Dpt5)))
// Ausgabewert Zustand 8 (DPT 5.001)
#define ParamDFA_az08o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o1Dpt5001)))
// Ausgabewert Zustand 8 (DPT 6)
#define ParamDFA_az08o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az08o1Dpt6)))
// Ausgabewert Zustand 8 (DPT 7)
#define ParamDFA_az08o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az08o1Dpt7)))
// Ausgabewert Zustand 8 (DPT 8)
#define ParamDFA_az08o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az08o1Dpt8)))
// Ausgabewert Zustand 8 (DPT 9)
#define ParamDFA_az08o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 8 (DPT 12)
#define ParamDFA_az08o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az08o1Dpt12)))
// Ausgabewert Zustand 8 (DPT 13)
#define ParamDFA_az08o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az08o1Dpt13)))
// Ausgabewert Zustand 8 (DPT 14)
#define ParamDFA_az08o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 8 (DPT 17)
#define ParamDFA_az08o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o1Dpt17)))
// Ausgabewert Zustand 8 (DPT 232)
#define ParamDFA_az08o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az08o1Dpt232)) & DFA_az08o1Dpt232Mask) >> DFA_az08o1Dpt232Shift)
// Sendeverhalten Zustand 8
#define ParamDFA_az08o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o2Send)))
// Ausgabewert Zustand 8 (DPT 1)
#define ParamDFA_az08o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o2Dpt1)))
// Ausgabewert Zustand 8 (DPT 2)
#define ParamDFA_az08o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o2Dpt2)))
// Ausgabewert Zustand 8 (DPT 5)
#define ParamDFA_az08o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o2Dpt5)))
// Ausgabewert Zustand 8 (DPT 5.001)
#define ParamDFA_az08o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o2Dpt5001)))
// Ausgabewert Zustand 8 (DPT 6)
#define ParamDFA_az08o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az08o2Dpt6)))
// Ausgabewert Zustand 8 (DPT 7)
#define ParamDFA_az08o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az08o2Dpt7)))
// Ausgabewert Zustand 8 (DPT 8)
#define ParamDFA_az08o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az08o2Dpt8)))
// Ausgabewert Zustand 8 (DPT 9)
#define ParamDFA_az08o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 8 (DPT 12)
#define ParamDFA_az08o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az08o2Dpt12)))
// Ausgabewert Zustand 8 (DPT 13)
#define ParamDFA_az08o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az08o2Dpt13)))
// Ausgabewert Zustand 8 (DPT 14)
#define ParamDFA_az08o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 8 (DPT 17)
#define ParamDFA_az08o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o2Dpt17)))
// Ausgabewert Zustand 8 (DPT 232)
#define ParamDFA_az08o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az08o2Dpt232)) & DFA_az08o2Dpt232Mask) >> DFA_az08o2Dpt232Shift)
// Sendeverhalten Zustand 8
#define ParamDFA_az08o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o3Send)))
// Ausgabewert Zustand 8 (DPT 1)
#define ParamDFA_az08o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o3Dpt1)))
// Ausgabewert Zustand 8 (DPT 2)
#define ParamDFA_az08o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o3Dpt2)))
// Ausgabewert Zustand 8 (DPT 5)
#define ParamDFA_az08o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o3Dpt5)))
// Ausgabewert Zustand 8 (DPT 5.001)
#define ParamDFA_az08o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o3Dpt5001)))
// Ausgabewert Zustand 8 (DPT 6)
#define ParamDFA_az08o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az08o3Dpt6)))
// Ausgabewert Zustand 8 (DPT 7)
#define ParamDFA_az08o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az08o3Dpt7)))
// Ausgabewert Zustand 8 (DPT 8)
#define ParamDFA_az08o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az08o3Dpt8)))
// Ausgabewert Zustand 8 (DPT 9)
#define ParamDFA_az08o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 8 (DPT 12)
#define ParamDFA_az08o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az08o3Dpt12)))
// Ausgabewert Zustand 8 (DPT 13)
#define ParamDFA_az08o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az08o3Dpt13)))
// Ausgabewert Zustand 8 (DPT 14)
#define ParamDFA_az08o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 8 (DPT 17)
#define ParamDFA_az08o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o3Dpt17)))
// Ausgabewert Zustand 8 (DPT 232)
#define ParamDFA_az08o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az08o3Dpt232)) & DFA_az08o3Dpt232Mask) >> DFA_az08o3Dpt232Shift)
// Sendeverhalten Zustand 8
#define ParamDFA_az08o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o4Send)))
// Ausgabewert Zustand 8 (DPT 1)
#define ParamDFA_az08o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o4Dpt1)))
// Ausgabewert Zustand 8 (DPT 2)
#define ParamDFA_az08o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o4Dpt2)))
// Ausgabewert Zustand 8 (DPT 5)
#define ParamDFA_az08o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o4Dpt5)))
// Ausgabewert Zustand 8 (DPT 5.001)
#define ParamDFA_az08o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o4Dpt5001)))
// Ausgabewert Zustand 8 (DPT 6)
#define ParamDFA_az08o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az08o4Dpt6)))
// Ausgabewert Zustand 8 (DPT 7)
#define ParamDFA_az08o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az08o4Dpt7)))
// Ausgabewert Zustand 8 (DPT 8)
#define ParamDFA_az08o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az08o4Dpt8)))
// Ausgabewert Zustand 8 (DPT 9)
#define ParamDFA_az08o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 8 (DPT 12)
#define ParamDFA_az08o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az08o4Dpt12)))
// Ausgabewert Zustand 8 (DPT 13)
#define ParamDFA_az08o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az08o4Dpt13)))
// Ausgabewert Zustand 8 (DPT 14)
#define ParamDFA_az08o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az08o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 8 (DPT 16)
#define ParamDFA_az08o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az08o4Dpt16)))
#define ParamDFA_az08o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az08o4Dpt16), DFA_az08o4Dpt16Length))
// Ausgabewert Zustand 8 (DPT 17)
#define ParamDFA_az08o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az08o4Dpt17)))
// Ausgabewert Zustand 8 (DPT 232)
#define ParamDFA_az08o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az08o4Dpt232)) & DFA_az08o4Dpt232Mask) >> DFA_az08o4Dpt232Shift)
// trans(09,1)
#define ParamDFA_ad09A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09A)))
// trans(09,2)
#define ParamDFA_ad09B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09B)))
// trans(09,3)
#define ParamDFA_ad09C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09C)))
// trans(09,4)
#define ParamDFA_ad09D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09D)))
// trans(09,5)
#define ParamDFA_ad09E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09E)))
// trans(09,6)
#define ParamDFA_ad09F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09F)))
// trans(09,7)
#define ParamDFA_ad09G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09G)))
// trans(09,8)
#define ParamDFA_ad09H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09H)))
// trans(09,timeout)
#define ParamDFA_ad09T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad09T)))
// Zeitbasis
#define ParamDFA_ad09TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad09TBase)) & DFA_ad09TBaseMask) >> DFA_ad09TBaseShift)
// Zeit
#define ParamDFA_ad09TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad09TTime)) & DFA_ad09TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad09TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad09TTime))))
// Sendeverhalten Zustand 9
#define ParamDFA_az09o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o1Send)))
// Ausgabewert Zustand 9 (DPT 1)
#define ParamDFA_az09o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o1Dpt1)))
// Ausgabewert Zustand 9 (DPT 2)
#define ParamDFA_az09o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o1Dpt2)))
// Ausgabewert Zustand 9 (DPT 5)
#define ParamDFA_az09o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o1Dpt5)))
// Ausgabewert Zustand 9 (DPT 5.001)
#define ParamDFA_az09o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o1Dpt5001)))
// Ausgabewert Zustand 9 (DPT 6)
#define ParamDFA_az09o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az09o1Dpt6)))
// Ausgabewert Zustand 9 (DPT 7)
#define ParamDFA_az09o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az09o1Dpt7)))
// Ausgabewert Zustand 9 (DPT 8)
#define ParamDFA_az09o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az09o1Dpt8)))
// Ausgabewert Zustand 9 (DPT 9)
#define ParamDFA_az09o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 9 (DPT 12)
#define ParamDFA_az09o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az09o1Dpt12)))
// Ausgabewert Zustand 9 (DPT 13)
#define ParamDFA_az09o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az09o1Dpt13)))
// Ausgabewert Zustand 9 (DPT 14)
#define ParamDFA_az09o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 9 (DPT 17)
#define ParamDFA_az09o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o1Dpt17)))
// Ausgabewert Zustand 9 (DPT 232)
#define ParamDFA_az09o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az09o1Dpt232)) & DFA_az09o1Dpt232Mask) >> DFA_az09o1Dpt232Shift)
// Sendeverhalten Zustand 9
#define ParamDFA_az09o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o2Send)))
// Ausgabewert Zustand 9 (DPT 1)
#define ParamDFA_az09o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o2Dpt1)))
// Ausgabewert Zustand 9 (DPT 2)
#define ParamDFA_az09o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o2Dpt2)))
// Ausgabewert Zustand 9 (DPT 5)
#define ParamDFA_az09o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o2Dpt5)))
// Ausgabewert Zustand 9 (DPT 5.001)
#define ParamDFA_az09o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o2Dpt5001)))
// Ausgabewert Zustand 9 (DPT 6)
#define ParamDFA_az09o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az09o2Dpt6)))
// Ausgabewert Zustand 9 (DPT 7)
#define ParamDFA_az09o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az09o2Dpt7)))
// Ausgabewert Zustand 9 (DPT 8)
#define ParamDFA_az09o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az09o2Dpt8)))
// Ausgabewert Zustand 9 (DPT 9)
#define ParamDFA_az09o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 9 (DPT 12)
#define ParamDFA_az09o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az09o2Dpt12)))
// Ausgabewert Zustand 9 (DPT 13)
#define ParamDFA_az09o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az09o2Dpt13)))
// Ausgabewert Zustand 9 (DPT 14)
#define ParamDFA_az09o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 9 (DPT 17)
#define ParamDFA_az09o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o2Dpt17)))
// Ausgabewert Zustand 9 (DPT 232)
#define ParamDFA_az09o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az09o2Dpt232)) & DFA_az09o2Dpt232Mask) >> DFA_az09o2Dpt232Shift)
// Sendeverhalten Zustand 9
#define ParamDFA_az09o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o3Send)))
// Ausgabewert Zustand 9 (DPT 1)
#define ParamDFA_az09o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o3Dpt1)))
// Ausgabewert Zustand 9 (DPT 2)
#define ParamDFA_az09o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o3Dpt2)))
// Ausgabewert Zustand 9 (DPT 5)
#define ParamDFA_az09o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o3Dpt5)))
// Ausgabewert Zustand 9 (DPT 5.001)
#define ParamDFA_az09o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o3Dpt5001)))
// Ausgabewert Zustand 9 (DPT 6)
#define ParamDFA_az09o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az09o3Dpt6)))
// Ausgabewert Zustand 9 (DPT 7)
#define ParamDFA_az09o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az09o3Dpt7)))
// Ausgabewert Zustand 9 (DPT 8)
#define ParamDFA_az09o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az09o3Dpt8)))
// Ausgabewert Zustand 9 (DPT 9)
#define ParamDFA_az09o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 9 (DPT 12)
#define ParamDFA_az09o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az09o3Dpt12)))
// Ausgabewert Zustand 9 (DPT 13)
#define ParamDFA_az09o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az09o3Dpt13)))
// Ausgabewert Zustand 9 (DPT 14)
#define ParamDFA_az09o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 9 (DPT 17)
#define ParamDFA_az09o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o3Dpt17)))
// Ausgabewert Zustand 9 (DPT 232)
#define ParamDFA_az09o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az09o3Dpt232)) & DFA_az09o3Dpt232Mask) >> DFA_az09o3Dpt232Shift)
// Sendeverhalten Zustand 9
#define ParamDFA_az09o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o4Send)))
// Ausgabewert Zustand 9 (DPT 1)
#define ParamDFA_az09o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o4Dpt1)))
// Ausgabewert Zustand 9 (DPT 2)
#define ParamDFA_az09o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o4Dpt2)))
// Ausgabewert Zustand 9 (DPT 5)
#define ParamDFA_az09o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o4Dpt5)))
// Ausgabewert Zustand 9 (DPT 5.001)
#define ParamDFA_az09o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o4Dpt5001)))
// Ausgabewert Zustand 9 (DPT 6)
#define ParamDFA_az09o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az09o4Dpt6)))
// Ausgabewert Zustand 9 (DPT 7)
#define ParamDFA_az09o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az09o4Dpt7)))
// Ausgabewert Zustand 9 (DPT 8)
#define ParamDFA_az09o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az09o4Dpt8)))
// Ausgabewert Zustand 9 (DPT 9)
#define ParamDFA_az09o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 9 (DPT 12)
#define ParamDFA_az09o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az09o4Dpt12)))
// Ausgabewert Zustand 9 (DPT 13)
#define ParamDFA_az09o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az09o4Dpt13)))
// Ausgabewert Zustand 9 (DPT 14)
#define ParamDFA_az09o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az09o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 9 (DPT 16)
#define ParamDFA_az09o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az09o4Dpt16)))
#define ParamDFA_az09o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az09o4Dpt16), DFA_az09o4Dpt16Length))
// Ausgabewert Zustand 9 (DPT 17)
#define ParamDFA_az09o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az09o4Dpt17)))
// Ausgabewert Zustand 9 (DPT 232)
#define ParamDFA_az09o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az09o4Dpt232)) & DFA_az09o4Dpt232Mask) >> DFA_az09o4Dpt232Shift)
// trans(10,1)
#define ParamDFA_ad10A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10A)))
// trans(10,2)
#define ParamDFA_ad10B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10B)))
// trans(10,3)
#define ParamDFA_ad10C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10C)))
// trans(10,4)
#define ParamDFA_ad10D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10D)))
// trans(10,5)
#define ParamDFA_ad10E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10E)))
// trans(10,6)
#define ParamDFA_ad10F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10F)))
// trans(10,7)
#define ParamDFA_ad10G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10G)))
// trans(10,8)
#define ParamDFA_ad10H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10H)))
// trans(10,timeout)
#define ParamDFA_ad10T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad10T)))
// Zeitbasis
#define ParamDFA_ad10TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad10TBase)) & DFA_ad10TBaseMask) >> DFA_ad10TBaseShift)
// Zeit
#define ParamDFA_ad10TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad10TTime)) & DFA_ad10TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad10TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad10TTime))))
// Sendeverhalten Zustand 10
#define ParamDFA_az10o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o1Send)))
// Ausgabewert Zustand 10 (DPT 1)
#define ParamDFA_az10o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o1Dpt1)))
// Ausgabewert Zustand 10 (DPT 2)
#define ParamDFA_az10o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o1Dpt2)))
// Ausgabewert Zustand 10 (DPT 5)
#define ParamDFA_az10o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o1Dpt5)))
// Ausgabewert Zustand 10 (DPT 5.001)
#define ParamDFA_az10o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o1Dpt5001)))
// Ausgabewert Zustand 10 (DPT 6)
#define ParamDFA_az10o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az10o1Dpt6)))
// Ausgabewert Zustand 10 (DPT 7)
#define ParamDFA_az10o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az10o1Dpt7)))
// Ausgabewert Zustand 10 (DPT 8)
#define ParamDFA_az10o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az10o1Dpt8)))
// Ausgabewert Zustand 10 (DPT 9)
#define ParamDFA_az10o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 10 (DPT 12)
#define ParamDFA_az10o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az10o1Dpt12)))
// Ausgabewert Zustand 10 (DPT 13)
#define ParamDFA_az10o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az10o1Dpt13)))
// Ausgabewert Zustand 10 (DPT 14)
#define ParamDFA_az10o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 10 (DPT 17)
#define ParamDFA_az10o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o1Dpt17)))
// Ausgabewert Zustand 10 (DPT 232)
#define ParamDFA_az10o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az10o1Dpt232)) & DFA_az10o1Dpt232Mask) >> DFA_az10o1Dpt232Shift)
// Sendeverhalten Zustand 10
#define ParamDFA_az10o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o2Send)))
// Ausgabewert Zustand 10 (DPT 1)
#define ParamDFA_az10o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o2Dpt1)))
// Ausgabewert Zustand 10 (DPT 2)
#define ParamDFA_az10o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o2Dpt2)))
// Ausgabewert Zustand 10 (DPT 5)
#define ParamDFA_az10o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o2Dpt5)))
// Ausgabewert Zustand 10 (DPT 5.001)
#define ParamDFA_az10o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o2Dpt5001)))
// Ausgabewert Zustand 10 (DPT 6)
#define ParamDFA_az10o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az10o2Dpt6)))
// Ausgabewert Zustand 10 (DPT 7)
#define ParamDFA_az10o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az10o2Dpt7)))
// Ausgabewert Zustand 10 (DPT 8)
#define ParamDFA_az10o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az10o2Dpt8)))
// Ausgabewert Zustand 10 (DPT 9)
#define ParamDFA_az10o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 10 (DPT 12)
#define ParamDFA_az10o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az10o2Dpt12)))
// Ausgabewert Zustand 10 (DPT 13)
#define ParamDFA_az10o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az10o2Dpt13)))
// Ausgabewert Zustand 10 (DPT 14)
#define ParamDFA_az10o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 10 (DPT 17)
#define ParamDFA_az10o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o2Dpt17)))
// Ausgabewert Zustand 10 (DPT 232)
#define ParamDFA_az10o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az10o2Dpt232)) & DFA_az10o2Dpt232Mask) >> DFA_az10o2Dpt232Shift)
// Sendeverhalten Zustand 10
#define ParamDFA_az10o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o3Send)))
// Ausgabewert Zustand 10 (DPT 1)
#define ParamDFA_az10o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o3Dpt1)))
// Ausgabewert Zustand 10 (DPT 2)
#define ParamDFA_az10o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o3Dpt2)))
// Ausgabewert Zustand 10 (DPT 5)
#define ParamDFA_az10o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o3Dpt5)))
// Ausgabewert Zustand 10 (DPT 5.001)
#define ParamDFA_az10o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o3Dpt5001)))
// Ausgabewert Zustand 10 (DPT 6)
#define ParamDFA_az10o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az10o3Dpt6)))
// Ausgabewert Zustand 10 (DPT 7)
#define ParamDFA_az10o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az10o3Dpt7)))
// Ausgabewert Zustand 10 (DPT 8)
#define ParamDFA_az10o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az10o3Dpt8)))
// Ausgabewert Zustand 10 (DPT 9)
#define ParamDFA_az10o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 10 (DPT 12)
#define ParamDFA_az10o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az10o3Dpt12)))
// Ausgabewert Zustand 10 (DPT 13)
#define ParamDFA_az10o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az10o3Dpt13)))
// Ausgabewert Zustand 10 (DPT 14)
#define ParamDFA_az10o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 10 (DPT 17)
#define ParamDFA_az10o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o3Dpt17)))
// Ausgabewert Zustand 10 (DPT 232)
#define ParamDFA_az10o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az10o3Dpt232)) & DFA_az10o3Dpt232Mask) >> DFA_az10o3Dpt232Shift)
// Sendeverhalten Zustand 10
#define ParamDFA_az10o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o4Send)))
// Ausgabewert Zustand 10 (DPT 1)
#define ParamDFA_az10o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o4Dpt1)))
// Ausgabewert Zustand 10 (DPT 2)
#define ParamDFA_az10o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o4Dpt2)))
// Ausgabewert Zustand 10 (DPT 5)
#define ParamDFA_az10o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o4Dpt5)))
// Ausgabewert Zustand 10 (DPT 5.001)
#define ParamDFA_az10o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o4Dpt5001)))
// Ausgabewert Zustand 10 (DPT 6)
#define ParamDFA_az10o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az10o4Dpt6)))
// Ausgabewert Zustand 10 (DPT 7)
#define ParamDFA_az10o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az10o4Dpt7)))
// Ausgabewert Zustand 10 (DPT 8)
#define ParamDFA_az10o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az10o4Dpt8)))
// Ausgabewert Zustand 10 (DPT 9)
#define ParamDFA_az10o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 10 (DPT 12)
#define ParamDFA_az10o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az10o4Dpt12)))
// Ausgabewert Zustand 10 (DPT 13)
#define ParamDFA_az10o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az10o4Dpt13)))
// Ausgabewert Zustand 10 (DPT 14)
#define ParamDFA_az10o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az10o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 10 (DPT 16)
#define ParamDFA_az10o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az10o4Dpt16)))
#define ParamDFA_az10o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az10o4Dpt16), DFA_az10o4Dpt16Length))
// Ausgabewert Zustand 10 (DPT 17)
#define ParamDFA_az10o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az10o4Dpt17)))
// Ausgabewert Zustand 10 (DPT 232)
#define ParamDFA_az10o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az10o4Dpt232)) & DFA_az10o4Dpt232Mask) >> DFA_az10o4Dpt232Shift)
// trans(11,1)
#define ParamDFA_ad11A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11A)))
// trans(11,2)
#define ParamDFA_ad11B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11B)))
// trans(11,3)
#define ParamDFA_ad11C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11C)))
// trans(11,4)
#define ParamDFA_ad11D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11D)))
// trans(11,5)
#define ParamDFA_ad11E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11E)))
// trans(11,6)
#define ParamDFA_ad11F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11F)))
// trans(11,7)
#define ParamDFA_ad11G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11G)))
// trans(11,8)
#define ParamDFA_ad11H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11H)))
// trans(11,timeout)
#define ParamDFA_ad11T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad11T)))
// Zeitbasis
#define ParamDFA_ad11TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad11TBase)) & DFA_ad11TBaseMask) >> DFA_ad11TBaseShift)
// Zeit
#define ParamDFA_ad11TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad11TTime)) & DFA_ad11TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad11TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad11TTime))))
// Sendeverhalten Zustand 11
#define ParamDFA_az11o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o1Send)))
// Ausgabewert Zustand 11 (DPT 1)
#define ParamDFA_az11o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o1Dpt1)))
// Ausgabewert Zustand 11 (DPT 2)
#define ParamDFA_az11o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o1Dpt2)))
// Ausgabewert Zustand 11 (DPT 5)
#define ParamDFA_az11o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o1Dpt5)))
// Ausgabewert Zustand 11 (DPT 5.001)
#define ParamDFA_az11o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o1Dpt5001)))
// Ausgabewert Zustand 11 (DPT 6)
#define ParamDFA_az11o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az11o1Dpt6)))
// Ausgabewert Zustand 11 (DPT 7)
#define ParamDFA_az11o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az11o1Dpt7)))
// Ausgabewert Zustand 11 (DPT 8)
#define ParamDFA_az11o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az11o1Dpt8)))
// Ausgabewert Zustand 11 (DPT 9)
#define ParamDFA_az11o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 11 (DPT 12)
#define ParamDFA_az11o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az11o1Dpt12)))
// Ausgabewert Zustand 11 (DPT 13)
#define ParamDFA_az11o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az11o1Dpt13)))
// Ausgabewert Zustand 11 (DPT 14)
#define ParamDFA_az11o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 11 (DPT 17)
#define ParamDFA_az11o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o1Dpt17)))
// Ausgabewert Zustand 11 (DPT 232)
#define ParamDFA_az11o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az11o1Dpt232)) & DFA_az11o1Dpt232Mask) >> DFA_az11o1Dpt232Shift)
// Sendeverhalten Zustand 11
#define ParamDFA_az11o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o2Send)))
// Ausgabewert Zustand 11 (DPT 1)
#define ParamDFA_az11o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o2Dpt1)))
// Ausgabewert Zustand 11 (DPT 2)
#define ParamDFA_az11o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o2Dpt2)))
// Ausgabewert Zustand 11 (DPT 5)
#define ParamDFA_az11o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o2Dpt5)))
// Ausgabewert Zustand 11 (DPT 5.001)
#define ParamDFA_az11o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o2Dpt5001)))
// Ausgabewert Zustand 11 (DPT 6)
#define ParamDFA_az11o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az11o2Dpt6)))
// Ausgabewert Zustand 11 (DPT 7)
#define ParamDFA_az11o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az11o2Dpt7)))
// Ausgabewert Zustand 11 (DPT 8)
#define ParamDFA_az11o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az11o2Dpt8)))
// Ausgabewert Zustand 11 (DPT 9)
#define ParamDFA_az11o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 11 (DPT 12)
#define ParamDFA_az11o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az11o2Dpt12)))
// Ausgabewert Zustand 11 (DPT 13)
#define ParamDFA_az11o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az11o2Dpt13)))
// Ausgabewert Zustand 11 (DPT 14)
#define ParamDFA_az11o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 11 (DPT 17)
#define ParamDFA_az11o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o2Dpt17)))
// Ausgabewert Zustand 11 (DPT 232)
#define ParamDFA_az11o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az11o2Dpt232)) & DFA_az11o2Dpt232Mask) >> DFA_az11o2Dpt232Shift)
// Sendeverhalten Zustand 11
#define ParamDFA_az11o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o3Send)))
// Ausgabewert Zustand 11 (DPT 1)
#define ParamDFA_az11o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o3Dpt1)))
// Ausgabewert Zustand 11 (DPT 2)
#define ParamDFA_az11o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o3Dpt2)))
// Ausgabewert Zustand 11 (DPT 5)
#define ParamDFA_az11o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o3Dpt5)))
// Ausgabewert Zustand 11 (DPT 5.001)
#define ParamDFA_az11o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o3Dpt5001)))
// Ausgabewert Zustand 11 (DPT 6)
#define ParamDFA_az11o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az11o3Dpt6)))
// Ausgabewert Zustand 11 (DPT 7)
#define ParamDFA_az11o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az11o3Dpt7)))
// Ausgabewert Zustand 11 (DPT 8)
#define ParamDFA_az11o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az11o3Dpt8)))
// Ausgabewert Zustand 11 (DPT 9)
#define ParamDFA_az11o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 11 (DPT 12)
#define ParamDFA_az11o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az11o3Dpt12)))
// Ausgabewert Zustand 11 (DPT 13)
#define ParamDFA_az11o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az11o3Dpt13)))
// Ausgabewert Zustand 11 (DPT 14)
#define ParamDFA_az11o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 11 (DPT 17)
#define ParamDFA_az11o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o3Dpt17)))
// Ausgabewert Zustand 11 (DPT 232)
#define ParamDFA_az11o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az11o3Dpt232)) & DFA_az11o3Dpt232Mask) >> DFA_az11o3Dpt232Shift)
// Sendeverhalten Zustand 11
#define ParamDFA_az11o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o4Send)))
// Ausgabewert Zustand 11 (DPT 1)
#define ParamDFA_az11o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o4Dpt1)))
// Ausgabewert Zustand 11 (DPT 2)
#define ParamDFA_az11o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o4Dpt2)))
// Ausgabewert Zustand 11 (DPT 5)
#define ParamDFA_az11o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o4Dpt5)))
// Ausgabewert Zustand 11 (DPT 5.001)
#define ParamDFA_az11o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o4Dpt5001)))
// Ausgabewert Zustand 11 (DPT 6)
#define ParamDFA_az11o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az11o4Dpt6)))
// Ausgabewert Zustand 11 (DPT 7)
#define ParamDFA_az11o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az11o4Dpt7)))
// Ausgabewert Zustand 11 (DPT 8)
#define ParamDFA_az11o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az11o4Dpt8)))
// Ausgabewert Zustand 11 (DPT 9)
#define ParamDFA_az11o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 11 (DPT 12)
#define ParamDFA_az11o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az11o4Dpt12)))
// Ausgabewert Zustand 11 (DPT 13)
#define ParamDFA_az11o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az11o4Dpt13)))
// Ausgabewert Zustand 11 (DPT 14)
#define ParamDFA_az11o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az11o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 11 (DPT 16)
#define ParamDFA_az11o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az11o4Dpt16)))
#define ParamDFA_az11o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az11o4Dpt16), DFA_az11o4Dpt16Length))
// Ausgabewert Zustand 11 (DPT 17)
#define ParamDFA_az11o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az11o4Dpt17)))
// Ausgabewert Zustand 11 (DPT 232)
#define ParamDFA_az11o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az11o4Dpt232)) & DFA_az11o4Dpt232Mask) >> DFA_az11o4Dpt232Shift)
// trans(12,1)
#define ParamDFA_ad12A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12A)))
// trans(12,2)
#define ParamDFA_ad12B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12B)))
// trans(12,3)
#define ParamDFA_ad12C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12C)))
// trans(12,4)
#define ParamDFA_ad12D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12D)))
// trans(12,5)
#define ParamDFA_ad12E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12E)))
// trans(12,6)
#define ParamDFA_ad12F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12F)))
// trans(12,7)
#define ParamDFA_ad12G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12G)))
// trans(12,8)
#define ParamDFA_ad12H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12H)))
// trans(12,timeout)
#define ParamDFA_ad12T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad12T)))
// Zeitbasis
#define ParamDFA_ad12TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad12TBase)) & DFA_ad12TBaseMask) >> DFA_ad12TBaseShift)
// Zeit
#define ParamDFA_ad12TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad12TTime)) & DFA_ad12TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad12TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad12TTime))))
// Sendeverhalten Zustand 12
#define ParamDFA_az12o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o1Send)))
// Ausgabewert Zustand 12 (DPT 1)
#define ParamDFA_az12o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o1Dpt1)))
// Ausgabewert Zustand 12 (DPT 2)
#define ParamDFA_az12o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o1Dpt2)))
// Ausgabewert Zustand 12 (DPT 5)
#define ParamDFA_az12o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o1Dpt5)))
// Ausgabewert Zustand 12 (DPT 5.001)
#define ParamDFA_az12o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o1Dpt5001)))
// Ausgabewert Zustand 12 (DPT 6)
#define ParamDFA_az12o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az12o1Dpt6)))
// Ausgabewert Zustand 12 (DPT 7)
#define ParamDFA_az12o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az12o1Dpt7)))
// Ausgabewert Zustand 12 (DPT 8)
#define ParamDFA_az12o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az12o1Dpt8)))
// Ausgabewert Zustand 12 (DPT 9)
#define ParamDFA_az12o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 12 (DPT 12)
#define ParamDFA_az12o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az12o1Dpt12)))
// Ausgabewert Zustand 12 (DPT 13)
#define ParamDFA_az12o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az12o1Dpt13)))
// Ausgabewert Zustand 12 (DPT 14)
#define ParamDFA_az12o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 12 (DPT 17)
#define ParamDFA_az12o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o1Dpt17)))
// Ausgabewert Zustand 12 (DPT 232)
#define ParamDFA_az12o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az12o1Dpt232)) & DFA_az12o1Dpt232Mask) >> DFA_az12o1Dpt232Shift)
// Sendeverhalten Zustand 12
#define ParamDFA_az12o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o2Send)))
// Ausgabewert Zustand 12 (DPT 1)
#define ParamDFA_az12o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o2Dpt1)))
// Ausgabewert Zustand 12 (DPT 2)
#define ParamDFA_az12o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o2Dpt2)))
// Ausgabewert Zustand 12 (DPT 5)
#define ParamDFA_az12o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o2Dpt5)))
// Ausgabewert Zustand 12 (DPT 5.001)
#define ParamDFA_az12o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o2Dpt5001)))
// Ausgabewert Zustand 12 (DPT 6)
#define ParamDFA_az12o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az12o2Dpt6)))
// Ausgabewert Zustand 12 (DPT 7)
#define ParamDFA_az12o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az12o2Dpt7)))
// Ausgabewert Zustand 12 (DPT 8)
#define ParamDFA_az12o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az12o2Dpt8)))
// Ausgabewert Zustand 12 (DPT 9)
#define ParamDFA_az12o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 12 (DPT 12)
#define ParamDFA_az12o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az12o2Dpt12)))
// Ausgabewert Zustand 12 (DPT 13)
#define ParamDFA_az12o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az12o2Dpt13)))
// Ausgabewert Zustand 12 (DPT 14)
#define ParamDFA_az12o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 12 (DPT 17)
#define ParamDFA_az12o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o2Dpt17)))
// Ausgabewert Zustand 12 (DPT 232)
#define ParamDFA_az12o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az12o2Dpt232)) & DFA_az12o2Dpt232Mask) >> DFA_az12o2Dpt232Shift)
// Sendeverhalten Zustand 12
#define ParamDFA_az12o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o3Send)))
// Ausgabewert Zustand 12 (DPT 1)
#define ParamDFA_az12o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o3Dpt1)))
// Ausgabewert Zustand 12 (DPT 2)
#define ParamDFA_az12o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o3Dpt2)))
// Ausgabewert Zustand 12 (DPT 5)
#define ParamDFA_az12o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o3Dpt5)))
// Ausgabewert Zustand 12 (DPT 5.001)
#define ParamDFA_az12o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o3Dpt5001)))
// Ausgabewert Zustand 12 (DPT 6)
#define ParamDFA_az12o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az12o3Dpt6)))
// Ausgabewert Zustand 12 (DPT 7)
#define ParamDFA_az12o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az12o3Dpt7)))
// Ausgabewert Zustand 12 (DPT 8)
#define ParamDFA_az12o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az12o3Dpt8)))
// Ausgabewert Zustand 12 (DPT 9)
#define ParamDFA_az12o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 12 (DPT 12)
#define ParamDFA_az12o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az12o3Dpt12)))
// Ausgabewert Zustand 12 (DPT 13)
#define ParamDFA_az12o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az12o3Dpt13)))
// Ausgabewert Zustand 12 (DPT 14)
#define ParamDFA_az12o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 12 (DPT 17)
#define ParamDFA_az12o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o3Dpt17)))
// Ausgabewert Zustand 12 (DPT 232)
#define ParamDFA_az12o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az12o3Dpt232)) & DFA_az12o3Dpt232Mask) >> DFA_az12o3Dpt232Shift)
// Sendeverhalten Zustand 12
#define ParamDFA_az12o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o4Send)))
// Ausgabewert Zustand 12 (DPT 1)
#define ParamDFA_az12o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o4Dpt1)))
// Ausgabewert Zustand 12 (DPT 2)
#define ParamDFA_az12o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o4Dpt2)))
// Ausgabewert Zustand 12 (DPT 5)
#define ParamDFA_az12o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o4Dpt5)))
// Ausgabewert Zustand 12 (DPT 5.001)
#define ParamDFA_az12o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o4Dpt5001)))
// Ausgabewert Zustand 12 (DPT 6)
#define ParamDFA_az12o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az12o4Dpt6)))
// Ausgabewert Zustand 12 (DPT 7)
#define ParamDFA_az12o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az12o4Dpt7)))
// Ausgabewert Zustand 12 (DPT 8)
#define ParamDFA_az12o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az12o4Dpt8)))
// Ausgabewert Zustand 12 (DPT 9)
#define ParamDFA_az12o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 12 (DPT 12)
#define ParamDFA_az12o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az12o4Dpt12)))
// Ausgabewert Zustand 12 (DPT 13)
#define ParamDFA_az12o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az12o4Dpt13)))
// Ausgabewert Zustand 12 (DPT 14)
#define ParamDFA_az12o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az12o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 12 (DPT 16)
#define ParamDFA_az12o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az12o4Dpt16)))
#define ParamDFA_az12o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az12o4Dpt16), DFA_az12o4Dpt16Length))
// Ausgabewert Zustand 12 (DPT 17)
#define ParamDFA_az12o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az12o4Dpt17)))
// Ausgabewert Zustand 12 (DPT 232)
#define ParamDFA_az12o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az12o4Dpt232)) & DFA_az12o4Dpt232Mask) >> DFA_az12o4Dpt232Shift)
// trans(13,1)
#define ParamDFA_ad13A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13A)))
// trans(13,2)
#define ParamDFA_ad13B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13B)))
// trans(13,3)
#define ParamDFA_ad13C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13C)))
// trans(13,4)
#define ParamDFA_ad13D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13D)))
// trans(13,5)
#define ParamDFA_ad13E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13E)))
// trans(13,6)
#define ParamDFA_ad13F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13F)))
// trans(13,7)
#define ParamDFA_ad13G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13G)))
// trans(13,8)
#define ParamDFA_ad13H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13H)))
// trans(13,timeout)
#define ParamDFA_ad13T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad13T)))
// Zeitbasis
#define ParamDFA_ad13TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad13TBase)) & DFA_ad13TBaseMask) >> DFA_ad13TBaseShift)
// Zeit
#define ParamDFA_ad13TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad13TTime)) & DFA_ad13TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad13TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad13TTime))))
// Sendeverhalten Zustand 13
#define ParamDFA_az13o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o1Send)))
// Ausgabewert Zustand 13 (DPT 1)
#define ParamDFA_az13o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o1Dpt1)))
// Ausgabewert Zustand 13 (DPT 2)
#define ParamDFA_az13o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o1Dpt2)))
// Ausgabewert Zustand 13 (DPT 5)
#define ParamDFA_az13o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o1Dpt5)))
// Ausgabewert Zustand 13 (DPT 5.001)
#define ParamDFA_az13o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o1Dpt5001)))
// Ausgabewert Zustand 13 (DPT 6)
#define ParamDFA_az13o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az13o1Dpt6)))
// Ausgabewert Zustand 13 (DPT 7)
#define ParamDFA_az13o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az13o1Dpt7)))
// Ausgabewert Zustand 13 (DPT 8)
#define ParamDFA_az13o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az13o1Dpt8)))
// Ausgabewert Zustand 13 (DPT 9)
#define ParamDFA_az13o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 13 (DPT 12)
#define ParamDFA_az13o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az13o1Dpt12)))
// Ausgabewert Zustand 13 (DPT 13)
#define ParamDFA_az13o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az13o1Dpt13)))
// Ausgabewert Zustand 13 (DPT 14)
#define ParamDFA_az13o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 13 (DPT 17)
#define ParamDFA_az13o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o1Dpt17)))
// Ausgabewert Zustand 13 (DPT 232)
#define ParamDFA_az13o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az13o1Dpt232)) & DFA_az13o1Dpt232Mask) >> DFA_az13o1Dpt232Shift)
// Sendeverhalten Zustand 13
#define ParamDFA_az13o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o2Send)))
// Ausgabewert Zustand 13 (DPT 1)
#define ParamDFA_az13o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o2Dpt1)))
// Ausgabewert Zustand 13 (DPT 2)
#define ParamDFA_az13o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o2Dpt2)))
// Ausgabewert Zustand 13 (DPT 5)
#define ParamDFA_az13o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o2Dpt5)))
// Ausgabewert Zustand 13 (DPT 5.001)
#define ParamDFA_az13o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o2Dpt5001)))
// Ausgabewert Zustand 13 (DPT 6)
#define ParamDFA_az13o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az13o2Dpt6)))
// Ausgabewert Zustand 13 (DPT 7)
#define ParamDFA_az13o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az13o2Dpt7)))
// Ausgabewert Zustand 13 (DPT 8)
#define ParamDFA_az13o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az13o2Dpt8)))
// Ausgabewert Zustand 13 (DPT 9)
#define ParamDFA_az13o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 13 (DPT 12)
#define ParamDFA_az13o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az13o2Dpt12)))
// Ausgabewert Zustand 13 (DPT 13)
#define ParamDFA_az13o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az13o2Dpt13)))
// Ausgabewert Zustand 13 (DPT 14)
#define ParamDFA_az13o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 13 (DPT 17)
#define ParamDFA_az13o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o2Dpt17)))
// Ausgabewert Zustand 13 (DPT 232)
#define ParamDFA_az13o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az13o2Dpt232)) & DFA_az13o2Dpt232Mask) >> DFA_az13o2Dpt232Shift)
// Sendeverhalten Zustand 13
#define ParamDFA_az13o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o3Send)))
// Ausgabewert Zustand 13 (DPT 1)
#define ParamDFA_az13o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o3Dpt1)))
// Ausgabewert Zustand 13 (DPT 2)
#define ParamDFA_az13o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o3Dpt2)))
// Ausgabewert Zustand 13 (DPT 5)
#define ParamDFA_az13o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o3Dpt5)))
// Ausgabewert Zustand 13 (DPT 5.001)
#define ParamDFA_az13o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o3Dpt5001)))
// Ausgabewert Zustand 13 (DPT 6)
#define ParamDFA_az13o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az13o3Dpt6)))
// Ausgabewert Zustand 13 (DPT 7)
#define ParamDFA_az13o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az13o3Dpt7)))
// Ausgabewert Zustand 13 (DPT 8)
#define ParamDFA_az13o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az13o3Dpt8)))
// Ausgabewert Zustand 13 (DPT 9)
#define ParamDFA_az13o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 13 (DPT 12)
#define ParamDFA_az13o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az13o3Dpt12)))
// Ausgabewert Zustand 13 (DPT 13)
#define ParamDFA_az13o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az13o3Dpt13)))
// Ausgabewert Zustand 13 (DPT 14)
#define ParamDFA_az13o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 13 (DPT 17)
#define ParamDFA_az13o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o3Dpt17)))
// Ausgabewert Zustand 13 (DPT 232)
#define ParamDFA_az13o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az13o3Dpt232)) & DFA_az13o3Dpt232Mask) >> DFA_az13o3Dpt232Shift)
// Sendeverhalten Zustand 13
#define ParamDFA_az13o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o4Send)))
// Ausgabewert Zustand 13 (DPT 1)
#define ParamDFA_az13o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o4Dpt1)))
// Ausgabewert Zustand 13 (DPT 2)
#define ParamDFA_az13o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o4Dpt2)))
// Ausgabewert Zustand 13 (DPT 5)
#define ParamDFA_az13o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o4Dpt5)))
// Ausgabewert Zustand 13 (DPT 5.001)
#define ParamDFA_az13o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o4Dpt5001)))
// Ausgabewert Zustand 13 (DPT 6)
#define ParamDFA_az13o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az13o4Dpt6)))
// Ausgabewert Zustand 13 (DPT 7)
#define ParamDFA_az13o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az13o4Dpt7)))
// Ausgabewert Zustand 13 (DPT 8)
#define ParamDFA_az13o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az13o4Dpt8)))
// Ausgabewert Zustand 13 (DPT 9)
#define ParamDFA_az13o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 13 (DPT 12)
#define ParamDFA_az13o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az13o4Dpt12)))
// Ausgabewert Zustand 13 (DPT 13)
#define ParamDFA_az13o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az13o4Dpt13)))
// Ausgabewert Zustand 13 (DPT 14)
#define ParamDFA_az13o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az13o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 13 (DPT 16)
#define ParamDFA_az13o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az13o4Dpt16)))
#define ParamDFA_az13o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az13o4Dpt16), DFA_az13o4Dpt16Length))
// Ausgabewert Zustand 13 (DPT 17)
#define ParamDFA_az13o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az13o4Dpt17)))
// Ausgabewert Zustand 13 (DPT 232)
#define ParamDFA_az13o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az13o4Dpt232)) & DFA_az13o4Dpt232Mask) >> DFA_az13o4Dpt232Shift)
// trans(14,1)
#define ParamDFA_ad14A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14A)))
// trans(14,2)
#define ParamDFA_ad14B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14B)))
// trans(14,3)
#define ParamDFA_ad14C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14C)))
// trans(14,4)
#define ParamDFA_ad14D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14D)))
// trans(14,5)
#define ParamDFA_ad14E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14E)))
// trans(14,6)
#define ParamDFA_ad14F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14F)))
// trans(14,7)
#define ParamDFA_ad14G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14G)))
// trans(14,8)
#define ParamDFA_ad14H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14H)))
// trans(14,timeout)
#define ParamDFA_ad14T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad14T)))
// Zeitbasis
#define ParamDFA_ad14TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad14TBase)) & DFA_ad14TBaseMask) >> DFA_ad14TBaseShift)
// Zeit
#define ParamDFA_ad14TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad14TTime)) & DFA_ad14TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad14TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad14TTime))))
// Sendeverhalten Zustand 14
#define ParamDFA_az14o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o1Send)))
// Ausgabewert Zustand 14 (DPT 1)
#define ParamDFA_az14o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o1Dpt1)))
// Ausgabewert Zustand 14 (DPT 2)
#define ParamDFA_az14o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o1Dpt2)))
// Ausgabewert Zustand 14 (DPT 5)
#define ParamDFA_az14o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o1Dpt5)))
// Ausgabewert Zustand 14 (DPT 5.001)
#define ParamDFA_az14o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o1Dpt5001)))
// Ausgabewert Zustand 14 (DPT 6)
#define ParamDFA_az14o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az14o1Dpt6)))
// Ausgabewert Zustand 14 (DPT 7)
#define ParamDFA_az14o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az14o1Dpt7)))
// Ausgabewert Zustand 14 (DPT 8)
#define ParamDFA_az14o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az14o1Dpt8)))
// Ausgabewert Zustand 14 (DPT 9)
#define ParamDFA_az14o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 14 (DPT 12)
#define ParamDFA_az14o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az14o1Dpt12)))
// Ausgabewert Zustand 14 (DPT 13)
#define ParamDFA_az14o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az14o1Dpt13)))
// Ausgabewert Zustand 14 (DPT 14)
#define ParamDFA_az14o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 14 (DPT 17)
#define ParamDFA_az14o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o1Dpt17)))
// Ausgabewert Zustand 14 (DPT 232)
#define ParamDFA_az14o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az14o1Dpt232)) & DFA_az14o1Dpt232Mask) >> DFA_az14o1Dpt232Shift)
// Sendeverhalten Zustand 14
#define ParamDFA_az14o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o2Send)))
// Ausgabewert Zustand 14 (DPT 1)
#define ParamDFA_az14o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o2Dpt1)))
// Ausgabewert Zustand 14 (DPT 2)
#define ParamDFA_az14o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o2Dpt2)))
// Ausgabewert Zustand 14 (DPT 5)
#define ParamDFA_az14o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o2Dpt5)))
// Ausgabewert Zustand 14 (DPT 5.001)
#define ParamDFA_az14o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o2Dpt5001)))
// Ausgabewert Zustand 14 (DPT 6)
#define ParamDFA_az14o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az14o2Dpt6)))
// Ausgabewert Zustand 14 (DPT 7)
#define ParamDFA_az14o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az14o2Dpt7)))
// Ausgabewert Zustand 14 (DPT 8)
#define ParamDFA_az14o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az14o2Dpt8)))
// Ausgabewert Zustand 14 (DPT 9)
#define ParamDFA_az14o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 14 (DPT 12)
#define ParamDFA_az14o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az14o2Dpt12)))
// Ausgabewert Zustand 14 (DPT 13)
#define ParamDFA_az14o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az14o2Dpt13)))
// Ausgabewert Zustand 14 (DPT 14)
#define ParamDFA_az14o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 14 (DPT 17)
#define ParamDFA_az14o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o2Dpt17)))
// Ausgabewert Zustand 14 (DPT 232)
#define ParamDFA_az14o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az14o2Dpt232)) & DFA_az14o2Dpt232Mask) >> DFA_az14o2Dpt232Shift)
// Sendeverhalten Zustand 14
#define ParamDFA_az14o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o3Send)))
// Ausgabewert Zustand 14 (DPT 1)
#define ParamDFA_az14o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o3Dpt1)))
// Ausgabewert Zustand 14 (DPT 2)
#define ParamDFA_az14o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o3Dpt2)))
// Ausgabewert Zustand 14 (DPT 5)
#define ParamDFA_az14o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o3Dpt5)))
// Ausgabewert Zustand 14 (DPT 5.001)
#define ParamDFA_az14o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o3Dpt5001)))
// Ausgabewert Zustand 14 (DPT 6)
#define ParamDFA_az14o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az14o3Dpt6)))
// Ausgabewert Zustand 14 (DPT 7)
#define ParamDFA_az14o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az14o3Dpt7)))
// Ausgabewert Zustand 14 (DPT 8)
#define ParamDFA_az14o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az14o3Dpt8)))
// Ausgabewert Zustand 14 (DPT 9)
#define ParamDFA_az14o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 14 (DPT 12)
#define ParamDFA_az14o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az14o3Dpt12)))
// Ausgabewert Zustand 14 (DPT 13)
#define ParamDFA_az14o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az14o3Dpt13)))
// Ausgabewert Zustand 14 (DPT 14)
#define ParamDFA_az14o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 14 (DPT 17)
#define ParamDFA_az14o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o3Dpt17)))
// Ausgabewert Zustand 14 (DPT 232)
#define ParamDFA_az14o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az14o3Dpt232)) & DFA_az14o3Dpt232Mask) >> DFA_az14o3Dpt232Shift)
// Sendeverhalten Zustand 14
#define ParamDFA_az14o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o4Send)))
// Ausgabewert Zustand 14 (DPT 1)
#define ParamDFA_az14o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o4Dpt1)))
// Ausgabewert Zustand 14 (DPT 2)
#define ParamDFA_az14o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o4Dpt2)))
// Ausgabewert Zustand 14 (DPT 5)
#define ParamDFA_az14o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o4Dpt5)))
// Ausgabewert Zustand 14 (DPT 5.001)
#define ParamDFA_az14o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o4Dpt5001)))
// Ausgabewert Zustand 14 (DPT 6)
#define ParamDFA_az14o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az14o4Dpt6)))
// Ausgabewert Zustand 14 (DPT 7)
#define ParamDFA_az14o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az14o4Dpt7)))
// Ausgabewert Zustand 14 (DPT 8)
#define ParamDFA_az14o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az14o4Dpt8)))
// Ausgabewert Zustand 14 (DPT 9)
#define ParamDFA_az14o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 14 (DPT 12)
#define ParamDFA_az14o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az14o4Dpt12)))
// Ausgabewert Zustand 14 (DPT 13)
#define ParamDFA_az14o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az14o4Dpt13)))
// Ausgabewert Zustand 14 (DPT 14)
#define ParamDFA_az14o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az14o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 14 (DPT 16)
#define ParamDFA_az14o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az14o4Dpt16)))
#define ParamDFA_az14o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az14o4Dpt16), DFA_az14o4Dpt16Length))
// Ausgabewert Zustand 14 (DPT 17)
#define ParamDFA_az14o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az14o4Dpt17)))
// Ausgabewert Zustand 14 (DPT 232)
#define ParamDFA_az14o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az14o4Dpt232)) & DFA_az14o4Dpt232Mask) >> DFA_az14o4Dpt232Shift)
// trans(15,1)
#define ParamDFA_ad15A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15A)))
// trans(15,2)
#define ParamDFA_ad15B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15B)))
// trans(15,3)
#define ParamDFA_ad15C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15C)))
// trans(15,4)
#define ParamDFA_ad15D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15D)))
// trans(15,5)
#define ParamDFA_ad15E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15E)))
// trans(15,6)
#define ParamDFA_ad15F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15F)))
// trans(15,7)
#define ParamDFA_ad15G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15G)))
// trans(15,8)
#define ParamDFA_ad15H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15H)))
// trans(15,timeout)
#define ParamDFA_ad15T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad15T)))
// Zeitbasis
#define ParamDFA_ad15TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad15TBase)) & DFA_ad15TBaseMask) >> DFA_ad15TBaseShift)
// Zeit
#define ParamDFA_ad15TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad15TTime)) & DFA_ad15TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad15TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad15TTime))))
// Sendeverhalten Zustand 15
#define ParamDFA_az15o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o1Send)))
// Ausgabewert Zustand 15 (DPT 1)
#define ParamDFA_az15o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o1Dpt1)))
// Ausgabewert Zustand 15 (DPT 2)
#define ParamDFA_az15o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o1Dpt2)))
// Ausgabewert Zustand 15 (DPT 5)
#define ParamDFA_az15o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o1Dpt5)))
// Ausgabewert Zustand 15 (DPT 5.001)
#define ParamDFA_az15o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o1Dpt5001)))
// Ausgabewert Zustand 15 (DPT 6)
#define ParamDFA_az15o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az15o1Dpt6)))
// Ausgabewert Zustand 15 (DPT 7)
#define ParamDFA_az15o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az15o1Dpt7)))
// Ausgabewert Zustand 15 (DPT 8)
#define ParamDFA_az15o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az15o1Dpt8)))
// Ausgabewert Zustand 15 (DPT 9)
#define ParamDFA_az15o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 15 (DPT 12)
#define ParamDFA_az15o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az15o1Dpt12)))
// Ausgabewert Zustand 15 (DPT 13)
#define ParamDFA_az15o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az15o1Dpt13)))
// Ausgabewert Zustand 15 (DPT 14)
#define ParamDFA_az15o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 15 (DPT 17)
#define ParamDFA_az15o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o1Dpt17)))
// Ausgabewert Zustand 15 (DPT 232)
#define ParamDFA_az15o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az15o1Dpt232)) & DFA_az15o1Dpt232Mask) >> DFA_az15o1Dpt232Shift)
// Sendeverhalten Zustand 15
#define ParamDFA_az15o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o2Send)))
// Ausgabewert Zustand 15 (DPT 1)
#define ParamDFA_az15o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o2Dpt1)))
// Ausgabewert Zustand 15 (DPT 2)
#define ParamDFA_az15o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o2Dpt2)))
// Ausgabewert Zustand 15 (DPT 5)
#define ParamDFA_az15o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o2Dpt5)))
// Ausgabewert Zustand 15 (DPT 5.001)
#define ParamDFA_az15o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o2Dpt5001)))
// Ausgabewert Zustand 15 (DPT 6)
#define ParamDFA_az15o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az15o2Dpt6)))
// Ausgabewert Zustand 15 (DPT 7)
#define ParamDFA_az15o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az15o2Dpt7)))
// Ausgabewert Zustand 15 (DPT 8)
#define ParamDFA_az15o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az15o2Dpt8)))
// Ausgabewert Zustand 15 (DPT 9)
#define ParamDFA_az15o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 15 (DPT 12)
#define ParamDFA_az15o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az15o2Dpt12)))
// Ausgabewert Zustand 15 (DPT 13)
#define ParamDFA_az15o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az15o2Dpt13)))
// Ausgabewert Zustand 15 (DPT 14)
#define ParamDFA_az15o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 15 (DPT 17)
#define ParamDFA_az15o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o2Dpt17)))
// Ausgabewert Zustand 15 (DPT 232)
#define ParamDFA_az15o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az15o2Dpt232)) & DFA_az15o2Dpt232Mask) >> DFA_az15o2Dpt232Shift)
// Sendeverhalten Zustand 15
#define ParamDFA_az15o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o3Send)))
// Ausgabewert Zustand 15 (DPT 1)
#define ParamDFA_az15o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o3Dpt1)))
// Ausgabewert Zustand 15 (DPT 2)
#define ParamDFA_az15o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o3Dpt2)))
// Ausgabewert Zustand 15 (DPT 5)
#define ParamDFA_az15o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o3Dpt5)))
// Ausgabewert Zustand 15 (DPT 5.001)
#define ParamDFA_az15o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o3Dpt5001)))
// Ausgabewert Zustand 15 (DPT 6)
#define ParamDFA_az15o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az15o3Dpt6)))
// Ausgabewert Zustand 15 (DPT 7)
#define ParamDFA_az15o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az15o3Dpt7)))
// Ausgabewert Zustand 15 (DPT 8)
#define ParamDFA_az15o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az15o3Dpt8)))
// Ausgabewert Zustand 15 (DPT 9)
#define ParamDFA_az15o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 15 (DPT 12)
#define ParamDFA_az15o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az15o3Dpt12)))
// Ausgabewert Zustand 15 (DPT 13)
#define ParamDFA_az15o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az15o3Dpt13)))
// Ausgabewert Zustand 15 (DPT 14)
#define ParamDFA_az15o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 15 (DPT 17)
#define ParamDFA_az15o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o3Dpt17)))
// Ausgabewert Zustand 15 (DPT 232)
#define ParamDFA_az15o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az15o3Dpt232)) & DFA_az15o3Dpt232Mask) >> DFA_az15o3Dpt232Shift)
// Sendeverhalten Zustand 15
#define ParamDFA_az15o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o4Send)))
// Ausgabewert Zustand 15 (DPT 1)
#define ParamDFA_az15o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o4Dpt1)))
// Ausgabewert Zustand 15 (DPT 2)
#define ParamDFA_az15o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o4Dpt2)))
// Ausgabewert Zustand 15 (DPT 5)
#define ParamDFA_az15o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o4Dpt5)))
// Ausgabewert Zustand 15 (DPT 5.001)
#define ParamDFA_az15o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o4Dpt5001)))
// Ausgabewert Zustand 15 (DPT 6)
#define ParamDFA_az15o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az15o4Dpt6)))
// Ausgabewert Zustand 15 (DPT 7)
#define ParamDFA_az15o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az15o4Dpt7)))
// Ausgabewert Zustand 15 (DPT 8)
#define ParamDFA_az15o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az15o4Dpt8)))
// Ausgabewert Zustand 15 (DPT 9)
#define ParamDFA_az15o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 15 (DPT 12)
#define ParamDFA_az15o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az15o4Dpt12)))
// Ausgabewert Zustand 15 (DPT 13)
#define ParamDFA_az15o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az15o4Dpt13)))
// Ausgabewert Zustand 15 (DPT 14)
#define ParamDFA_az15o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az15o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 15 (DPT 16)
#define ParamDFA_az15o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az15o4Dpt16)))
#define ParamDFA_az15o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az15o4Dpt16), DFA_az15o4Dpt16Length))
// Ausgabewert Zustand 15 (DPT 17)
#define ParamDFA_az15o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az15o4Dpt17)))
// Ausgabewert Zustand 15 (DPT 232)
#define ParamDFA_az15o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az15o4Dpt232)) & DFA_az15o4Dpt232Mask) >> DFA_az15o4Dpt232Shift)
// trans(16,1)
#define ParamDFA_ad16A                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16A)))
// trans(16,2)
#define ParamDFA_ad16B                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16B)))
// trans(16,3)
#define ParamDFA_ad16C                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16C)))
// trans(16,4)
#define ParamDFA_ad16D                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16D)))
// trans(16,5)
#define ParamDFA_ad16E                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16E)))
// trans(16,6)
#define ParamDFA_ad16F                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16F)))
// trans(16,7)
#define ParamDFA_ad16G                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16G)))
// trans(16,8)
#define ParamDFA_ad16H                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16H)))
// trans(16,timeout)
#define ParamDFA_ad16T                               (knx.paramByte(DFA_ParamCalcIndex(DFA_ad16T)))
// Zeitbasis
#define ParamDFA_ad16TBase                           ((knx.paramByte(DFA_ParamCalcIndex(DFA_ad16TBase)) & DFA_ad16TBaseMask) >> DFA_ad16TBaseShift)
// Zeit
#define ParamDFA_ad16TTime                           (knx.paramWord(DFA_ParamCalcIndex(DFA_ad16TTime)) & DFA_ad16TTimeMask)
// Zeit (in Millisekunden)
#define ParamDFA_ad16TTimeMS                         (paramDelay(knx.paramWord(DFA_ParamCalcIndex(DFA_ad16TTime))))
// Sendeverhalten Zustand 16
#define ParamDFA_az16o1Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o1Send)))
// Ausgabewert Zustand 16 (DPT 1)
#define ParamDFA_az16o1Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o1Dpt1)))
// Ausgabewert Zustand 16 (DPT 2)
#define ParamDFA_az16o1Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o1Dpt2)))
// Ausgabewert Zustand 16 (DPT 5)
#define ParamDFA_az16o1Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o1Dpt5)))
// Ausgabewert Zustand 16 (DPT 5.001)
#define ParamDFA_az16o1Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o1Dpt5001)))
// Ausgabewert Zustand 16 (DPT 6)
#define ParamDFA_az16o1Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az16o1Dpt6)))
// Ausgabewert Zustand 16 (DPT 7)
#define ParamDFA_az16o1Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az16o1Dpt7)))
// Ausgabewert Zustand 16 (DPT 8)
#define ParamDFA_az16o1Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az16o1Dpt8)))
// Ausgabewert Zustand 16 (DPT 9)
#define ParamDFA_az16o1Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o1Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 16 (DPT 12)
#define ParamDFA_az16o1Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az16o1Dpt12)))
// Ausgabewert Zustand 16 (DPT 13)
#define ParamDFA_az16o1Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az16o1Dpt13)))
// Ausgabewert Zustand 16 (DPT 14)
#define ParamDFA_az16o1Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o1Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 16 (DPT 17)
#define ParamDFA_az16o1Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o1Dpt17)))
// Ausgabewert Zustand 16 (DPT 232)
#define ParamDFA_az16o1Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az16o1Dpt232)) & DFA_az16o1Dpt232Mask) >> DFA_az16o1Dpt232Shift)
// Sendeverhalten Zustand 16
#define ParamDFA_az16o2Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o2Send)))
// Ausgabewert Zustand 16 (DPT 1)
#define ParamDFA_az16o2Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o2Dpt1)))
// Ausgabewert Zustand 16 (DPT 2)
#define ParamDFA_az16o2Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o2Dpt2)))
// Ausgabewert Zustand 16 (DPT 5)
#define ParamDFA_az16o2Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o2Dpt5)))
// Ausgabewert Zustand 16 (DPT 5.001)
#define ParamDFA_az16o2Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o2Dpt5001)))
// Ausgabewert Zustand 16 (DPT 6)
#define ParamDFA_az16o2Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az16o2Dpt6)))
// Ausgabewert Zustand 16 (DPT 7)
#define ParamDFA_az16o2Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az16o2Dpt7)))
// Ausgabewert Zustand 16 (DPT 8)
#define ParamDFA_az16o2Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az16o2Dpt8)))
// Ausgabewert Zustand 16 (DPT 9)
#define ParamDFA_az16o2Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o2Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 16 (DPT 12)
#define ParamDFA_az16o2Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az16o2Dpt12)))
// Ausgabewert Zustand 16 (DPT 13)
#define ParamDFA_az16o2Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az16o2Dpt13)))
// Ausgabewert Zustand 16 (DPT 14)
#define ParamDFA_az16o2Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o2Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 16 (DPT 17)
#define ParamDFA_az16o2Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o2Dpt17)))
// Ausgabewert Zustand 16 (DPT 232)
#define ParamDFA_az16o2Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az16o2Dpt232)) & DFA_az16o2Dpt232Mask) >> DFA_az16o2Dpt232Shift)
// Sendeverhalten Zustand 16
#define ParamDFA_az16o3Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o3Send)))
// Ausgabewert Zustand 16 (DPT 1)
#define ParamDFA_az16o3Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o3Dpt1)))
// Ausgabewert Zustand 16 (DPT 2)
#define ParamDFA_az16o3Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o3Dpt2)))
// Ausgabewert Zustand 16 (DPT 5)
#define ParamDFA_az16o3Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o3Dpt5)))
// Ausgabewert Zustand 16 (DPT 5.001)
#define ParamDFA_az16o3Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o3Dpt5001)))
// Ausgabewert Zustand 16 (DPT 6)
#define ParamDFA_az16o3Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az16o3Dpt6)))
// Ausgabewert Zustand 16 (DPT 7)
#define ParamDFA_az16o3Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az16o3Dpt7)))
// Ausgabewert Zustand 16 (DPT 8)
#define ParamDFA_az16o3Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az16o3Dpt8)))
// Ausgabewert Zustand 16 (DPT 9)
#define ParamDFA_az16o3Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o3Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 16 (DPT 12)
#define ParamDFA_az16o3Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az16o3Dpt12)))
// Ausgabewert Zustand 16 (DPT 13)
#define ParamDFA_az16o3Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az16o3Dpt13)))
// Ausgabewert Zustand 16 (DPT 14)
#define ParamDFA_az16o3Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o3Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 16 (DPT 17)
#define ParamDFA_az16o3Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o3Dpt17)))
// Ausgabewert Zustand 16 (DPT 232)
#define ParamDFA_az16o3Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az16o3Dpt232)) & DFA_az16o3Dpt232Mask) >> DFA_az16o3Dpt232Shift)
// Sendeverhalten Zustand 16
#define ParamDFA_az16o4Send                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o4Send)))
// Ausgabewert Zustand 16 (DPT 1)
#define ParamDFA_az16o4Dpt1                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o4Dpt1)))
// Ausgabewert Zustand 16 (DPT 2)
#define ParamDFA_az16o4Dpt2                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o4Dpt2)))
// Ausgabewert Zustand 16 (DPT 5)
#define ParamDFA_az16o4Dpt5                          (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o4Dpt5)))
// Ausgabewert Zustand 16 (DPT 5.001)
#define ParamDFA_az16o4Dpt5001                       (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o4Dpt5001)))
// Ausgabewert Zustand 16 (DPT 6)
#define ParamDFA_az16o4Dpt6                          ((int8_t)knx.paramByte(DFA_ParamCalcIndex(DFA_az16o4Dpt6)))
// Ausgabewert Zustand 16 (DPT 7)
#define ParamDFA_az16o4Dpt7                          (knx.paramWord(DFA_ParamCalcIndex(DFA_az16o4Dpt7)))
// Ausgabewert Zustand 16 (DPT 8)
#define ParamDFA_az16o4Dpt8                          ((int16_t)knx.paramWord(DFA_ParamCalcIndex(DFA_az16o4Dpt8)))
// Ausgabewert Zustand 16 (DPT 9)
#define ParamDFA_az16o4Dpt9                          (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o4Dpt9), Float_Enc_DPT9))
// Ausgabewert Zustand 16 (DPT 12)
#define ParamDFA_az16o4Dpt12                         (knx.paramInt(DFA_ParamCalcIndex(DFA_az16o4Dpt12)))
// Ausgabewert Zustand 16 (DPT 13)
#define ParamDFA_az16o4Dpt13                         ((int32_t)knx.paramInt(DFA_ParamCalcIndex(DFA_az16o4Dpt13)))
// Ausgabewert Zustand 16 (DPT 14)
#define ParamDFA_az16o4Dpt14                         (knx.paramFloat(DFA_ParamCalcIndex(DFA_az16o4Dpt14), Float_Enc_IEEE754Single))
// Ausgabewert Zustand 16 (DPT 16)
#define ParamDFA_az16o4Dpt16                         (knx.paramData(DFA_ParamCalcIndex(DFA_az16o4Dpt16)))
#define ParamDFA_az16o4Dpt16Str                      (knx.paramString(DFA_ParamCalcIndex(DFA_az16o4Dpt16), DFA_az16o4Dpt16Length))
// Ausgabewert Zustand 16 (DPT 17)
#define ParamDFA_az16o4Dpt17                         (knx.paramByte(DFA_ParamCalcIndex(DFA_az16o4Dpt17)))
// Ausgabewert Zustand 16 (DPT 232)
#define ParamDFA_az16o4Dpt232                        ((knx.paramInt(DFA_ParamCalcIndex(DFA_az16o4Dpt232)) & DFA_az16o4Dpt232Mask) >> DFA_az16o4Dpt232Shift)

// deprecated
#define DFA_KoOffset 770

// Communication objects per channel (multiple occurrence)
#define DFA_KoBlockOffset 770
#define DFA_KoBlockSize 30

#define DFA_KoCalcNumber(index) (index + DFA_KoBlockOffset + _channelIndex * DFA_KoBlockSize)
#define DFA_KoCalcIndex(number) ((number >= DFA_KoCalcNumber(0) && number < DFA_KoCalcNumber(DFA_KoBlockSize)) ? (number - DFA_KoBlockOffset) % DFA_KoBlockSize : -1)
#define DFA_KoCalcChannel(number) ((number >= DFA_KoBlockOffset && number < DFA_KoBlockOffset + DFA_ChannelCount * DFA_KoBlockSize) ? (number - DFA_KoBlockOffset) / DFA_KoBlockSize : -1)

#define DFA_KoKOaRunning 0
#define DFA_KoKOaRunSet 1
#define DFA_KoKOaState 2
#define DFA_KoKOaStateI 3
#define DFA_KoKOaInput1 11
#define DFA_KoKOaInput2 12
#define DFA_KoKOaInput3 13
#define DFA_KoKOaInput4 14
#define DFA_KoKOaInput5 15
#define DFA_KoKOaInput6 16
#define DFA_KoKOaInput7 17
#define DFA_KoKOaInput8 18
#define DFA_KoKOaInputT 19
#define DFA_KoKOaOutput1 21
#define DFA_KoKOaOutput2 22
#define DFA_KoKOaOutput3 23
#define DFA_KoKOaOutput4 24
#define DFA_KoKOaDummy14 29

// läuft?
#define KoDFA_KOaRunning                          (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaRunning)))
// starten/pausieren
#define KoDFA_KOaRunSet                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaRunSet)))
// Zustand
#define KoDFA_KOaState                            (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaState)))
// Zustand setzen
#define KoDFA_KOaStateI                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaStateI)))
// Eingang 1
#define KoDFA_KOaInput1                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput1)))
// Eingang 2
#define KoDFA_KOaInput2                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput2)))
// Eingang 3
#define KoDFA_KOaInput3                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput3)))
// Eingang 4
#define KoDFA_KOaInput4                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput4)))
// Eingang 5
#define KoDFA_KOaInput5                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput5)))
// Eingang 6
#define KoDFA_KOaInput6                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput6)))
// Eingang 7
#define KoDFA_KOaInput7                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput7)))
// Eingang 8
#define KoDFA_KOaInput8                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInput8)))
// Timeout auslösen
#define KoDFA_KOaInputT                           (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaInputT)))
// Wertausgang 1
#define KoDFA_KOaOutput1                          (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaOutput1)))
// Wertausgang 2
#define KoDFA_KOaOutput2                          (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaOutput2)))
// Wertausgang 3
#define KoDFA_KOaOutput3                          (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaOutput3)))
// Wertausgang 4
#define KoDFA_KOaOutput4                          (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaOutput4)))
// Dummy14
#define KoDFA_KOaDummy14                          (knx.getGroupObject(DFA_KoCalcNumber(DFA_KoKOaDummy14)))

#define LOG_VisibleChannels                     8972      // uint8_t
#define LOG_VacationKo                          8973      // 1 Bit, Bit 7
#define     LOG_VacationKoMask 0x80
#define     LOG_VacationKoShift 7
#define LOG_HolidayKo                           8973      // 1 Bit, Bit 6
#define     LOG_HolidayKoMask 0x40
#define     LOG_HolidayKoShift 6
#define LOG_VacationRead                        8973      // 1 Bit, Bit 5
#define     LOG_VacationReadMask 0x20
#define     LOG_VacationReadShift 5
#define LOG_HolidaySend                         8973      // 1 Bit, Bit 4
#define     LOG_HolidaySendMask 0x10
#define     LOG_HolidaySendShift 4
#define LOG_Neujahr                             8974      // 1 Bit, Bit 7
#define     LOG_NeujahrMask 0x80
#define     LOG_NeujahrShift 7
#define LOG_DreiKoenige                         8974      // 1 Bit, Bit 6
#define     LOG_DreiKoenigeMask 0x40
#define     LOG_DreiKoenigeShift 6
#define LOG_Weiberfastnacht                     8974      // 1 Bit, Bit 5
#define     LOG_WeiberfastnachtMask 0x20
#define     LOG_WeiberfastnachtShift 5
#define LOG_Rosenmontag                         8974      // 1 Bit, Bit 4
#define     LOG_RosenmontagMask 0x10
#define     LOG_RosenmontagShift 4
#define LOG_Fastnachtsdienstag                  8974      // 1 Bit, Bit 3
#define     LOG_FastnachtsdienstagMask 0x08
#define     LOG_FastnachtsdienstagShift 3
#define LOG_Aschermittwoch                      8974      // 1 Bit, Bit 2
#define     LOG_AschermittwochMask 0x04
#define     LOG_AschermittwochShift 2
#define LOG_Frauentag                           8974      // 1 Bit, Bit 1
#define     LOG_FrauentagMask 0x02
#define     LOG_FrauentagShift 1
#define LOG_Gruendonnerstag                     8974      // 1 Bit, Bit 0
#define     LOG_GruendonnerstagMask 0x01
#define     LOG_GruendonnerstagShift 0
#define LOG_Karfreitag                          8975      // 1 Bit, Bit 7
#define     LOG_KarfreitagMask 0x80
#define     LOG_KarfreitagShift 7
#define LOG_Ostersonntag                        8975      // 1 Bit, Bit 6
#define     LOG_OstersonntagMask 0x40
#define     LOG_OstersonntagShift 6
#define LOG_Ostermontag                         8975      // 1 Bit, Bit 5
#define     LOG_OstermontagMask 0x20
#define     LOG_OstermontagShift 5
#define LOG_TagDerArbeit                        8975      // 1 Bit, Bit 4
#define     LOG_TagDerArbeitMask 0x10
#define     LOG_TagDerArbeitShift 4
#define LOG_Himmelfahrt                         8975      // 1 Bit, Bit 3
#define     LOG_HimmelfahrtMask 0x08
#define     LOG_HimmelfahrtShift 3
#define LOG_Pfingstsonntag                      8975      // 1 Bit, Bit 2
#define     LOG_PfingstsonntagMask 0x04
#define     LOG_PfingstsonntagShift 2
#define LOG_Pfingstmontag                       8975      // 1 Bit, Bit 1
#define     LOG_PfingstmontagMask 0x02
#define     LOG_PfingstmontagShift 1
#define LOG_Fronleichnam                        8975      // 1 Bit, Bit 0
#define     LOG_FronleichnamMask 0x01
#define     LOG_FronleichnamShift 0
#define LOG_Friedensfest                        8976      // 1 Bit, Bit 7
#define     LOG_FriedensfestMask 0x80
#define     LOG_FriedensfestShift 7
#define LOG_MariaHimmelfahrt                    8976      // 1 Bit, Bit 6
#define     LOG_MariaHimmelfahrtMask 0x40
#define     LOG_MariaHimmelfahrtShift 6
#define LOG_DeutscheEinheit                     8976      // 1 Bit, Bit 5
#define     LOG_DeutscheEinheitMask 0x20
#define     LOG_DeutscheEinheitShift 5
#define LOG_Reformationstag                     8976      // 1 Bit, Bit 4
#define     LOG_ReformationstagMask 0x10
#define     LOG_ReformationstagShift 4
#define LOG_Allerheiligen                       8976      // 1 Bit, Bit 3
#define     LOG_AllerheiligenMask 0x08
#define     LOG_AllerheiligenShift 3
#define LOG_BussBettag                          8976      // 1 Bit, Bit 2
#define     LOG_BussBettagMask 0x04
#define     LOG_BussBettagShift 2
#define LOG_Advent1                             8976      // 1 Bit, Bit 1
#define     LOG_Advent1Mask 0x02
#define     LOG_Advent1Shift 1
#define LOG_Advent2                             8976      // 1 Bit, Bit 0
#define     LOG_Advent2Mask 0x01
#define     LOG_Advent2Shift 0
#define LOG_Advent3                             8977      // 1 Bit, Bit 7
#define     LOG_Advent3Mask 0x80
#define     LOG_Advent3Shift 7
#define LOG_Advent4                             8977      // 1 Bit, Bit 6
#define     LOG_Advent4Mask 0x40
#define     LOG_Advent4Shift 6
#define LOG_Heiligabend                         8977      // 1 Bit, Bit 5
#define     LOG_HeiligabendMask 0x20
#define     LOG_HeiligabendShift 5
#define LOG_Weihnachtstag1                      8977      // 1 Bit, Bit 4
#define     LOG_Weihnachtstag1Mask 0x10
#define     LOG_Weihnachtstag1Shift 4
#define LOG_Weihnachtstag2                      8977      // 1 Bit, Bit 3
#define     LOG_Weihnachtstag2Mask 0x08
#define     LOG_Weihnachtstag2Shift 3
#define LOG_Silvester                           8977      // 1 Bit, Bit 2
#define     LOG_SilvesterMask 0x04
#define     LOG_SilvesterShift 2
#define LOG_Nationalfeiertag                    8977      // 1 Bit, Bit 1
#define     LOG_NationalfeiertagMask 0x02
#define     LOG_NationalfeiertagShift 1
#define LOG_MariaEmpfaengnis                    8977      // 1 Bit, Bit 0
#define     LOG_MariaEmpfaengnisMask 0x01
#define     LOG_MariaEmpfaengnisShift 0
#define LOG_NationalfeiertagSchweiz             8978      // 1 Bit, Bit 7
#define     LOG_NationalfeiertagSchweizMask 0x80
#define     LOG_NationalfeiertagSchweizShift 7
#define LOG_Totensonntag                        8978      // 1 Bit, Bit 6
#define     LOG_TotensonntagMask 0x40
#define     LOG_TotensonntagShift 6
#define LOG_Weltkindertag                       8978      // 1 Bit, Bit 5
#define     LOG_WeltkindertagMask 0x20
#define     LOG_WeltkindertagShift 5
#define LOG_UserFormula1                        8979      // char*, 99 Byte
#define     LOG_UserFormula1Length 99
#define LOG_UserFormula1Active                  9078      // 1 Bit, Bit 7
#define     LOG_UserFormula1ActiveMask 0x80
#define     LOG_UserFormula1ActiveShift 7
#define LOG_UserFormula2                        9079      // char*, 99 Byte
#define     LOG_UserFormula2Length 99
#define LOG_UserFormula2Active                  9178      // 1 Bit, Bit 7
#define     LOG_UserFormula2ActiveMask 0x80
#define     LOG_UserFormula2ActiveShift 7
#define LOG_UserFormula3                        9179      // char*, 99 Byte
#define     LOG_UserFormula3Length 99
#define LOG_UserFormula3Active                  9278      // 1 Bit, Bit 7
#define     LOG_UserFormula3ActiveMask 0x80
#define     LOG_UserFormula3ActiveShift 7
#define LOG_UserFormula4                        9279      // char*, 99 Byte
#define     LOG_UserFormula4Length 99
#define LOG_UserFormula4Active                  9378      // 1 Bit, Bit 7
#define     LOG_UserFormula4ActiveMask 0x80
#define     LOG_UserFormula4ActiveShift 7
#define LOG_UserFormula5                        9379      // char*, 99 Byte
#define     LOG_UserFormula5Length 99
#define LOG_UserFormula5Active                  9478      // 1 Bit, Bit 7
#define     LOG_UserFormula5ActiveMask 0x80
#define     LOG_UserFormula5ActiveShift 7
#define LOG_UserFormula6                        9479      // char*, 99 Byte
#define     LOG_UserFormula6Length 99
#define LOG_UserFormula6Active                  9578      // 1 Bit, Bit 7
#define     LOG_UserFormula6ActiveMask 0x80
#define     LOG_UserFormula6ActiveShift 7
#define LOG_UserFormula7                        9579      // char*, 99 Byte
#define     LOG_UserFormula7Length 99
#define LOG_UserFormula7Active                  9678      // 1 Bit, Bit 7
#define     LOG_UserFormula7ActiveMask 0x80
#define     LOG_UserFormula7ActiveShift 7
#define LOG_UserFormula8                        9679      // char*, 99 Byte
#define     LOG_UserFormula8Length 99
#define LOG_UserFormula8Active                  9778      // 1 Bit, Bit 7
#define     LOG_UserFormula8ActiveMask 0x80
#define     LOG_UserFormula8ActiveShift 7
#define LOG_UserFormula9                        9779      // char*, 99 Byte
#define     LOG_UserFormula9Length 99
#define LOG_UserFormula9Active                  9878      // 1 Bit, Bit 7
#define     LOG_UserFormula9ActiveMask 0x80
#define     LOG_UserFormula9ActiveShift 7
#define LOG_UserFormula10                       9879      // char*, 99 Byte
#define     LOG_UserFormula10Length 99
#define LOG_UserFormula10Active                 9978      // 1 Bit, Bit 7
#define     LOG_UserFormula10ActiveMask 0x80
#define     LOG_UserFormula10ActiveShift 7
#define LOG_UserFormula11                       9979      // char*, 99 Byte
#define     LOG_UserFormula11Length 99
#define LOG_UserFormula11Active                 10078      // 1 Bit, Bit 7
#define     LOG_UserFormula11ActiveMask 0x80
#define     LOG_UserFormula11ActiveShift 7
#define LOG_UserFormula12                       10079      // char*, 99 Byte
#define     LOG_UserFormula12Length 99
#define LOG_UserFormula12Active                 10178      // 1 Bit, Bit 7
#define     LOG_UserFormula12ActiveMask 0x80
#define     LOG_UserFormula12ActiveShift 7
#define LOG_UserFormula13                       10179      // char*, 99 Byte
#define     LOG_UserFormula13Length 99
#define LOG_UserFormula13Active                 10278      // 1 Bit, Bit 7
#define     LOG_UserFormula13ActiveMask 0x80
#define     LOG_UserFormula13ActiveShift 7
#define LOG_UserFormula14                       10279      // char*, 99 Byte
#define     LOG_UserFormula14Length 99
#define LOG_UserFormula14Active                 10378      // 1 Bit, Bit 7
#define     LOG_UserFormula14ActiveMask 0x80
#define     LOG_UserFormula14ActiveShift 7
#define LOG_UserFormula15                       10379      // char*, 99 Byte
#define     LOG_UserFormula15Length 99
#define LOG_UserFormula15Active                 10478      // 1 Bit, Bit 7
#define     LOG_UserFormula15ActiveMask 0x80
#define     LOG_UserFormula15ActiveShift 7
#define LOG_UserFormula16                       10479      // char*, 99 Byte
#define     LOG_UserFormula16Length 99
#define LOG_UserFormula16Active                 10578      // 1 Bit, Bit 7
#define     LOG_UserFormula16ActiveMask 0x80
#define     LOG_UserFormula16ActiveShift 7
#define LOG_UserFormula17                       10579      // char*, 99 Byte
#define     LOG_UserFormula17Length 99
#define LOG_UserFormula17Active                 10678      // 1 Bit, Bit 7
#define     LOG_UserFormula17ActiveMask 0x80
#define     LOG_UserFormula17ActiveShift 7
#define LOG_UserFormula18                       10679      // char*, 99 Byte
#define     LOG_UserFormula18Length 99
#define LOG_UserFormula18Active                 10778      // 1 Bit, Bit 7
#define     LOG_UserFormula18ActiveMask 0x80
#define     LOG_UserFormula18ActiveShift 7
#define LOG_UserFormula19                       10779      // char*, 99 Byte
#define     LOG_UserFormula19Length 99
#define LOG_UserFormula19Active                 10878      // 1 Bit, Bit 7
#define     LOG_UserFormula19ActiveMask 0x80
#define     LOG_UserFormula19ActiveShift 7
#define LOG_UserFormula20                       10879      // char*, 99 Byte
#define     LOG_UserFormula20Length 99
#define LOG_UserFormula20Active                 10978      // 1 Bit, Bit 7
#define     LOG_UserFormula20ActiveMask 0x80
#define     LOG_UserFormula20ActiveShift 7
#define LOG_UserFormula21                       10979      // char*, 99 Byte
#define     LOG_UserFormula21Length 99
#define LOG_UserFormula21Active                 11078      // 1 Bit, Bit 7
#define     LOG_UserFormula21ActiveMask 0x80
#define     LOG_UserFormula21ActiveShift 7
#define LOG_UserFormula22                       11079      // char*, 99 Byte
#define     LOG_UserFormula22Length 99
#define LOG_UserFormula22Active                 11178      // 1 Bit, Bit 7
#define     LOG_UserFormula22ActiveMask 0x80
#define     LOG_UserFormula22ActiveShift 7
#define LOG_UserFormula23                       11179      // char*, 99 Byte
#define     LOG_UserFormula23Length 99
#define LOG_UserFormula23Active                 11278      // 1 Bit, Bit 7
#define     LOG_UserFormula23ActiveMask 0x80
#define     LOG_UserFormula23ActiveShift 7
#define LOG_UserFormula24                       11279      // char*, 99 Byte
#define     LOG_UserFormula24Length 99
#define LOG_UserFormula24Active                 11378      // 1 Bit, Bit 7
#define     LOG_UserFormula24ActiveMask 0x80
#define     LOG_UserFormula24ActiveShift 7
#define LOG_UserFormula25                       11379      // char*, 99 Byte
#define     LOG_UserFormula25Length 99
#define LOG_UserFormula25Active                 11478      // 1 Bit, Bit 7
#define     LOG_UserFormula25ActiveMask 0x80
#define     LOG_UserFormula25ActiveShift 7
#define LOG_UserFormula26                       11479      // char*, 99 Byte
#define     LOG_UserFormula26Length 99
#define LOG_UserFormula26Active                 11578      // 1 Bit, Bit 7
#define     LOG_UserFormula26ActiveMask 0x80
#define     LOG_UserFormula26ActiveShift 7
#define LOG_UserFormula27                       11579      // char*, 99 Byte
#define     LOG_UserFormula27Length 99
#define LOG_UserFormula27Active                 11678      // 1 Bit, Bit 7
#define     LOG_UserFormula27ActiveMask 0x80
#define     LOG_UserFormula27ActiveShift 7
#define LOG_UserFormula28                       11679      // char*, 99 Byte
#define     LOG_UserFormula28Length 99
#define LOG_UserFormula28Active                 11778      // 1 Bit, Bit 7
#define     LOG_UserFormula28ActiveMask 0x80
#define     LOG_UserFormula28ActiveShift 7
#define LOG_UserFormula29                       11779      // char*, 99 Byte
#define     LOG_UserFormula29Length 99
#define LOG_UserFormula29Active                 11878      // 1 Bit, Bit 7
#define     LOG_UserFormula29ActiveMask 0x80
#define     LOG_UserFormula29ActiveShift 7
#define LOG_UserFormula30                       11879      // char*, 99 Byte
#define     LOG_UserFormula30Length 99
#define LOG_UserFormula30Active                 11978      // 1 Bit, Bit 7
#define     LOG_UserFormula30ActiveMask 0x80
#define     LOG_UserFormula30ActiveShift 7

// Verfügbare Kanäle
#define ParamLOG_VisibleChannels                     (knx.paramByte(LOG_VisibleChannels))
// Urlaubsbehandlung aktivieren?
#define ParamLOG_VacationKo                          ((bool)(knx.paramByte(LOG_VacationKo) & LOG_VacationKoMask))
// Feiertage auf dem Bus verfügbar machen?
#define ParamLOG_HolidayKo                           ((bool)(knx.paramByte(LOG_HolidayKo) & LOG_HolidayKoMask))
// Nach Neustart Urlaubsinfo lesen?
#define ParamLOG_VacationRead                        ((bool)(knx.paramByte(LOG_VacationRead) & LOG_VacationReadMask))
// Nach Neuberechnung Feiertagsinfo senden?
#define ParamLOG_HolidaySend                         ((bool)(knx.paramByte(LOG_HolidaySend) & LOG_HolidaySendMask))
// 1. Neujahr
#define ParamLOG_Neujahr                             ((bool)(knx.paramByte(LOG_Neujahr) & LOG_NeujahrMask))
// 2. Heilige Drei Könige
#define ParamLOG_DreiKoenige                         ((bool)(knx.paramByte(LOG_DreiKoenige) & LOG_DreiKoenigeMask))
// 3. Weiberfastnacht
#define ParamLOG_Weiberfastnacht                     ((bool)(knx.paramByte(LOG_Weiberfastnacht) & LOG_WeiberfastnachtMask))
// 4. Rosenmontag
#define ParamLOG_Rosenmontag                         ((bool)(knx.paramByte(LOG_Rosenmontag) & LOG_RosenmontagMask))
// 5. Fastnachtsdienstag
#define ParamLOG_Fastnachtsdienstag                  ((bool)(knx.paramByte(LOG_Fastnachtsdienstag) & LOG_FastnachtsdienstagMask))
// 6. Aschermittwoch
#define ParamLOG_Aschermittwoch                      ((bool)(knx.paramByte(LOG_Aschermittwoch) & LOG_AschermittwochMask))
// 7. Frauentag
#define ParamLOG_Frauentag                           ((bool)(knx.paramByte(LOG_Frauentag) & LOG_FrauentagMask))
// 8. Gründonnerstag
#define ParamLOG_Gruendonnerstag                     ((bool)(knx.paramByte(LOG_Gruendonnerstag) & LOG_GruendonnerstagMask))
// 9. Karfreitag
#define ParamLOG_Karfreitag                          ((bool)(knx.paramByte(LOG_Karfreitag) & LOG_KarfreitagMask))
// 10. Ostersonntag
#define ParamLOG_Ostersonntag                        ((bool)(knx.paramByte(LOG_Ostersonntag) & LOG_OstersonntagMask))
// 11. Ostermontag
#define ParamLOG_Ostermontag                         ((bool)(knx.paramByte(LOG_Ostermontag) & LOG_OstermontagMask))
// 12. Tag der Arbeit
#define ParamLOG_TagDerArbeit                        ((bool)(knx.paramByte(LOG_TagDerArbeit) & LOG_TagDerArbeitMask))
// 13. Christi Himmelfahrt
#define ParamLOG_Himmelfahrt                         ((bool)(knx.paramByte(LOG_Himmelfahrt) & LOG_HimmelfahrtMask))
// 14. Pfingstsonntag
#define ParamLOG_Pfingstsonntag                      ((bool)(knx.paramByte(LOG_Pfingstsonntag) & LOG_PfingstsonntagMask))
// 15. Pfingstmontag
#define ParamLOG_Pfingstmontag                       ((bool)(knx.paramByte(LOG_Pfingstmontag) & LOG_PfingstmontagMask))
// 16. Fronleichnam
#define ParamLOG_Fronleichnam                        ((bool)(knx.paramByte(LOG_Fronleichnam) & LOG_FronleichnamMask))
// 17. Hohes Friedensfest
#define ParamLOG_Friedensfest                        ((bool)(knx.paramByte(LOG_Friedensfest) & LOG_FriedensfestMask))
// 18. Mariä Himmelfahrt
#define ParamLOG_MariaHimmelfahrt                    ((bool)(knx.paramByte(LOG_MariaHimmelfahrt) & LOG_MariaHimmelfahrtMask))
// 19. Tag der Deutschen Einheit
#define ParamLOG_DeutscheEinheit                     ((bool)(knx.paramByte(LOG_DeutscheEinheit) & LOG_DeutscheEinheitMask))
// 20. Reformationstag
#define ParamLOG_Reformationstag                     ((bool)(knx.paramByte(LOG_Reformationstag) & LOG_ReformationstagMask))
// 21. Allerheiligen
#define ParamLOG_Allerheiligen                       ((bool)(knx.paramByte(LOG_Allerheiligen) & LOG_AllerheiligenMask))
// 22. Buß- und Bettag
#define ParamLOG_BussBettag                          ((bool)(knx.paramByte(LOG_BussBettag) & LOG_BussBettagMask))
// 23. Erster Advent
#define ParamLOG_Advent1                             ((bool)(knx.paramByte(LOG_Advent1) & LOG_Advent1Mask))
// 24. Zweiter Advent
#define ParamLOG_Advent2                             ((bool)(knx.paramByte(LOG_Advent2) & LOG_Advent2Mask))
// 25. Dritter Advent
#define ParamLOG_Advent3                             ((bool)(knx.paramByte(LOG_Advent3) & LOG_Advent3Mask))
// 26. Vierter Advent
#define ParamLOG_Advent4                             ((bool)(knx.paramByte(LOG_Advent4) & LOG_Advent4Mask))
// 27. Heiligabend
#define ParamLOG_Heiligabend                         ((bool)(knx.paramByte(LOG_Heiligabend) & LOG_HeiligabendMask))
// 28. Erster Weihnachtstag
#define ParamLOG_Weihnachtstag1                      ((bool)(knx.paramByte(LOG_Weihnachtstag1) & LOG_Weihnachtstag1Mask))
// 29. Zweiter Weihnachtstag
#define ParamLOG_Weihnachtstag2                      ((bool)(knx.paramByte(LOG_Weihnachtstag2) & LOG_Weihnachtstag2Mask))
// 30. Silvester
#define ParamLOG_Silvester                           ((bool)(knx.paramByte(LOG_Silvester) & LOG_SilvesterMask))
// 31. Nationalfeiertag (AT)
#define ParamLOG_Nationalfeiertag                    ((bool)(knx.paramByte(LOG_Nationalfeiertag) & LOG_NationalfeiertagMask))
// 32. Maria Empfängnis (AT)
#define ParamLOG_MariaEmpfaengnis                    ((bool)(knx.paramByte(LOG_MariaEmpfaengnis) & LOG_MariaEmpfaengnisMask))
// 33. Nationalfeiertag (CH)
#define ParamLOG_NationalfeiertagSchweiz             ((bool)(knx.paramByte(LOG_NationalfeiertagSchweiz) & LOG_NationalfeiertagSchweizMask))
// 34. Totensonntag
#define ParamLOG_Totensonntag                        ((bool)(knx.paramByte(LOG_Totensonntag) & LOG_TotensonntagMask))
// 35. Weltkindertag
#define ParamLOG_Weltkindertag                       ((bool)(knx.paramByte(LOG_Weltkindertag) & LOG_WeltkindertagMask))
// Formeldefinition
#define ParamLOG_UserFormula1                        (knx.paramData(LOG_UserFormula1))
#define ParamLOG_UserFormula1Str                     (knx.paramString(LOG_UserFormula1, LOG_UserFormula1Length))
// Benutzerformel 1 aktiv
#define ParamLOG_UserFormula1Active                  ((bool)(knx.paramByte(LOG_UserFormula1Active) & LOG_UserFormula1ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula2                        (knx.paramData(LOG_UserFormula2))
#define ParamLOG_UserFormula2Str                     (knx.paramString(LOG_UserFormula2, LOG_UserFormula2Length))
// Benutzerformel 2 aktiv
#define ParamLOG_UserFormula2Active                  ((bool)(knx.paramByte(LOG_UserFormula2Active) & LOG_UserFormula2ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula3                        (knx.paramData(LOG_UserFormula3))
#define ParamLOG_UserFormula3Str                     (knx.paramString(LOG_UserFormula3, LOG_UserFormula3Length))
// Benutzerformel 3 aktiv
#define ParamLOG_UserFormula3Active                  ((bool)(knx.paramByte(LOG_UserFormula3Active) & LOG_UserFormula3ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula4                        (knx.paramData(LOG_UserFormula4))
#define ParamLOG_UserFormula4Str                     (knx.paramString(LOG_UserFormula4, LOG_UserFormula4Length))
// Benutzerformel 4 aktiv
#define ParamLOG_UserFormula4Active                  ((bool)(knx.paramByte(LOG_UserFormula4Active) & LOG_UserFormula4ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula5                        (knx.paramData(LOG_UserFormula5))
#define ParamLOG_UserFormula5Str                     (knx.paramString(LOG_UserFormula5, LOG_UserFormula5Length))
// Benutzerformel 5 aktiv
#define ParamLOG_UserFormula5Active                  ((bool)(knx.paramByte(LOG_UserFormula5Active) & LOG_UserFormula5ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula6                        (knx.paramData(LOG_UserFormula6))
#define ParamLOG_UserFormula6Str                     (knx.paramString(LOG_UserFormula6, LOG_UserFormula6Length))
// Benutzerformel 6 aktiv
#define ParamLOG_UserFormula6Active                  ((bool)(knx.paramByte(LOG_UserFormula6Active) & LOG_UserFormula6ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula7                        (knx.paramData(LOG_UserFormula7))
#define ParamLOG_UserFormula7Str                     (knx.paramString(LOG_UserFormula7, LOG_UserFormula7Length))
// Benutzerformel 7 aktiv
#define ParamLOG_UserFormula7Active                  ((bool)(knx.paramByte(LOG_UserFormula7Active) & LOG_UserFormula7ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula8                        (knx.paramData(LOG_UserFormula8))
#define ParamLOG_UserFormula8Str                     (knx.paramString(LOG_UserFormula8, LOG_UserFormula8Length))
// Benutzerformel 8 aktiv
#define ParamLOG_UserFormula8Active                  ((bool)(knx.paramByte(LOG_UserFormula8Active) & LOG_UserFormula8ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula9                        (knx.paramData(LOG_UserFormula9))
#define ParamLOG_UserFormula9Str                     (knx.paramString(LOG_UserFormula9, LOG_UserFormula9Length))
// Benutzerformel 9 aktiv
#define ParamLOG_UserFormula9Active                  ((bool)(knx.paramByte(LOG_UserFormula9Active) & LOG_UserFormula9ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula10                       (knx.paramData(LOG_UserFormula10))
#define ParamLOG_UserFormula10Str                    (knx.paramString(LOG_UserFormula10, LOG_UserFormula10Length))
// Benutzerformel 10 aktiv
#define ParamLOG_UserFormula10Active                 ((bool)(knx.paramByte(LOG_UserFormula10Active) & LOG_UserFormula10ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula11                       (knx.paramData(LOG_UserFormula11))
#define ParamLOG_UserFormula11Str                    (knx.paramString(LOG_UserFormula11, LOG_UserFormula11Length))
// Benutzerformel 11 aktiv
#define ParamLOG_UserFormula11Active                 ((bool)(knx.paramByte(LOG_UserFormula11Active) & LOG_UserFormula11ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula12                       (knx.paramData(LOG_UserFormula12))
#define ParamLOG_UserFormula12Str                    (knx.paramString(LOG_UserFormula12, LOG_UserFormula12Length))
// Benutzerformel 12 aktiv
#define ParamLOG_UserFormula12Active                 ((bool)(knx.paramByte(LOG_UserFormula12Active) & LOG_UserFormula12ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula13                       (knx.paramData(LOG_UserFormula13))
#define ParamLOG_UserFormula13Str                    (knx.paramString(LOG_UserFormula13, LOG_UserFormula13Length))
// Benutzerformel 13 aktiv
#define ParamLOG_UserFormula13Active                 ((bool)(knx.paramByte(LOG_UserFormula13Active) & LOG_UserFormula13ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula14                       (knx.paramData(LOG_UserFormula14))
#define ParamLOG_UserFormula14Str                    (knx.paramString(LOG_UserFormula14, LOG_UserFormula14Length))
// Benutzerformel 14 aktiv
#define ParamLOG_UserFormula14Active                 ((bool)(knx.paramByte(LOG_UserFormula14Active) & LOG_UserFormula14ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula15                       (knx.paramData(LOG_UserFormula15))
#define ParamLOG_UserFormula15Str                    (knx.paramString(LOG_UserFormula15, LOG_UserFormula15Length))
// Benutzerformel 15 aktiv
#define ParamLOG_UserFormula15Active                 ((bool)(knx.paramByte(LOG_UserFormula15Active) & LOG_UserFormula15ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula16                       (knx.paramData(LOG_UserFormula16))
#define ParamLOG_UserFormula16Str                    (knx.paramString(LOG_UserFormula16, LOG_UserFormula16Length))
// Benutzerformel 16 aktiv
#define ParamLOG_UserFormula16Active                 ((bool)(knx.paramByte(LOG_UserFormula16Active) & LOG_UserFormula16ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula17                       (knx.paramData(LOG_UserFormula17))
#define ParamLOG_UserFormula17Str                    (knx.paramString(LOG_UserFormula17, LOG_UserFormula17Length))
// Benutzerformel 17 aktiv
#define ParamLOG_UserFormula17Active                 ((bool)(knx.paramByte(LOG_UserFormula17Active) & LOG_UserFormula17ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula18                       (knx.paramData(LOG_UserFormula18))
#define ParamLOG_UserFormula18Str                    (knx.paramString(LOG_UserFormula18, LOG_UserFormula18Length))
// Benutzerformel 18 aktiv
#define ParamLOG_UserFormula18Active                 ((bool)(knx.paramByte(LOG_UserFormula18Active) & LOG_UserFormula18ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula19                       (knx.paramData(LOG_UserFormula19))
#define ParamLOG_UserFormula19Str                    (knx.paramString(LOG_UserFormula19, LOG_UserFormula19Length))
// Benutzerformel 19 aktiv
#define ParamLOG_UserFormula19Active                 ((bool)(knx.paramByte(LOG_UserFormula19Active) & LOG_UserFormula19ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula20                       (knx.paramData(LOG_UserFormula20))
#define ParamLOG_UserFormula20Str                    (knx.paramString(LOG_UserFormula20, LOG_UserFormula20Length))
// Benutzerformel 20 aktiv
#define ParamLOG_UserFormula20Active                 ((bool)(knx.paramByte(LOG_UserFormula20Active) & LOG_UserFormula20ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula21                       (knx.paramData(LOG_UserFormula21))
#define ParamLOG_UserFormula21Str                    (knx.paramString(LOG_UserFormula21, LOG_UserFormula21Length))
// Benutzerformel 21 aktiv
#define ParamLOG_UserFormula21Active                 ((bool)(knx.paramByte(LOG_UserFormula21Active) & LOG_UserFormula21ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula22                       (knx.paramData(LOG_UserFormula22))
#define ParamLOG_UserFormula22Str                    (knx.paramString(LOG_UserFormula22, LOG_UserFormula22Length))
// Benutzerformel 22 aktiv
#define ParamLOG_UserFormula22Active                 ((bool)(knx.paramByte(LOG_UserFormula22Active) & LOG_UserFormula22ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula23                       (knx.paramData(LOG_UserFormula23))
#define ParamLOG_UserFormula23Str                    (knx.paramString(LOG_UserFormula23, LOG_UserFormula23Length))
// Benutzerformel 23 aktiv
#define ParamLOG_UserFormula23Active                 ((bool)(knx.paramByte(LOG_UserFormula23Active) & LOG_UserFormula23ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula24                       (knx.paramData(LOG_UserFormula24))
#define ParamLOG_UserFormula24Str                    (knx.paramString(LOG_UserFormula24, LOG_UserFormula24Length))
// Benutzerformel 24 aktiv
#define ParamLOG_UserFormula24Active                 ((bool)(knx.paramByte(LOG_UserFormula24Active) & LOG_UserFormula24ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula25                       (knx.paramData(LOG_UserFormula25))
#define ParamLOG_UserFormula25Str                    (knx.paramString(LOG_UserFormula25, LOG_UserFormula25Length))
// Benutzerformel 25 aktiv
#define ParamLOG_UserFormula25Active                 ((bool)(knx.paramByte(LOG_UserFormula25Active) & LOG_UserFormula25ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula26                       (knx.paramData(LOG_UserFormula26))
#define ParamLOG_UserFormula26Str                    (knx.paramString(LOG_UserFormula26, LOG_UserFormula26Length))
// Benutzerformel 26 aktiv
#define ParamLOG_UserFormula26Active                 ((bool)(knx.paramByte(LOG_UserFormula26Active) & LOG_UserFormula26ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula27                       (knx.paramData(LOG_UserFormula27))
#define ParamLOG_UserFormula27Str                    (knx.paramString(LOG_UserFormula27, LOG_UserFormula27Length))
// Benutzerformel 27 aktiv
#define ParamLOG_UserFormula27Active                 ((bool)(knx.paramByte(LOG_UserFormula27Active) & LOG_UserFormula27ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula28                       (knx.paramData(LOG_UserFormula28))
#define ParamLOG_UserFormula28Str                    (knx.paramString(LOG_UserFormula28, LOG_UserFormula28Length))
// Benutzerformel 28 aktiv
#define ParamLOG_UserFormula28Active                 ((bool)(knx.paramByte(LOG_UserFormula28Active) & LOG_UserFormula28ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula29                       (knx.paramData(LOG_UserFormula29))
#define ParamLOG_UserFormula29Str                    (knx.paramString(LOG_UserFormula29, LOG_UserFormula29Length))
// Benutzerformel 29 aktiv
#define ParamLOG_UserFormula29Active                 ((bool)(knx.paramByte(LOG_UserFormula29Active) & LOG_UserFormula29ActiveMask))
// Formeldefinition
#define ParamLOG_UserFormula30                       (knx.paramData(LOG_UserFormula30))
#define ParamLOG_UserFormula30Str                    (knx.paramString(LOG_UserFormula30, LOG_UserFormula30Length))
// Benutzerformel 30 aktiv
#define ParamLOG_UserFormula30Active                 ((bool)(knx.paramByte(LOG_UserFormula30Active) & LOG_UserFormula30ActiveMask))

#define LOG_KoVacation 15
#define LOG_KoHoliday1 16
#define LOG_KoHoliday2 17

// Urlaub
#define KoLOG_Vacation                            (knx.getGroupObject(LOG_KoVacation))
// Welcher Feiertag ist heute?
#define KoLOG_Holiday1                            (knx.getGroupObject(LOG_KoHoliday1))
// Welcher Feiertag ist morgen?
#define KoLOG_Holiday2                            (knx.getGroupObject(LOG_KoHoliday2))

#define LOG_ChannelCount 99

// Parameter per channel
#define LOG_ParamBlockOffset 11979
#define LOG_ParamBlockSize 89
#define LOG_ParamCalcIndex(index) (index + LOG_ParamBlockOffset + _channelIndex * LOG_ParamBlockSize)

#define LOG_fChannelDelayBase                    0      // 2 Bits, Bit 7-6
#define     LOG_fChannelDelayBaseMask 0xC0
#define     LOG_fChannelDelayBaseShift 6
#define LOG_fChannelDelayTime                    0      // 14 Bits, Bit 13-0
#define     LOG_fChannelDelayTimeMask 0x3FFF
#define     LOG_fChannelDelayTimeShift 0
#define LOG_fLogic                               2      // 8 Bits, Bit 7-0
#define LOG_fCalculate                           3      // 2 Bits, Bit 1-0
#define     LOG_fCalculateMask 0x03
#define     LOG_fCalculateShift 0
#define LOG_fDisable                             3      // 1 Bit, Bit 2
#define     LOG_fDisableMask 0x04
#define     LOG_fDisableShift 2
#define LOG_fTGate                               3      // 1 Bit, Bit 4
#define     LOG_fTGateMask 0x10
#define     LOG_fTGateShift 4
#define LOG_fOInternalOn                         3      // 1 Bit, Bit 5
#define     LOG_fOInternalOnMask 0x20
#define     LOG_fOInternalOnShift 5
#define LOG_fOInternalOff                        3      // 1 Bit, Bit 6
#define     LOG_fOInternalOffMask 0x40
#define     LOG_fOInternalOffShift 6
#define LOG_fTrigger                             4      // 8 Bits, Bit 7-0
#define LOG_fTriggerE1                           4      // 1 Bit, Bit 0
#define     LOG_fTriggerE1Mask 0x01
#define     LOG_fTriggerE1Shift 0
#define LOG_fTriggerE2                           4      // 1 Bit, Bit 1
#define     LOG_fTriggerE2Mask 0x02
#define     LOG_fTriggerE2Shift 1
#define LOG_fTriggerI1                           4      // 1 Bit, Bit 2
#define     LOG_fTriggerI1Mask 0x04
#define     LOG_fTriggerI1Shift 2
#define LOG_fTriggerI2                           4      // 1 Bit, Bit 3
#define     LOG_fTriggerI2Mask 0x08
#define     LOG_fTriggerI2Shift 3
#define LOG_fTriggerTime                         4      // 8 Bits, Bit 7-0
#define LOG_fTriggerGateClose                    5      // 2 Bits, Bit 7-6
#define     LOG_fTriggerGateCloseMask 0xC0
#define     LOG_fTriggerGateCloseShift 6
#define LOG_fTriggerGateOpen                     5      // 2 Bits, Bit 5-4
#define     LOG_fTriggerGateOpenMask 0x30
#define     LOG_fTriggerGateOpenShift 4
#define LOG_fE1ConvertInt                        6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertIntMask 0xF0
#define     LOG_fE1ConvertIntShift 4
#define LOG_fE1Convert                           6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertMask 0xF0
#define     LOG_fE1ConvertShift 4
#define LOG_fE1ConvertFloat                      6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertFloatMask 0xF0
#define     LOG_fE1ConvertFloatShift 4
#define LOG_fE1ConvertSpecial                    6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertSpecialMask 0xF0
#define     LOG_fE1ConvertSpecialShift 4
#define LOG_fE1ConvertBool                       6      // 4 Bits, Bit 7-4
#define     LOG_fE1ConvertBoolMask 0xF0
#define     LOG_fE1ConvertBoolShift 4
#define LOG_fE1                                  6      // 2 Bits, Bit 1-0
#define     LOG_fE1Mask 0x03
#define     LOG_fE1Shift 0
#define LOG_fE1Dpt                               7      // 8 Bits, Bit 7-0
#define LOG_fE1RepeatBase                        8      // 2 Bits, Bit 7-6
#define     LOG_fE1RepeatBaseMask 0xC0
#define     LOG_fE1RepeatBaseShift 6
#define LOG_fE1RepeatTime                        8      // 14 Bits, Bit 13-0
#define     LOG_fE1RepeatTimeMask 0x3FFF
#define     LOG_fE1RepeatTimeShift 0
#define LOG_fE1OtherKO                          10      // uint16_t
#define LOG_fE1OtherKORel                       10      // int16_t
#define LOG_fE1Default                          12      // 2 Bits, Bit 1-0
#define     LOG_fE1DefaultMask 0x03
#define     LOG_fE1DefaultShift 0
#define LOG_fE1DefaultExt                       12      // 2 Bits, Bit 1-0
#define     LOG_fE1DefaultExtMask 0x03
#define     LOG_fE1DefaultExtShift 0
#define LOG_fE1DefaultEEPROM                    12      // 1 Bit, Bit 2
#define     LOG_fE1DefaultEEPROMMask 0x04
#define     LOG_fE1DefaultEEPROMShift 2
#define LOG_fE1DefaultRepeat                    12      // 1 Bit, Bit 3
#define     LOG_fE1DefaultRepeatMask 0x08
#define     LOG_fE1DefaultRepeatShift 3
#define LOG_fE1UseOtherKO                       12      // 2 Bits, Bit 5-4
#define     LOG_fE1UseOtherKOMask 0x30
#define     LOG_fE1UseOtherKOShift 4
#define LOG_fE1LowDelta                         13      // int32_t
#define LOG_fE1HighDelta                        17      // int32_t
#define LOG_fE1LowDeltaFloat                    13      // float (4 Byte)
#define LOG_fE1HighDeltaFloat                   17      // float (4 Byte)
#define LOG_fE1LowDeltaDouble                   13      // float (4 Byte)
#define LOG_fE1HighDeltaDouble                  17      // float (4 Byte)
#define LOG_fE1Low0Valid                        20      // 1 Bit, Bit 7
#define     LOG_fE1Low0ValidMask 0x80
#define     LOG_fE1Low0ValidShift 7
#define LOG_fE1Low1Valid                        20      // 1 Bit, Bit 6
#define     LOG_fE1Low1ValidMask 0x40
#define     LOG_fE1Low1ValidShift 6
#define LOG_fE1Low2Valid                        20      // 1 Bit, Bit 5
#define     LOG_fE1Low2ValidMask 0x20
#define     LOG_fE1Low2ValidShift 5
#define LOG_fE1Low3Valid                        20      // 1 Bit, Bit 4
#define     LOG_fE1Low3ValidMask 0x10
#define     LOG_fE1Low3ValidShift 4
#define LOG_fE1Low4Valid                        20      // 1 Bit, Bit 3
#define     LOG_fE1Low4ValidMask 0x08
#define     LOG_fE1Low4ValidShift 3
#define LOG_fE1Low5Valid                        20      // 1 Bit, Bit 2
#define     LOG_fE1Low5ValidMask 0x04
#define     LOG_fE1Low5ValidShift 2
#define LOG_fE1Low6Valid                        20      // 1 Bit, Bit 1
#define     LOG_fE1Low6ValidMask 0x02
#define     LOG_fE1Low6ValidShift 1
#define LOG_fE1Low0Dpt2                         13      // 8 Bits, Bit 7-0
#define LOG_fE1Low1Dpt2                         14      // 8 Bits, Bit 7-0
#define LOG_fE1Low2Dpt2                         15      // 8 Bits, Bit 7-0
#define LOG_fE1Low3Dpt2                         16      // 8 Bits, Bit 7-0
#define LOG_fE1LowDpt2Fix                       13      // 8 Bits, Bit 7-0
#define LOG_fE1Low0Dpt3Dir                      13      // 5 Bits, Bit 7-3
#define     LOG_fE1Low0Dpt3DirMask 0xF8
#define     LOG_fE1Low0Dpt3DirShift 3
#define LOG_fE1Low0Dpt3Dim                      13      // 3 Bits, Bit 2-0
#define     LOG_fE1Low0Dpt3DimMask 0x07
#define     LOG_fE1Low0Dpt3DimShift 0
#define LOG_fE1Low1Dpt3Dir                      14      // 5 Bits, Bit 7-3
#define     LOG_fE1Low1Dpt3DirMask 0xF8
#define     LOG_fE1Low1Dpt3DirShift 3
#define LOG_fE1Low1Dpt3Dim                      14      // 3 Bits, Bit 2-0
#define     LOG_fE1Low1Dpt3DimMask 0x07
#define     LOG_fE1Low1Dpt3DimShift 0
#define LOG_fE1Low2Dpt3Dir                      15      // 5 Bits, Bit 7-3
#define     LOG_fE1Low2Dpt3DirMask 0xF8
#define     LOG_fE1Low2Dpt3DirShift 3
#define LOG_fE1Low2Dpt3Dim                      15      // 3 Bits, Bit 2-0
#define     LOG_fE1Low2Dpt3DimMask 0x07
#define     LOG_fE1Low2Dpt3DimShift 0
#define LOG_fE1Low3Dpt3Dir                      16      // 5 Bits, Bit 7-3
#define     LOG_fE1Low3Dpt3DirMask 0xF8
#define     LOG_fE1Low3Dpt3DirShift 3
#define LOG_fE1Low3Dpt3Dim                      16      // 3 Bits, Bit 2-0
#define     LOG_fE1Low3Dpt3DimMask 0x07
#define     LOG_fE1Low3Dpt3DimShift 0
#define LOG_fE1LowDpt3FixDir                    13      // 5 Bits, Bit 7-3
#define     LOG_fE1LowDpt3FixDirMask 0xF8
#define     LOG_fE1LowDpt3FixDirShift 3
#define LOG_fE1LowDpt3FixDim                    13      // 3 Bits, Bit 2-0
#define     LOG_fE1LowDpt3FixDimMask 0x07
#define     LOG_fE1LowDpt3FixDimShift 0
#define LOG_fE1LowDpt5                          13      // uint8_t
#define LOG_fE1HighDpt5                         17      // uint8_t
#define LOG_fE1Low0Dpt5In                       13      // uint8_t
#define LOG_fE1Low1Dpt5In                       14      // uint8_t
#define LOG_fE1Low2Dpt5In                       15      // uint8_t
#define LOG_fE1Low3Dpt5In                       16      // uint8_t
#define LOG_fE1Low4Dpt5In                       17      // uint8_t
#define LOG_fE1Low5Dpt5In                       18      // uint8_t
#define LOG_fE1Low6Dpt5In                       19      // uint8_t
#define LOG_fE1LowDpt5Fix                       13      // uint8_t
#define LOG_fE1LowDpt5001                       13      // uint8_t
#define LOG_fE1HighDpt5001                      17      // uint8_t
#define LOG_fE1Low0Dpt5xIn                      13      // uint8_t
#define LOG_fE1Low1Dpt5xIn                      14      // uint8_t
#define LOG_fE1Low2Dpt5xIn                      15      // uint8_t
#define LOG_fE1Low3Dpt5xIn                      16      // uint8_t
#define LOG_fE1Low4Dpt5xIn                      17      // uint8_t
#define LOG_fE1Low5Dpt5xIn                      18      // uint8_t
#define LOG_fE1Low6Dpt5xIn                      19      // uint8_t
#define LOG_fE1LowDpt5xFix                      13      // uint8_t
#define LOG_fE1LowDpt6                          13      // int8_t
#define LOG_fE1HighDpt6                         17      // int8_t
#define LOG_fE1Low0Dpt6In                       13      // int8_t
#define LOG_fE1Low1Dpt6In                       14      // int8_t
#define LOG_fE1Low2Dpt6In                       15      // int8_t
#define LOG_fE1Low3Dpt6In                       16      // int8_t
#define LOG_fE1Low4Dpt6In                       17      // int8_t
#define LOG_fE1Low5Dpt6In                       18      // int8_t
#define LOG_fE1Low6Dpt6In                       19      // int8_t
#define LOG_fE1LowDpt6Fix                       13      // int8_t
#define LOG_fE1LowDpt7                          13      // uint16_t
#define LOG_fE1HighDpt7                         17      // uint16_t
#define LOG_fE1Low0Dpt7In                       13      // uint16_t
#define LOG_fE1Low1Dpt7In                       15      // uint16_t
#define LOG_fE1Low2Dpt7In                       17      // uint16_t
#define LOG_fE1LowDpt7Fix                       13      // uint16_t
#define LOG_fE1LowDpt8                          13      // int16_t
#define LOG_fE1HighDpt8                         17      // int16_t
#define LOG_fE1Low0Dpt8In                       13      // int16_t
#define LOG_fE1Low1Dpt8In                       15      // int16_t
#define LOG_fE1Low2Dpt8In                       17      // int16_t
#define LOG_fE1LowDpt8Fix                       13      // int16_t
#define LOG_fE1LowDpt9                          13      // float (4 Byte)
#define LOG_fE1HighDpt9                         17      // float (4 Byte)
#define LOG_fE1LowDpt9Fix                       13      // float (4 Byte)
#define LOG_fE1LowDpt12                         13      // uint32_t
#define LOG_fE1HighDpt12                        17      // uint32_t
#define LOG_fE1LowDpt12Fix                      13      // uint32_t
#define LOG_fE1LowDpt13                         13      // int32_t
#define LOG_fE1HighDpt13                        17      // int32_t
#define LOG_fE1LowDpt13Fix                      13      // int32_t
#define LOG_fE1LowDpt14                         13      // float (4 Byte)
#define LOG_fE1HighDpt14                        17      // float (4 Byte)
#define LOG_fE1LowDpt14Fix                      13      // float (4 Byte)
#define LOG_fE1Low0Dpt17                        13      // 8 Bits, Bit 7-0
#define LOG_fE1Low1Dpt17                        14      // 8 Bits, Bit 7-0
#define LOG_fE1Low2Dpt17                        15      // 8 Bits, Bit 7-0
#define LOG_fE1Low3Dpt17                        16      // 8 Bits, Bit 7-0
#define LOG_fE1Low4Dpt17                        17      // 8 Bits, Bit 7-0
#define LOG_fE1Low5Dpt17                        18      // 8 Bits, Bit 7-0
#define LOG_fE1Low6Dpt17                        19      // 8 Bits, Bit 7-0
#define LOG_fE1Low7Dpt17                        20      // 8 Bits, Bit 7-0
#define LOG_fE1LowDpt17Fix                      13      // 8 Bits, Bit 7-0
#define LOG_fE1LowDptRGB                        13      // int32_t
#define LOG_fE1HighDptRGB                       17      // int32_t
#define LOG_fE1LowDptRGBFix                     13      // int32_t
#define LOG_fE2ConvertInt                       21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertIntMask 0xF0
#define     LOG_fE2ConvertIntShift 4
#define LOG_fE2Convert                          21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertMask 0xF0
#define     LOG_fE2ConvertShift 4
#define LOG_fE2ConvertFloat                     21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertFloatMask 0xF0
#define     LOG_fE2ConvertFloatShift 4
#define LOG_fE2ConvertSpecial                   21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertSpecialMask 0xF0
#define     LOG_fE2ConvertSpecialShift 4
#define LOG_fE2ConvertBool                      21      // 4 Bits, Bit 7-4
#define     LOG_fE2ConvertBoolMask 0xF0
#define     LOG_fE2ConvertBoolShift 4
#define LOG_fE2                                 21      // 2 Bits, Bit 1-0
#define     LOG_fE2Mask 0x03
#define     LOG_fE2Shift 0
#define LOG_fE2Dpt                              22      // 8 Bits, Bit 7-0
#define LOG_fE2RepeatBase                       23      // 2 Bits, Bit 7-6
#define     LOG_fE2RepeatBaseMask 0xC0
#define     LOG_fE2RepeatBaseShift 6
#define LOG_fE2RepeatTime                       23      // 14 Bits, Bit 13-0
#define     LOG_fE2RepeatTimeMask 0x3FFF
#define     LOG_fE2RepeatTimeShift 0
#define LOG_fE2OtherKO                          25      // uint16_t
#define LOG_fE2OtherKORel                       25      // int16_t
#define LOG_fE2Default                          27      // 2 Bits, Bit 1-0
#define     LOG_fE2DefaultMask 0x03
#define     LOG_fE2DefaultShift 0
#define LOG_fE2DefaultExt                       27      // 2 Bits, Bit 1-0
#define     LOG_fE2DefaultExtMask 0x03
#define     LOG_fE2DefaultExtShift 0
#define LOG_fE2DefaultEEPROM                    27      // 1 Bit, Bit 2
#define     LOG_fE2DefaultEEPROMMask 0x04
#define     LOG_fE2DefaultEEPROMShift 2
#define LOG_fE2DefaultRepeat                    27      // 1 Bit, Bit 3
#define     LOG_fE2DefaultRepeatMask 0x08
#define     LOG_fE2DefaultRepeatShift 3
#define LOG_fE2UseOtherKO                       27      // 2 Bits, Bit 5-4
#define     LOG_fE2UseOtherKOMask 0x30
#define     LOG_fE2UseOtherKOShift 4
#define LOG_fE2LowDelta                         28      // int32_t
#define LOG_fE2HighDelta                        32      // int32_t
#define LOG_fE2LowDeltaFloat                    28      // float (4 Byte)
#define LOG_fE2HighDeltaFloat                   32      // float (4 Byte)
#define LOG_fE2LowDeltaDouble                   28      // float (4 Byte)
#define LOG_fE2HighDeltaDouble                  32      // float (4 Byte)
#define LOG_fE2Low0Valid                        35      // 1 Bit, Bit 7
#define     LOG_fE2Low0ValidMask 0x80
#define     LOG_fE2Low0ValidShift 7
#define LOG_fE2Low1Valid                        35      // 1 Bit, Bit 6
#define     LOG_fE2Low1ValidMask 0x40
#define     LOG_fE2Low1ValidShift 6
#define LOG_fE2Low2Valid                        35      // 1 Bit, Bit 5
#define     LOG_fE2Low2ValidMask 0x20
#define     LOG_fE2Low2ValidShift 5
#define LOG_fE2Low3Valid                        35      // 1 Bit, Bit 4
#define     LOG_fE2Low3ValidMask 0x10
#define     LOG_fE2Low3ValidShift 4
#define LOG_fE2Low4Valid                        35      // 1 Bit, Bit 3
#define     LOG_fE2Low4ValidMask 0x08
#define     LOG_fE2Low4ValidShift 3
#define LOG_fE2Low5Valid                        35      // 1 Bit, Bit 2
#define     LOG_fE2Low5ValidMask 0x04
#define     LOG_fE2Low5ValidShift 2
#define LOG_fE2Low6Valid                        35      // 1 Bit, Bit 1
#define     LOG_fE2Low6ValidMask 0x02
#define     LOG_fE2Low6ValidShift 1
#define LOG_fE2Low0Dpt2                         28      // 8 Bits, Bit 7-0
#define LOG_fE2Low1Dpt2                         29      // 8 Bits, Bit 7-0
#define LOG_fE2Low2Dpt2                         30      // 8 Bits, Bit 7-0
#define LOG_fE2Low3Dpt2                         31      // 8 Bits, Bit 7-0
#define LOG_fE2LowDpt2Fix                       28      // 8 Bits, Bit 7-0
#define LOG_fE2Low0Dpt3Dir                      28      // 5 Bits, Bit 7-3
#define     LOG_fE2Low0Dpt3DirMask 0xF8
#define     LOG_fE2Low0Dpt3DirShift 3
#define LOG_fE2Low0Dpt3Dim                      28      // 3 Bits, Bit 2-0
#define     LOG_fE2Low0Dpt3DimMask 0x07
#define     LOG_fE2Low0Dpt3DimShift 0
#define LOG_fE2Low1Dpt3Dir                      29      // 5 Bits, Bit 7-3
#define     LOG_fE2Low1Dpt3DirMask 0xF8
#define     LOG_fE2Low1Dpt3DirShift 3
#define LOG_fE2Low1Dpt3Dim                      29      // 3 Bits, Bit 2-0
#define     LOG_fE2Low1Dpt3DimMask 0x07
#define     LOG_fE2Low1Dpt3DimShift 0
#define LOG_fE2Low2Dpt3Dir                      30      // 5 Bits, Bit 7-3
#define     LOG_fE2Low2Dpt3DirMask 0xF8
#define     LOG_fE2Low2Dpt3DirShift 3
#define LOG_fE2Low2Dpt3Dim                      30      // 3 Bits, Bit 2-0
#define     LOG_fE2Low2Dpt3DimMask 0x07
#define     LOG_fE2Low2Dpt3DimShift 0
#define LOG_fE2Low3Dpt3Dir                      31      // 5 Bits, Bit 7-3
#define     LOG_fE2Low3Dpt3DirMask 0xF8
#define     LOG_fE2Low3Dpt3DirShift 3
#define LOG_fE2Low3Dpt3Dim                      31      // 3 Bits, Bit 2-0
#define     LOG_fE2Low3Dpt3DimMask 0x07
#define     LOG_fE2Low3Dpt3DimShift 0
#define LOG_fE2LowDpt3FixDir                    28      // 5 Bits, Bit 7-3
#define     LOG_fE2LowDpt3FixDirMask 0xF8
#define     LOG_fE2LowDpt3FixDirShift 3
#define LOG_fE2LowDpt3FixDim                    28      // 3 Bits, Bit 2-0
#define     LOG_fE2LowDpt3FixDimMask 0x07
#define     LOG_fE2LowDpt3FixDimShift 0
#define LOG_fE2LowDpt5                          28      // uint8_t
#define LOG_fE2HighDpt5                         32      // uint8_t
#define LOG_fE2Low0Dpt5In                       28      // uint8_t
#define LOG_fE2Low1Dpt5In                       29      // uint8_t
#define LOG_fE2Low2Dpt5In                       30      // uint8_t
#define LOG_fE2Low3Dpt5In                       31      // uint8_t
#define LOG_fE2Low4Dpt5In                       32      // uint8_t
#define LOG_fE2Low5Dpt5In                       33      // uint8_t
#define LOG_fE2Low6Dpt5In                       34      // uint8_t
#define LOG_fE2LowDpt5Fix                       28      // uint8_t
#define LOG_fE2LowDpt5001                       28      // uint8_t
#define LOG_fE2HighDpt5001                      32      // uint8_t
#define LOG_fE2Low0Dpt5xIn                      28      // uint8_t
#define LOG_fE2Low1Dpt5xIn                      29      // uint8_t
#define LOG_fE2Low2Dpt5xIn                      30      // uint8_t
#define LOG_fE2Low3Dpt5xIn                      31      // uint8_t
#define LOG_fE2Low4Dpt5xIn                      32      // uint8_t
#define LOG_fE2Low5Dpt5xIn                      33      // uint8_t
#define LOG_fE2Low6Dpt5xIn                      34      // uint8_t
#define LOG_fE2LowDpt5xFix                      28      // uint8_t
#define LOG_fE2LowDpt6                          28      // int8_t
#define LOG_fE2HighDpt6                         32      // int8_t
#define LOG_fE2Low0Dpt6In                       28      // int8_t
#define LOG_fE2Low1Dpt6In                       29      // int8_t
#define LOG_fE2Low2Dpt6In                       30      // int8_t
#define LOG_fE2Low3Dpt6In                       31      // int8_t
#define LOG_fE2Low4Dpt6In                       32      // int8_t
#define LOG_fE2Low5Dpt6In                       33      // int8_t
#define LOG_fE2Low6Dpt6In                       34      // int8_t
#define LOG_fE2LowDpt6Fix                       28      // int8_t
#define LOG_fE2LowDpt7                          28      // uint16_t
#define LOG_fE2HighDpt7                         32      // uint16_t
#define LOG_fE2Low0Dpt7In                       28      // uint16_t
#define LOG_fE2Low1Dpt7In                       30      // uint16_t
#define LOG_fE2Low2Dpt7In                       32      // uint16_t
#define LOG_fE2LowDpt7Fix                       28      // uint16_t
#define LOG_fE2LowDpt8                          28      // int16_t
#define LOG_fE2HighDpt8                         32      // int16_t
#define LOG_fE2Low0Dpt8In                       28      // int16_t
#define LOG_fE2Low1Dpt8In                       30      // int16_t
#define LOG_fE2Low2Dpt8In                       32      // int16_t
#define LOG_fE2LowDpt8Fix                       28      // int16_t
#define LOG_fE2LowDpt9                          28      // float (4 Byte)
#define LOG_fE2HighDpt9                         32      // float (4 Byte)
#define LOG_fE2LowDpt9Fix                       28      // float (4 Byte)
#define LOG_fE2LowDpt12                         28      // uint32_t
#define LOG_fE2HighDpt12                        32      // uint32_t
#define LOG_fE2LowDpt12Fix                      28      // uint32_t
#define LOG_fE2LowDpt13                         28      // int32_t
#define LOG_fE2HighDpt13                        32      // int32_t
#define LOG_fE2LowDpt13Fix                      28      // int32_t
#define LOG_fE2LowDpt14                         28      // float (4 Byte)
#define LOG_fE2HighDpt14                        32      // float (4 Byte)
#define LOG_fE2LowDpt14Fix                      28      // float (4 Byte)
#define LOG_fE2Low0Dpt17                        28      // 8 Bits, Bit 7-0
#define LOG_fE2Low1Dpt17                        29      // 8 Bits, Bit 7-0
#define LOG_fE2Low2Dpt17                        30      // 8 Bits, Bit 7-0
#define LOG_fE2Low3Dpt17                        31      // 8 Bits, Bit 7-0
#define LOG_fE2Low4Dpt17                        32      // 8 Bits, Bit 7-0
#define LOG_fE2Low5Dpt17                        33      // 8 Bits, Bit 7-0
#define LOG_fE2Low6Dpt17                        34      // 8 Bits, Bit 7-0
#define LOG_fE2Low7Dpt17                        35      // 8 Bits, Bit 7-0
#define LOG_fE2LowDpt17Fix                      28      // 8 Bits, Bit 7-0
#define LOG_fE2LowDptRGB                        28      // int32_t
#define LOG_fE2HighDptRGB                       32      // int32_t
#define LOG_fE2LowDptRGBFix                     28      // int32_t
#define LOG_fTd1DuskDawn                         6      // 4 Bits, Bit 7-4
#define     LOG_fTd1DuskDawnMask 0xF0
#define     LOG_fTd1DuskDawnShift 4
#define LOG_fTd2DuskDawn                         6      // 4 Bits, Bit 3-0
#define     LOG_fTd2DuskDawnMask 0x0F
#define     LOG_fTd2DuskDawnShift 0
#define LOG_fTd3DuskDawn                         7      // 4 Bits, Bit 7-4
#define     LOG_fTd3DuskDawnMask 0xF0
#define     LOG_fTd3DuskDawnShift 4
#define LOG_fTd4DuskDawn                         7      // 4 Bits, Bit 3-0
#define     LOG_fTd4DuskDawnMask 0x0F
#define     LOG_fTd4DuskDawnShift 0
#define LOG_fTd5DuskDawn                         8      // 4 Bits, Bit 7-4
#define     LOG_fTd5DuskDawnMask 0xF0
#define     LOG_fTd5DuskDawnShift 4
#define LOG_fTd6DuskDawn                         8      // 4 Bits, Bit 3-0
#define     LOG_fTd6DuskDawnMask 0x0F
#define     LOG_fTd6DuskDawnShift 0
#define LOG_fTd7DuskDawn                         9      // 4 Bits, Bit 7-4
#define     LOG_fTd7DuskDawnMask 0xF0
#define     LOG_fTd7DuskDawnShift 4
#define LOG_fTd8DuskDawn                         9      // 4 Bits, Bit 3-0
#define     LOG_fTd8DuskDawnMask 0x0F
#define     LOG_fTd8DuskDawnShift 0
#define LOG_fTYearDay                           10      // 2 Bits, Bit 7-6
#define     LOG_fTYearDayMask 0xC0
#define     LOG_fTYearDayShift 6
#define LOG_fTHoliday                           10      // 2 Bits, Bit 5-4
#define     LOG_fTHolidayMask 0x30
#define     LOG_fTHolidayShift 4
#define LOG_fTRestoreState                      10      // 2 Bits, Bit 3-2
#define     LOG_fTRestoreStateMask 0x0C
#define     LOG_fTRestoreStateShift 2
#define LOG_fTVacation                          10      // 2 Bits, Bit 1-0
#define     LOG_fTVacationMask 0x03
#define     LOG_fTVacationShift 0
#define LOG_fTd1ValueNum                        11      // uint8_t
#define LOG_fTd2ValueNum                        12      // uint8_t
#define LOG_fTd3ValueNum                        13      // uint8_t
#define LOG_fTd4ValueNum                        14      // uint8_t
#define LOG_fTd5ValueNum                        15      // uint8_t
#define LOG_fTd6ValueNum                        16      // uint8_t
#define LOG_fTd7ValueNum                        17      // uint8_t
#define LOG_fTd8ValueNum                        18      // uint8_t
#define LOG_fTd1Value                           20      // 1 Bit, Bit 7
#define     LOG_fTd1ValueMask 0x80
#define     LOG_fTd1ValueShift 7
#define LOG_fTd1Degree                          20      // 6 Bits, Bit 6-1
#define     LOG_fTd1DegreeMask 0x7E
#define     LOG_fTd1DegreeShift 1
#define LOG_fTd1HourAbs                         20      // 5 Bits, Bit 5-1
#define     LOG_fTd1HourAbsMask 0x3E
#define     LOG_fTd1HourAbsShift 1
#define LOG_fTd1HourRel                         20      // 5 Bits, Bit 5-1
#define     LOG_fTd1HourRelMask 0x3E
#define     LOG_fTd1HourRelShift 1
#define LOG_fTd1HourRelShort                    20      // 5 Bits, Bit 5-1
#define     LOG_fTd1HourRelShortMask 0x3E
#define     LOG_fTd1HourRelShortShift 1
#define LOG_fTd1MinuteAbs                       20      // 6 Bits, Bit 0--5
#define LOG_fTd1MinuteRel                       20      // 6 Bits, Bit 0--5
#define LOG_fTd1Weekday                         21      // 3 Bits, Bit 2-0
#define     LOG_fTd1WeekdayMask 0x07
#define     LOG_fTd1WeekdayShift 0
#define LOG_fTd2Value                           22      // 1 Bit, Bit 7
#define     LOG_fTd2ValueMask 0x80
#define     LOG_fTd2ValueShift 7
#define LOG_fTd2Degree                          22      // 6 Bits, Bit 6-1
#define     LOG_fTd2DegreeMask 0x7E
#define     LOG_fTd2DegreeShift 1
#define LOG_fTd2HourAbs                         22      // 5 Bits, Bit 5-1
#define     LOG_fTd2HourAbsMask 0x3E
#define     LOG_fTd2HourAbsShift 1
#define LOG_fTd2HourRel                         22      // 5 Bits, Bit 5-1
#define     LOG_fTd2HourRelMask 0x3E
#define     LOG_fTd2HourRelShift 1
#define LOG_fTd2HourRelShort                    22      // 5 Bits, Bit 5-1
#define     LOG_fTd2HourRelShortMask 0x3E
#define     LOG_fTd2HourRelShortShift 1
#define LOG_fTd2MinuteAbs                       22      // 6 Bits, Bit 0--5
#define LOG_fTd2MinuteRel                       22      // 6 Bits, Bit 0--5
#define LOG_fTd2Weekday                         23      // 3 Bits, Bit 2-0
#define     LOG_fTd2WeekdayMask 0x07
#define     LOG_fTd2WeekdayShift 0
#define LOG_fTd3Value                           24      // 1 Bit, Bit 7
#define     LOG_fTd3ValueMask 0x80
#define     LOG_fTd3ValueShift 7
#define LOG_fTd3Degree                          24      // 6 Bits, Bit 6-1
#define     LOG_fTd3DegreeMask 0x7E
#define     LOG_fTd3DegreeShift 1
#define LOG_fTd3HourAbs                         24      // 5 Bits, Bit 5-1
#define     LOG_fTd3HourAbsMask 0x3E
#define     LOG_fTd3HourAbsShift 1
#define LOG_fTd3HourRel                         24      // 5 Bits, Bit 5-1
#define     LOG_fTd3HourRelMask 0x3E
#define     LOG_fTd3HourRelShift 1
#define LOG_fTd3HourRelShort                    24      // 5 Bits, Bit 5-1
#define     LOG_fTd3HourRelShortMask 0x3E
#define     LOG_fTd3HourRelShortShift 1
#define LOG_fTd3MinuteAbs                       24      // 6 Bits, Bit 0--5
#define LOG_fTd3MinuteRel                       24      // 6 Bits, Bit 0--5
#define LOG_fTd3Weekday                         25      // 3 Bits, Bit 2-0
#define     LOG_fTd3WeekdayMask 0x07
#define     LOG_fTd3WeekdayShift 0
#define LOG_fTd4Value                           26      // 1 Bit, Bit 7
#define     LOG_fTd4ValueMask 0x80
#define     LOG_fTd4ValueShift 7
#define LOG_fTd4Degree                          26      // 6 Bits, Bit 6-1
#define     LOG_fTd4DegreeMask 0x7E
#define     LOG_fTd4DegreeShift 1
#define LOG_fTd4HourAbs                         26      // 5 Bits, Bit 5-1
#define     LOG_fTd4HourAbsMask 0x3E
#define     LOG_fTd4HourAbsShift 1
#define LOG_fTd4HourRel                         26      // 5 Bits, Bit 5-1
#define     LOG_fTd4HourRelMask 0x3E
#define     LOG_fTd4HourRelShift 1
#define LOG_fTd4HourRelShort                    26      // 5 Bits, Bit 5-1
#define     LOG_fTd4HourRelShortMask 0x3E
#define     LOG_fTd4HourRelShortShift 1
#define LOG_fTd4MinuteAbs                       26      // 6 Bits, Bit 0--5
#define LOG_fTd4MinuteRel                       26      // 6 Bits, Bit 0--5
#define LOG_fTd4Weekday                         27      // 3 Bits, Bit 2-0
#define     LOG_fTd4WeekdayMask 0x07
#define     LOG_fTd4WeekdayShift 0
#define LOG_fTd5Value                           28      // 1 Bit, Bit 7
#define     LOG_fTd5ValueMask 0x80
#define     LOG_fTd5ValueShift 7
#define LOG_fTd5Degree                          28      // 6 Bits, Bit 6-1
#define     LOG_fTd5DegreeMask 0x7E
#define     LOG_fTd5DegreeShift 1
#define LOG_fTd5HourAbs                         28      // 5 Bits, Bit 5-1
#define     LOG_fTd5HourAbsMask 0x3E
#define     LOG_fTd5HourAbsShift 1
#define LOG_fTd5HourRel                         28      // 5 Bits, Bit 5-1
#define     LOG_fTd5HourRelMask 0x3E
#define     LOG_fTd5HourRelShift 1
#define LOG_fTd5HourRelShort                    28      // 5 Bits, Bit 5-1
#define     LOG_fTd5HourRelShortMask 0x3E
#define     LOG_fTd5HourRelShortShift 1
#define LOG_fTd5MinuteAbs                       28      // 6 Bits, Bit 0--5
#define LOG_fTd5MinuteRel                       28      // 6 Bits, Bit 0--5
#define LOG_fTd5Weekday                         29      // 3 Bits, Bit 2-0
#define     LOG_fTd5WeekdayMask 0x07
#define     LOG_fTd5WeekdayShift 0
#define LOG_fTd6Value                           30      // 1 Bit, Bit 7
#define     LOG_fTd6ValueMask 0x80
#define     LOG_fTd6ValueShift 7
#define LOG_fTd6Degree                          30      // 6 Bits, Bit 6-1
#define     LOG_fTd6DegreeMask 0x7E
#define     LOG_fTd6DegreeShift 1
#define LOG_fTd6HourAbs                         30      // 5 Bits, Bit 5-1
#define     LOG_fTd6HourAbsMask 0x3E
#define     LOG_fTd6HourAbsShift 1
#define LOG_fTd6HourRel                         30      // 5 Bits, Bit 5-1
#define     LOG_fTd6HourRelMask 0x3E
#define     LOG_fTd6HourRelShift 1
#define LOG_fTd6HourRelShort                    30      // 5 Bits, Bit 5-1
#define     LOG_fTd6HourRelShortMask 0x3E
#define     LOG_fTd6HourRelShortShift 1
#define LOG_fTd6MinuteAbs                       30      // 6 Bits, Bit 0--5
#define LOG_fTd6MinuteRel                       30      // 6 Bits, Bit 0--5
#define LOG_fTd6Weekday                         31      // 3 Bits, Bit 2-0
#define     LOG_fTd6WeekdayMask 0x07
#define     LOG_fTd6WeekdayShift 0
#define LOG_fTd7Value                           32      // 1 Bit, Bit 7
#define     LOG_fTd7ValueMask 0x80
#define     LOG_fTd7ValueShift 7
#define LOG_fTd7Degree                          32      // 6 Bits, Bit 6-1
#define     LOG_fTd7DegreeMask 0x7E
#define     LOG_fTd7DegreeShift 1
#define LOG_fTd7HourAbs                         32      // 5 Bits, Bit 5-1
#define     LOG_fTd7HourAbsMask 0x3E
#define     LOG_fTd7HourAbsShift 1
#define LOG_fTd7HourRel                         32      // 5 Bits, Bit 5-1
#define     LOG_fTd7HourRelMask 0x3E
#define     LOG_fTd7HourRelShift 1
#define LOG_fTd7HourRelShort                    32      // 5 Bits, Bit 5-1
#define     LOG_fTd7HourRelShortMask 0x3E
#define     LOG_fTd7HourRelShortShift 1
#define LOG_fTd7MinuteAbs                       32      // 6 Bits, Bit 0--5
#define LOG_fTd7MinuteRel                       32      // 6 Bits, Bit 0--5
#define LOG_fTd7Weekday                         33      // 3 Bits, Bit 2-0
#define     LOG_fTd7WeekdayMask 0x07
#define     LOG_fTd7WeekdayShift 0
#define LOG_fTd8Value                           34      // 1 Bit, Bit 7
#define     LOG_fTd8ValueMask 0x80
#define     LOG_fTd8ValueShift 7
#define LOG_fTd8Degree                          34      // 6 Bits, Bit 6-1
#define     LOG_fTd8DegreeMask 0x7E
#define     LOG_fTd8DegreeShift 1
#define LOG_fTd8HourAbs                         34      // 5 Bits, Bit 5-1
#define     LOG_fTd8HourAbsMask 0x3E
#define     LOG_fTd8HourAbsShift 1
#define LOG_fTd8HourRel                         34      // 5 Bits, Bit 5-1
#define     LOG_fTd8HourRelMask 0x3E
#define     LOG_fTd8HourRelShift 1
#define LOG_fTd8HourRelShort                    34      // 5 Bits, Bit 5-1
#define     LOG_fTd8HourRelShortMask 0x3E
#define     LOG_fTd8HourRelShortShift 1
#define LOG_fTd8MinuteAbs                       34      // 6 Bits, Bit 0--5
#define LOG_fTd8MinuteRel                       34      // 6 Bits, Bit 0--5
#define LOG_fTd8Weekday                         35      // 3 Bits, Bit 2-0
#define     LOG_fTd8WeekdayMask 0x07
#define     LOG_fTd8WeekdayShift 0
#define LOG_fTy1Weekday1                        28      // 1 Bit, Bit 7
#define     LOG_fTy1Weekday1Mask 0x80
#define     LOG_fTy1Weekday1Shift 7
#define LOG_fTy1Weekday2                        28      // 1 Bit, Bit 6
#define     LOG_fTy1Weekday2Mask 0x40
#define     LOG_fTy1Weekday2Shift 6
#define LOG_fTy1Weekday3                        28      // 1 Bit, Bit 5
#define     LOG_fTy1Weekday3Mask 0x20
#define     LOG_fTy1Weekday3Shift 5
#define LOG_fTy1Weekday4                        28      // 1 Bit, Bit 4
#define     LOG_fTy1Weekday4Mask 0x10
#define     LOG_fTy1Weekday4Shift 4
#define LOG_fTy1Weekday5                        28      // 1 Bit, Bit 3
#define     LOG_fTy1Weekday5Mask 0x08
#define     LOG_fTy1Weekday5Shift 3
#define LOG_fTy1Weekday6                        28      // 1 Bit, Bit 2
#define     LOG_fTy1Weekday6Mask 0x04
#define     LOG_fTy1Weekday6Shift 2
#define LOG_fTy1Weekday7                        28      // 1 Bit, Bit 1
#define     LOG_fTy1Weekday7Mask 0x02
#define     LOG_fTy1Weekday7Shift 1
#define LOG_fTy1Day                             28      // 7 Bits, Bit 7-1
#define     LOG_fTy1DayMask 0xFE
#define     LOG_fTy1DayShift 1
#define LOG_fTy1IsWeekday                       28      // 1 Bit, Bit 0
#define     LOG_fTy1IsWeekdayMask 0x01
#define     LOG_fTy1IsWeekdayShift 0
#define LOG_fTy1Month                           29      // 4 Bits, Bit 7-4
#define     LOG_fTy1MonthMask 0xF0
#define     LOG_fTy1MonthShift 4
#define LOG_fTy2Weekday1                        30      // 1 Bit, Bit 7
#define     LOG_fTy2Weekday1Mask 0x80
#define     LOG_fTy2Weekday1Shift 7
#define LOG_fTy2Weekday2                        30      // 1 Bit, Bit 6
#define     LOG_fTy2Weekday2Mask 0x40
#define     LOG_fTy2Weekday2Shift 6
#define LOG_fTy2Weekday3                        30      // 1 Bit, Bit 5
#define     LOG_fTy2Weekday3Mask 0x20
#define     LOG_fTy2Weekday3Shift 5
#define LOG_fTy2Weekday4                        30      // 1 Bit, Bit 4
#define     LOG_fTy2Weekday4Mask 0x10
#define     LOG_fTy2Weekday4Shift 4
#define LOG_fTy2Weekday5                        30      // 1 Bit, Bit 3
#define     LOG_fTy2Weekday5Mask 0x08
#define     LOG_fTy2Weekday5Shift 3
#define LOG_fTy2Weekday6                        30      // 1 Bit, Bit 2
#define     LOG_fTy2Weekday6Mask 0x04
#define     LOG_fTy2Weekday6Shift 2
#define LOG_fTy2Weekday7                        30      // 1 Bit, Bit 1
#define     LOG_fTy2Weekday7Mask 0x02
#define     LOG_fTy2Weekday7Shift 1
#define LOG_fTy2Day                             30      // 7 Bits, Bit 7-1
#define     LOG_fTy2DayMask 0xFE
#define     LOG_fTy2DayShift 1
#define LOG_fTy2IsWeekday                       30      // 1 Bit, Bit 0
#define     LOG_fTy2IsWeekdayMask 0x01
#define     LOG_fTy2IsWeekdayShift 0
#define LOG_fTy2Month                           31      // 4 Bits, Bit 7-4
#define     LOG_fTy2MonthMask 0xF0
#define     LOG_fTy2MonthShift 4
#define LOG_fTy3Weekday1                        32      // 1 Bit, Bit 7
#define     LOG_fTy3Weekday1Mask 0x80
#define     LOG_fTy3Weekday1Shift 7
#define LOG_fTy3Weekday2                        32      // 1 Bit, Bit 6
#define     LOG_fTy3Weekday2Mask 0x40
#define     LOG_fTy3Weekday2Shift 6
#define LOG_fTy3Weekday3                        32      // 1 Bit, Bit 5
#define     LOG_fTy3Weekday3Mask 0x20
#define     LOG_fTy3Weekday3Shift 5
#define LOG_fTy3Weekday4                        32      // 1 Bit, Bit 4
#define     LOG_fTy3Weekday4Mask 0x10
#define     LOG_fTy3Weekday4Shift 4
#define LOG_fTy3Weekday5                        32      // 1 Bit, Bit 3
#define     LOG_fTy3Weekday5Mask 0x08
#define     LOG_fTy3Weekday5Shift 3
#define LOG_fTy3Weekday6                        32      // 1 Bit, Bit 2
#define     LOG_fTy3Weekday6Mask 0x04
#define     LOG_fTy3Weekday6Shift 2
#define LOG_fTy3Weekday7                        32      // 1 Bit, Bit 1
#define     LOG_fTy3Weekday7Mask 0x02
#define     LOG_fTy3Weekday7Shift 1
#define LOG_fTy3Day                             32      // 7 Bits, Bit 7-1
#define     LOG_fTy3DayMask 0xFE
#define     LOG_fTy3DayShift 1
#define LOG_fTy3IsWeekday                       32      // 1 Bit, Bit 0
#define     LOG_fTy3IsWeekdayMask 0x01
#define     LOG_fTy3IsWeekdayShift 0
#define LOG_fTy3Month                           33      // 4 Bits, Bit 7-4
#define     LOG_fTy3MonthMask 0xF0
#define     LOG_fTy3MonthShift 4
#define LOG_fTy4Weekday1                        34      // 1 Bit, Bit 7
#define     LOG_fTy4Weekday1Mask 0x80
#define     LOG_fTy4Weekday1Shift 7
#define LOG_fTy4Weekday2                        34      // 1 Bit, Bit 6
#define     LOG_fTy4Weekday2Mask 0x40
#define     LOG_fTy4Weekday2Shift 6
#define LOG_fTy4Weekday3                        34      // 1 Bit, Bit 5
#define     LOG_fTy4Weekday3Mask 0x20
#define     LOG_fTy4Weekday3Shift 5
#define LOG_fTy4Weekday4                        34      // 1 Bit, Bit 4
#define     LOG_fTy4Weekday4Mask 0x10
#define     LOG_fTy4Weekday4Shift 4
#define LOG_fTy4Weekday5                        34      // 1 Bit, Bit 3
#define     LOG_fTy4Weekday5Mask 0x08
#define     LOG_fTy4Weekday5Shift 3
#define LOG_fTy4Weekday6                        34      // 1 Bit, Bit 2
#define     LOG_fTy4Weekday6Mask 0x04
#define     LOG_fTy4Weekday6Shift 2
#define LOG_fTy4Weekday7                        34      // 1 Bit, Bit 1
#define     LOG_fTy4Weekday7Mask 0x02
#define     LOG_fTy4Weekday7Shift 1
#define LOG_fTy4Day                             34      // 7 Bits, Bit 7-1
#define     LOG_fTy4DayMask 0xFE
#define     LOG_fTy4DayShift 1
#define LOG_fTy4IsWeekday                       34      // 1 Bit, Bit 0
#define     LOG_fTy4IsWeekdayMask 0x01
#define     LOG_fTy4IsWeekdayShift 0
#define LOG_fTy4Month                           35      // 4 Bits, Bit 7-4
#define     LOG_fTy4MonthMask 0xF0
#define     LOG_fTy4MonthShift 4
#define LOG_fI1                                 36      // 2 Bits, Bit 7-6
#define     LOG_fI1Mask 0xC0
#define     LOG_fI1Shift 6
#define LOG_fI1Kind                             36      // 2 Bits, Bit 5-4
#define     LOG_fI1KindMask 0x30
#define     LOG_fI1KindShift 4
#define LOG_fI1AsTrigger                        36      // 1 Bit, Bit 3
#define     LOG_fI1AsTriggerMask 0x08
#define     LOG_fI1AsTriggerShift 3
#define LOG_fI1InternalInputType                36      // 1 Bit, Bit 2
#define     LOG_fI1InternalInputTypeMask 0x04
#define     LOG_fI1InternalInputTypeShift 2
#define LOG_fI1Function                         37      // uint8_t
#define LOG_fI1FunctionRel                      37      // int8_t
#define LOG_fI1StatusLed                        37      // 16 Bits, Bit 15-0
#define LOG_fI2                                 39      // 2 Bits, Bit 7-6
#define     LOG_fI2Mask 0xC0
#define     LOG_fI2Shift 6
#define LOG_fI2Kind                             39      // 2 Bits, Bit 5-4
#define     LOG_fI2KindMask 0x30
#define     LOG_fI2KindShift 4
#define LOG_fI2AsTrigger                        39      // 1 Bit, Bit 3
#define     LOG_fI2AsTriggerMask 0x08
#define     LOG_fI2AsTriggerShift 3
#define LOG_fI2InternalInputType                39      // 1 Bit, Bit 2
#define     LOG_fI2InternalInputTypeMask 0x04
#define     LOG_fI2InternalInputTypeShift 2
#define LOG_fI2Function                         40      // uint8_t
#define LOG_fI2FunctionRel                      40      // int8_t
#define LOG_fI2StatusLed                        40      // 16 Bits, Bit 15-0
#define LOG_fOStairtimeBase                     42      // 2 Bits, Bit 7-6
#define     LOG_fOStairtimeBaseMask 0xC0
#define     LOG_fOStairtimeBaseShift 6
#define LOG_fOStairtimeTime                     42      // 14 Bits, Bit 13-0
#define     LOG_fOStairtimeTimeMask 0x3FFF
#define     LOG_fOStairtimeTimeShift 0
#define LOG_fOBlinkBase                         44      // 2 Bits, Bit 7-6
#define     LOG_fOBlinkBaseMask 0xC0
#define     LOG_fOBlinkBaseShift 6
#define LOG_fOBlinkTime                         44      // 14 Bits, Bit 13-0
#define     LOG_fOBlinkTimeMask 0x3FFF
#define     LOG_fOBlinkTimeShift 0
#define LOG_fODelayOnBase                       46      // 2 Bits, Bit 7-6
#define     LOG_fODelayOnBaseMask 0xC0
#define     LOG_fODelayOnBaseShift 6
#define LOG_fODelayOnTime                       46      // 14 Bits, Bit 13-0
#define     LOG_fODelayOnTimeMask 0x3FFF
#define     LOG_fODelayOnTimeShift 0
#define LOG_fODelayOffBase                      48      // 2 Bits, Bit 7-6
#define     LOG_fODelayOffBaseMask 0xC0
#define     LOG_fODelayOffBaseShift 6
#define LOG_fODelayOffTime                      48      // 14 Bits, Bit 13-0
#define     LOG_fODelayOffTimeMask 0x3FFF
#define     LOG_fODelayOffTimeShift 0
#define LOG_fORepeatOnBase                      50      // 2 Bits, Bit 7-6
#define     LOG_fORepeatOnBaseMask 0xC0
#define     LOG_fORepeatOnBaseShift 6
#define LOG_fORepeatOnTime                      50      // 14 Bits, Bit 13-0
#define     LOG_fORepeatOnTimeMask 0x3FFF
#define     LOG_fORepeatOnTimeShift 0
#define LOG_fORepeatOffBase                     52      // 2 Bits, Bit 7-6
#define     LOG_fORepeatOffBaseMask 0xC0
#define     LOG_fORepeatOffBaseShift 6
#define LOG_fORepeatOffTime                     52      // 14 Bits, Bit 13-0
#define     LOG_fORepeatOffTimeMask 0x3FFF
#define     LOG_fORepeatOffTimeShift 0
#define LOG_fODelay                             54      // 1 Bit, Bit 7
#define     LOG_fODelayMask 0x80
#define     LOG_fODelayShift 7
#define LOG_fODelayOnRepeat                     54      // 2 Bits, Bit 6-5
#define     LOG_fODelayOnRepeatMask 0x60
#define     LOG_fODelayOnRepeatShift 5
#define LOG_fODelayOnReset                      54      // 1 Bit, Bit 4
#define     LOG_fODelayOnResetMask 0x10
#define     LOG_fODelayOnResetShift 4
#define LOG_fODelayOffRepeat                    54      // 2 Bits, Bit 3-2
#define     LOG_fODelayOffRepeatMask 0x0C
#define     LOG_fODelayOffRepeatShift 2
#define LOG_fODelayOffReset                     54      // 1 Bit, Bit 1
#define     LOG_fODelayOffResetMask 0x02
#define     LOG_fODelayOffResetShift 1
#define LOG_fOStair                             54      // 1 Bit, Bit 0
#define     LOG_fOStairMask 0x01
#define     LOG_fOStairShift 0
#define LOG_fORetrigger                         55      // 1 Bit, Bit 7
#define     LOG_fORetriggerMask 0x80
#define     LOG_fORetriggerShift 7
#define LOG_fOStairOff                          55      // 1 Bit, Bit 6
#define     LOG_fOStairOffMask 0x40
#define     LOG_fOStairOffShift 6
#define LOG_fORepeat                            55      // 1 Bit, Bit 5
#define     LOG_fORepeatMask 0x20
#define     LOG_fORepeatShift 5
#define LOG_fOOutputFilter                      55      // 2 Bits, Bit 4-3
#define     LOG_fOOutputFilterMask 0x18
#define     LOG_fOOutputFilterShift 3
#define LOG_fOSendOnChange                      55      // 1 Bit, Bit 2
#define     LOG_fOSendOnChangeMask 0x04
#define     LOG_fOSendOnChangeShift 2
#define LOG_fOLockEnabled                       55      // 1 Bit, Bit 1
#define     LOG_fOLockEnabledMask 0x02
#define     LOG_fOLockEnabledShift 1
#define LOG_fODpt                               56      // 8 Bits, Bit 7-0
#define LOG_fOLockTriggerLock                   57      // 2 Bits, Bit 7-6
#define     LOG_fOLockTriggerLockMask 0xC0
#define     LOG_fOLockTriggerLockShift 6
#define LOG_fOLockTriggerUnlock                 57      // 2 Bits, Bit 5-4
#define     LOG_fOLockTriggerUnlockMask 0x30
#define     LOG_fOLockTriggerUnlockShift 4
#define LOG_fOLockResetQueue                    57      // 2 Bits, Bit 3-2
#define     LOG_fOLockResetQueueMask 0x0C
#define     LOG_fOLockResetQueueShift 2
#define LOG_fOLockKind                          57      // 2 Bits, Bit 1-0
#define     LOG_fOLockKindMask 0x03
#define     LOG_fOLockKindShift 0
#define LOG_fOLockFunction                      58      // uint8_t
#define LOG_fOLockFunctionRel                   58      // int8_t
#define LOG_fOOnAll                             59      // 8 Bits, Bit 7-0
#define LOG_fOOnDpt1                            60      // 8 Bits, Bit 7-0
#define LOG_fOOnDpt2                            60      // 8 Bits, Bit 7-0
#define LOG_fOOnDpt3Dir                         60      // 5 Bits, Bit 7-3
#define     LOG_fOOnDpt3DirMask 0xF8
#define     LOG_fOOnDpt3DirShift 3
#define LOG_fOOnDpt3Dim                         60      // 3 Bits, Bit 2-0
#define     LOG_fOOnDpt3DimMask 0x07
#define     LOG_fOOnDpt3DimShift 0
#define LOG_fOOnDpt5                            60      // uint8_t
#define LOG_fOOnDpt5001                         60      // uint8_t
#define LOG_fOOnDpt6                            60      // int8_t
#define LOG_fOOnDpt7                            60      // uint16_t
#define LOG_fOOnDpt8                            60      // int16_t
#define LOG_fOOnDpt9                            60      // float (4 Byte)
#define LOG_fOOnDpt12                           60      // uint32_t
#define LOG_fOOnDpt13                           60      // int32_t
#define LOG_fOOnDpt14                           60      // float (4 Byte)
#define LOG_fOOnDpt16                           60      // char*, 14 Byte
#define     LOG_fOOnDpt16Length 14
#define LOG_fOOnDpt17                           60      // 8 Bits, Bit 7-0
#define LOG_fOOnRGB                             60      // 24 Bits, Bit 31-8
#define     LOG_fOOnRGBMask 0xFFFFFF00
#define     LOG_fOOnRGBShift 8
#define LOG_fOOnLedProvider                     64      // 3 Bits, Bit 2-0
#define     LOG_fOOnLedProviderMask 0x07
#define     LOG_fOOnLedProviderShift 0
#define LOG_fOOnLedEffect                       65      // 3 Bits, Bit 2-0
#define     LOG_fOOnLedEffectMask 0x07
#define     LOG_fOOnLedEffectShift 0
#define LOG_fOOnLedDuration                     66      // uint16_t
#define LOG_fOOnPAArea                          60      // 4 Bits, Bit 7-4
#define     LOG_fOOnPAAreaMask 0xF0
#define     LOG_fOOnPAAreaShift 4
#define LOG_fOOnPALine                          60      // 4 Bits, Bit 3-0
#define     LOG_fOOnPALineMask 0x0F
#define     LOG_fOOnPALineShift 0
#define LOG_fOOnPADevice                        61      // uint8_t
#define LOG_fOOnFunction                        60      // 8 Bits, Bit 7-0
#define LOG_fOOnKOKind                          65      // 2 Bits, Bit 7-6
#define     LOG_fOOnKOKindMask 0xC0
#define     LOG_fOOnKOKindShift 6
#define LOG_fOOnKONumber                        60      // uint16_t
#define LOG_fOOnKONumberRel                     60      // int16_t
#define LOG_fOOnKODpt                           62      // 8 Bits, Bit 7-0
#define LOG_fOOnKOSend                          65      // 2 Bits, Bit 5-4
#define     LOG_fOOnKOSendMask 0x30
#define     LOG_fOOnKOSendShift 4
#define LOG_fOOnKOSendNumber                    66      // uint16_t
#define LOG_fOOnKOSendNumberRel                 66      // int16_t
#define LOG_fOOffAll                            74      // 8 Bits, Bit 7-0
#define LOG_fOOffDpt1                           75      // 8 Bits, Bit 7-0
#define LOG_fOOffDpt2                           75      // 8 Bits, Bit 7-0
#define LOG_fOOffDpt3Dir                        75      // 5 Bits, Bit 7-3
#define     LOG_fOOffDpt3DirMask 0xF8
#define     LOG_fOOffDpt3DirShift 3
#define LOG_fOOffDpt3Dim                        75      // 3 Bits, Bit 2-0
#define     LOG_fOOffDpt3DimMask 0x07
#define     LOG_fOOffDpt3DimShift 0
#define LOG_fOOffDpt5                           75      // uint8_t
#define LOG_fOOffDpt5001                        75      // uint8_t
#define LOG_fOOffDpt6                           75      // int8_t
#define LOG_fOOffDpt7                           75      // uint16_t
#define LOG_fOOffDpt8                           75      // int16_t
#define LOG_fOOffDpt9                           75      // float (4 Byte)
#define LOG_fOOffDpt12                          75      // uint32_t
#define LOG_fOOffDpt13                          75      // int32_t
#define LOG_fOOffDpt14                          75      // float (4 Byte)
#define LOG_fOOffDpt16                          75      // char*, 14 Byte
#define     LOG_fOOffDpt16Length 14
#define LOG_fOOffDpt17                          75      // 8 Bits, Bit 7-0
#define LOG_fOOffRGB                            75      // 24 Bits, Bit 31-8
#define     LOG_fOOffRGBMask 0xFFFFFF00
#define     LOG_fOOffRGBShift 8
#define LOG_fOOffLedProvider                    79      // 3 Bits, Bit 2-0
#define     LOG_fOOffLedProviderMask 0x07
#define     LOG_fOOffLedProviderShift 0
#define LOG_fOOffLedEffect                      80      // 3 Bits, Bit 2-0
#define     LOG_fOOffLedEffectMask 0x07
#define     LOG_fOOffLedEffectShift 0
#define LOG_fOOffLedDuration                    81      // uint16_t
#define LOG_fOOffPAArea                         75      // 4 Bits, Bit 7-4
#define     LOG_fOOffPAAreaMask 0xF0
#define     LOG_fOOffPAAreaShift 4
#define LOG_fOOffPALine                         75      // 4 Bits, Bit 3-0
#define     LOG_fOOffPALineMask 0x0F
#define     LOG_fOOffPALineShift 0
#define LOG_fOOffPADevice                       76      // uint8_t
#define LOG_fOOffFunction                       75      // 8 Bits, Bit 7-0
#define LOG_fOOffKOKind                         80      // 2 Bits, Bit 7-6
#define     LOG_fOOffKOKindMask 0xC0
#define     LOG_fOOffKOKindShift 6
#define LOG_fOOffKONumber                       75      // uint16_t
#define LOG_fOOffKONumberRel                    75      // int16_t
#define LOG_fOOffKODpt                          77      // 8 Bits, Bit 7-0
#define LOG_fOOffKOSend                         80      // 2 Bits, Bit 5-4
#define     LOG_fOOffKOSendMask 0x30
#define     LOG_fOOffKOSendShift 4
#define LOG_fOOffKOSendNumber                   81      // uint16_t
#define LOG_fOOffKOSendNumberRel                81      // int16_t

// Zeit bis der Kanal nach einem Neustart aktiv wird
#define ParamLOG_fChannelDelayBase                   ((knx.paramByte(LOG_ParamCalcIndex(LOG_fChannelDelayBase)) & LOG_fChannelDelayBaseMask) >> LOG_fChannelDelayBaseShift)
// Zeit bis der Kanal nach einem Neustart aktiv wird
#define ParamLOG_fChannelDelayTime                   (knx.paramWord(LOG_ParamCalcIndex(LOG_fChannelDelayTime)) & LOG_fChannelDelayTimeMask)
// Zeit bis der Kanal nach einem Neustart aktiv wird (in Millisekunden)
#define ParamLOG_fChannelDelayTimeMS                 (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fChannelDelayTime))))
// Logik-Operation
#define ParamLOG_fLogic                              (PT_Logic)(knx.paramByte(LOG_ParamCalcIndex(LOG_fLogic)))
// Logik auswerten
#define ParamLOG_fCalculate                          (PT_Calculate)(knx.paramByte(LOG_ParamCalcIndex(LOG_fCalculate)) & LOG_fCalculateMask)
// Kanal deaktivieren (zu Testzwecken)
#define ParamLOG_fDisable                            ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fDisable)) & LOG_fDisableMask))
// Tor geht sofort wieder zu
#define ParamLOG_fTGate                              ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTGate)) & LOG_fTGateMask))
// Wert EIN intern weiterleiten
#define ParamLOG_fOInternalOn                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOInternalOn)) & LOG_fOInternalOnMask))
// Wert AUS intern weiterleiten
#define ParamLOG_fOInternalOff                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOInternalOff)) & LOG_fOInternalOffMask))
// Logik sendet ihren Wert weiter
#define ParamLOG_fTrigger                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fTrigger)))
//           Eingang 1
#define ParamLOG_fTriggerE1                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerE1)) & LOG_fTriggerE1Mask))
//           Eingang 2
#define ParamLOG_fTriggerE2                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerE2)) & LOG_fTriggerE2Mask))
//           Interner Eingang 3
#define ParamLOG_fTriggerI1                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerI1)) & LOG_fTriggerI1Mask))
//           Interner Eingang 4
#define ParamLOG_fTriggerI2                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerI2)) & LOG_fTriggerI2Mask))
// Logik sendet ihren Wert weiter
#define ParamLOG_fTriggerTime                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerTime)))
// Beim schließen vom Tor wird
#define ParamLOG_fTriggerGateClose                   (PT_GateTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerGateClose)) & LOG_fTriggerGateCloseMask) >> LOG_fTriggerGateCloseShift)
// Beim öffnen vom Tor wird
#define ParamLOG_fTriggerGateOpen                    (PT_GateTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTriggerGateOpen)) & LOG_fTriggerGateOpenMask) >> LOG_fTriggerGateOpenShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertInt                       (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertInt)) & LOG_fE1ConvertIntMask) >> LOG_fE1ConvertIntShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1Convert                          (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Convert)) & LOG_fE1ConvertMask) >> LOG_fE1ConvertShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertFloat                     (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertFloat)) & LOG_fE1ConvertFloatMask) >> LOG_fE1ConvertFloatShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertSpecial                   (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertSpecial)) & LOG_fE1ConvertSpecialMask) >> LOG_fE1ConvertSpecialShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE1ConvertBool                      (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1ConvertBool)) & LOG_fE1ConvertBoolMask) >> LOG_fE1ConvertBoolShift)
// Eingang 1
#define ParamLOG_fE1                                 (PT_InputEnable)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1)) & LOG_fE1Mask)
// DPT für Eingang
#define ParamLOG_fE1Dpt                              (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Dpt)))
// Eingang wird gelesen alle
#define ParamLOG_fE1RepeatBase                       ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1RepeatBase)) & LOG_fE1RepeatBaseMask) >> LOG_fE1RepeatBaseShift)
// Eingang wird gelesen alle
#define ParamLOG_fE1RepeatTime                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1RepeatTime)) & LOG_fE1RepeatTimeMask)
// Eingang wird gelesen alle (in Millisekunden)
#define ParamLOG_fE1RepeatTimeMS                     (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fE1RepeatTime))))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE1OtherKO                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1OtherKO)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE1OtherKORel                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1OtherKORel)))
// Falls Vorbelegung aus dem Speicher nicht möglich oder nicht gewünscht, dann vorbelegen mit
#define ParamLOG_fE1Default                          (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Default)) & LOG_fE1DefaultMask)
// Eingang vorbelegen mit
#define ParamLOG_fE1DefaultExt                       (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1DefaultExt)) & LOG_fE1DefaultExtMask)
// Eingangswert speichern und beim nächsten Neustart als Vorbelegung nutzen?
#define ParamLOG_fE1DefaultEEPROM                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1DefaultEEPROM)) & LOG_fE1DefaultEEPROMMask))
// Nur so lange zyklisch lesen, bis erstes Telegramm eingeht
#define ParamLOG_fE1DefaultRepeat                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1DefaultRepeat)) & LOG_fE1DefaultRepeatMask))
// Kommunikationsobjekt für Eingang
#define ParamLOG_fE1UseOtherKO                       (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1UseOtherKO)) & LOG_fE1UseOtherKOMask) >> LOG_fE1UseOtherKOShift)
// Von-Wert
#define ParamLOG_fE1LowDelta                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDelta)))
// Bis-Wert
#define ParamLOG_fE1HighDelta                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDelta)))
// Von-Wert
#define ParamLOG_fE1LowDeltaFloat                    (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDeltaFloat), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDeltaFloat                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDeltaFloat), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE1LowDeltaDouble                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDeltaDouble), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDeltaDouble                  (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDeltaDouble), Float_Enc_IEEE754Single))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low0Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Valid)) & LOG_fE1Low0ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low1Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Valid)) & LOG_fE1Low1ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low2Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Valid)) & LOG_fE1Low2ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low3Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Valid)) & LOG_fE1Low3ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low4Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Valid)) & LOG_fE1Low4ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low5Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Valid)) & LOG_fE1Low5ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE1Low6Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Valid)) & LOG_fE1Low6ValidMask))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE1Low0Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low1Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low2Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low3Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt2)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt2Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt2Fix)))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE1Low0Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt3Dir)) & LOG_fE1Low0Dpt3DirMask) >> LOG_fE1Low0Dpt3DirShift)
// 
#define ParamLOG_fE1Low0Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt3Dim)) & LOG_fE1Low0Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low1Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt3Dir)) & LOG_fE1Low1Dpt3DirMask) >> LOG_fE1Low1Dpt3DirShift)
// 
#define ParamLOG_fE1Low1Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt3Dim)) & LOG_fE1Low1Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low2Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt3Dir)) & LOG_fE1Low2Dpt3DirMask) >> LOG_fE1Low2Dpt3DirShift)
// 
#define ParamLOG_fE1Low2Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt3Dim)) & LOG_fE1Low2Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE1Low3Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt3Dir)) & LOG_fE1Low3Dpt3DirMask) >> LOG_fE1Low3Dpt3DirShift)
// 
#define ParamLOG_fE1Low3Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt3Dim)) & LOG_fE1Low3Dpt3DimMask)
// Eingang ist konstant
#define ParamLOG_fE1LowDpt3FixDir                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt3FixDir)) & LOG_fE1LowDpt3FixDirMask) >> LOG_fE1LowDpt3FixDirShift)
// 
#define ParamLOG_fE1LowDpt3FixDim                    (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt3FixDim)) & LOG_fE1LowDpt3FixDimMask)
// Von-Wert
#define ParamLOG_fE1LowDpt5                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5)))
// Bis-Wert
#define ParamLOG_fE1HighDpt5                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1HighDpt5)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low3Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low4Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low5Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE1Low6Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt5In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt5Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt5001                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5001)))
// Bis-Wert
#define ParamLOG_fE1HighDpt5001                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1HighDpt5001)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low3Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low4Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low5Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE1Low6Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt5xIn)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt5xFix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt5xFix)))
// Von-Wert
#define ParamLOG_fE1LowDpt6                          ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt6)))
// Bis-Wert
#define ParamLOG_fE1HighDpt6                         ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1HighDpt6)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low3Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low4Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low5Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE1Low6Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt6In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt6Fix                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt6Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt7                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt7)))
// Bis-Wert
#define ParamLOG_fE1HighDpt7                         (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1HighDpt7)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low0Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low1Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low2Dpt7In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt7Fix                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt7Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt8                          ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt8)))
// Bis-Wert
#define ParamLOG_fE1HighDpt8                         ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1HighDpt8)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE1Low0Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low0Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE1Low1Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low1Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE1Low2Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1Low2Dpt8In)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt8Fix                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE1LowDpt8Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt9                          (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt9), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDpt9                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDpt9), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt9Fix                       (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt9Fix), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE1LowDpt12                         (knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt12)))
// Bis-Wert
#define ParamLOG_fE1HighDpt12                        (knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDpt12)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt12Fix                      (knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt12Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt13                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt13)))
// Bis-Wert
#define ParamLOG_fE1HighDpt13                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDpt13)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt13Fix                      ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDpt13Fix)))
// Von-Wert
#define ParamLOG_fE1LowDpt14                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt14), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE1HighDpt14                        (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1HighDpt14), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt14Fix                      (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE1LowDpt14Fix), Float_Enc_IEEE754Single))
// Eingang ist EIN bei Szene
#define ParamLOG_fE1Low0Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low0Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low1Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low1Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low2Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low2Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low3Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low3Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low4Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low4Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low5Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low5Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low6Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low6Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE1Low7Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1Low7Dpt17)))
// Eingang ist konstant
#define ParamLOG_fE1LowDpt17Fix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE1LowDpt17Fix)))
// Von-Wert
#define ParamLOG_fE1LowDptRGB                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDptRGB)))
// Bis-Wert
#define ParamLOG_fE1HighDptRGB                       ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1HighDptRGB)))
// Eingang ist konstant
#define ParamLOG_fE1LowDptRGBFix                     ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE1LowDptRGBFix)))
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertInt                       (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertInt)) & LOG_fE2ConvertIntMask) >> LOG_fE2ConvertIntShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2Convert                          (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Convert)) & LOG_fE2ConvertMask) >> LOG_fE2ConvertShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertFloat                     (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertFloat)) & LOG_fE2ConvertFloatMask) >> LOG_fE2ConvertFloatShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertSpecial                   (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertSpecial)) & LOG_fE2ConvertSpecialMask) >> LOG_fE2ConvertSpecialShift)
// Wert für Eingang wird ermittelt durch
#define ParamLOG_fE2ConvertBool                      (PT_InputConv)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2ConvertBool)) & LOG_fE2ConvertBoolMask) >> LOG_fE2ConvertBoolShift)
// Eingang 2
#define ParamLOG_fE2                                 (PT_InputEnable)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2)) & LOG_fE2Mask)
// DPT für Eingang
#define ParamLOG_fE2Dpt                              (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Dpt)))
// Eingang wird gelesen alle
#define ParamLOG_fE2RepeatBase                       ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2RepeatBase)) & LOG_fE2RepeatBaseMask) >> LOG_fE2RepeatBaseShift)
// Eingang wird gelesen alle
#define ParamLOG_fE2RepeatTime                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2RepeatTime)) & LOG_fE2RepeatTimeMask)
// Eingang wird gelesen alle (in Millisekunden)
#define ParamLOG_fE2RepeatTimeMS                     (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fE2RepeatTime))))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE2OtherKO                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2OtherKO)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fE2OtherKORel                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2OtherKORel)))
// Falls Vorbelegung aus dem Speicher nicht möglich oder nicht gewünscht, dann vorbelegen mit
#define ParamLOG_fE2Default                          (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Default)) & LOG_fE2DefaultMask)
// Eingang vorbelegen mit
#define ParamLOG_fE2DefaultExt                       (PT_InputDefault)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2DefaultExt)) & LOG_fE2DefaultExtMask)
// Eingangswert speichern und beim nächsten Neustart als Vorbelegung nutzen?
#define ParamLOG_fE2DefaultEEPROM                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2DefaultEEPROM)) & LOG_fE2DefaultEEPROMMask))
// Nur so lange zyklisch lesen, bis erstes Telegramm eingeht
#define ParamLOG_fE2DefaultRepeat                    ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2DefaultRepeat)) & LOG_fE2DefaultRepeatMask))
// Kommunikationsobjekt für Eingang
#define ParamLOG_fE2UseOtherKO                       (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2UseOtherKO)) & LOG_fE2UseOtherKOMask) >> LOG_fE2UseOtherKOShift)
// Von-Wert
#define ParamLOG_fE2LowDelta                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDelta)))
// Bis-Wert
#define ParamLOG_fE2HighDelta                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDelta)))
// Von-Wert
#define ParamLOG_fE2LowDeltaFloat                    (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDeltaFloat), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDeltaFloat                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDeltaFloat), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE2LowDeltaDouble                   (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDeltaDouble), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDeltaDouble                  (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDeltaDouble), Float_Enc_IEEE754Single))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low0Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Valid)) & LOG_fE2Low0ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low1Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Valid)) & LOG_fE2Low1ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low2Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Valid)) & LOG_fE2Low2ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low3Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Valid)) & LOG_fE2Low3ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low4Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Valid)) & LOG_fE2Low4ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low5Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Valid)) & LOG_fE2Low5ValidMask))
// Nächste Zeile auswerten?
#define ParamLOG_fE2Low6Valid                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Valid)) & LOG_fE2Low6ValidMask))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE2Low0Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low1Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low2Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt2)))
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low3Dpt2                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt2)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt2Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt2Fix)))
// Eingang ist EIN, wenn Wert gleich
#define ParamLOG_fE2Low0Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt3Dir)) & LOG_fE2Low0Dpt3DirMask) >> LOG_fE2Low0Dpt3DirShift)
// 
#define ParamLOG_fE2Low0Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt3Dim)) & LOG_fE2Low0Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low1Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt3Dir)) & LOG_fE2Low1Dpt3DirMask) >> LOG_fE2Low1Dpt3DirShift)
// 
#define ParamLOG_fE2Low1Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt3Dim)) & LOG_fE2Low1Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low2Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt3Dir)) & LOG_fE2Low2Dpt3DirMask) >> LOG_fE2Low2Dpt3DirShift)
// 
#define ParamLOG_fE2Low2Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt3Dim)) & LOG_fE2Low2Dpt3DimMask)
// ... oder wenn Wert gleich 
#define ParamLOG_fE2Low3Dpt3Dir                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt3Dir)) & LOG_fE2Low3Dpt3DirMask) >> LOG_fE2Low3Dpt3DirShift)
// 
#define ParamLOG_fE2Low3Dpt3Dim                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt3Dim)) & LOG_fE2Low3Dpt3DimMask)
// Eingang ist konstant
#define ParamLOG_fE2LowDpt3FixDir                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt3FixDir)) & LOG_fE2LowDpt3FixDirMask) >> LOG_fE2LowDpt3FixDirShift)
// 
#define ParamLOG_fE2LowDpt3FixDim                    (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt3FixDim)) & LOG_fE2LowDpt3FixDimMask)
// Von-Wert
#define ParamLOG_fE2LowDpt5                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5)))
// Bis-Wert
#define ParamLOG_fE2HighDpt5                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2HighDpt5)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low3Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low4Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low5Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt5In)))
// ... oder bei Wert
#define ParamLOG_fE2Low6Dpt5In                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt5In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt5Fix                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt5001                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5001)))
// Bis-Wert
#define ParamLOG_fE2HighDpt5001                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2HighDpt5001)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low3Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low4Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low5Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt5xIn)))
// ... oder bei Wert
#define ParamLOG_fE2Low6Dpt5xIn                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt5xIn)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt5xFix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt5xFix)))
// Von-Wert
#define ParamLOG_fE2LowDpt6                          ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt6)))
// Bis-Wert
#define ParamLOG_fE2HighDpt6                         ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2HighDpt6)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low3Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low4Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low5Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt6In)))
// ... oder bei Wert
#define ParamLOG_fE2Low6Dpt6In                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt6In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt6Fix                       ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt6Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt7                          (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt7)))
// Bis-Wert
#define ParamLOG_fE2HighDpt7                         (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2HighDpt7)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low0Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low1Dpt7In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt7In                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low2Dpt7In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt7Fix                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt7Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt8                          ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt8)))
// Bis-Wert
#define ParamLOG_fE2HighDpt8                         ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2HighDpt8)))
// Eingang ist EIN bei Wert
#define ParamLOG_fE2Low0Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low0Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE2Low1Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low1Dpt8In)))
// ... oder bei Wert
#define ParamLOG_fE2Low2Dpt8In                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2Low2Dpt8In)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt8Fix                       ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fE2LowDpt8Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt9                          (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt9), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDpt9                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDpt9), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt9Fix                       (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt9Fix), Float_Enc_IEEE754Single))
// Von-Wert
#define ParamLOG_fE2LowDpt12                         (knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt12)))
// Bis-Wert
#define ParamLOG_fE2HighDpt12                        (knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDpt12)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt12Fix                      (knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt12Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt13                         ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt13)))
// Bis-Wert
#define ParamLOG_fE2HighDpt13                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDpt13)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt13Fix                      ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDpt13Fix)))
// Von-Wert
#define ParamLOG_fE2LowDpt14                         (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt14), Float_Enc_IEEE754Single))
// Bis-Wert
#define ParamLOG_fE2HighDpt14                        (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2HighDpt14), Float_Enc_IEEE754Single))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt14Fix                      (knx.paramFloat(LOG_ParamCalcIndex(LOG_fE2LowDpt14Fix), Float_Enc_IEEE754Single))
// Eingang ist EIN bei Szene
#define ParamLOG_fE2Low0Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low0Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low1Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low1Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low2Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low2Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low3Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low3Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low4Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low4Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low5Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low5Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low6Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low6Dpt17)))
// ... oder bei Szene
#define ParamLOG_fE2Low7Dpt17                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2Low7Dpt17)))
// Eingang ist konstant
#define ParamLOG_fE2LowDpt17Fix                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fE2LowDpt17Fix)))
// Von-Wert
#define ParamLOG_fE2LowDptRGB                        ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDptRGB)))
// Bis-Wert
#define ParamLOG_fE2HighDptRGB                       ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2HighDptRGB)))
// Eingang ist konstant
#define ParamLOG_fE2LowDptRGBFix                     ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fE2LowDptRGBFix)))
// Zeitbezug
#define ParamLOG_fTd1DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1DuskDawn)) & LOG_fTd1DuskDawnMask) >> LOG_fTd1DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd2DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2DuskDawn)) & LOG_fTd2DuskDawnMask)
// Zeitbezug
#define ParamLOG_fTd3DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3DuskDawn)) & LOG_fTd3DuskDawnMask) >> LOG_fTd3DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd4DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4DuskDawn)) & LOG_fTd4DuskDawnMask)
// Zeitbezug
#define ParamLOG_fTd5DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5DuskDawn)) & LOG_fTd5DuskDawnMask) >> LOG_fTd5DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd6DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6DuskDawn)) & LOG_fTd6DuskDawnMask)
// Zeitbezug
#define ParamLOG_fTd7DuskDawn                        (PT_DuskDawn)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7DuskDawn)) & LOG_fTd7DuskDawnMask) >> LOG_fTd7DuskDawnShift)
// Zeitbezug
#define ParamLOG_fTd8DuskDawn                        (PT_DuskDawn)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8DuskDawn)) & LOG_fTd8DuskDawnMask)
// Typ der Zeitschaltuhr
#define ParamLOG_fTYearDay                           (PT_YearDay)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTYearDay)) & LOG_fTYearDayMask) >> LOG_fTYearDayShift)
// Feiertagsbehandlung
#define ParamLOG_fTHoliday                           (PT_Holiday)((knx.paramByte(LOG_ParamCalcIndex(LOG_fTHoliday)) & LOG_fTHolidayMask) >> LOG_fTHolidayShift)
// Bei Neustart letzte Schaltzeit nachholen
#define ParamLOG_fTRestoreState                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTRestoreState)) & LOG_fTRestoreStateMask) >> LOG_fTRestoreStateShift)
// Urlaubsbehandlung
#define ParamLOG_fTVacation                          (PT_Vacation)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTVacation)) & LOG_fTVacationMask)
// Zahlenwert
#define ParamLOG_fTd1ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1ValueNum)))
// Zahlenwert
#define ParamLOG_fTd2ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2ValueNum)))
// Zahlenwert
#define ParamLOG_fTd3ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3ValueNum)))
// Zahlenwert
#define ParamLOG_fTd4ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4ValueNum)))
// Zahlenwert
#define ParamLOG_fTd5ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5ValueNum)))
// Zahlenwert
#define ParamLOG_fTd6ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6ValueNum)))
// Zahlenwert
#define ParamLOG_fTd7ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7ValueNum)))
// Zahlenwert
#define ParamLOG_fTd8ValueNum                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8ValueNum)))
// Schaltwert
#define ParamLOG_fTd1Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1Value)) & LOG_fTd1ValueMask))
// Grad
#define ParamLOG_fTd1Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1Degree)) & LOG_fTd1DegreeMask) >> LOG_fTd1DegreeShift)
// Stunde
#define ParamLOG_fTd1HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1HourAbs)) & LOG_fTd1HourAbsMask) >> LOG_fTd1HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd1HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1HourRel)) & LOG_fTd1HourRelMask) >> LOG_fTd1HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd1HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1HourRelShort)) & LOG_fTd1HourRelShortMask) >> LOG_fTd1HourRelShortShift)
// Minute
#define ParamLOG_fTd1MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1MinuteAbs)))
// Minute
#define ParamLOG_fTd1MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1MinuteRel)))
// Wochentag
#define ParamLOG_fTd1Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd1Weekday)) & LOG_fTd1WeekdayMask)
// Schaltwert
#define ParamLOG_fTd2Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2Value)) & LOG_fTd2ValueMask))
// Grad
#define ParamLOG_fTd2Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2Degree)) & LOG_fTd2DegreeMask) >> LOG_fTd2DegreeShift)
// Stunde
#define ParamLOG_fTd2HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2HourAbs)) & LOG_fTd2HourAbsMask) >> LOG_fTd2HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd2HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2HourRel)) & LOG_fTd2HourRelMask) >> LOG_fTd2HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd2HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2HourRelShort)) & LOG_fTd2HourRelShortMask) >> LOG_fTd2HourRelShortShift)
// Minute
#define ParamLOG_fTd2MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2MinuteAbs)))
// Minute
#define ParamLOG_fTd2MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2MinuteRel)))
// Wochentag
#define ParamLOG_fTd2Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd2Weekday)) & LOG_fTd2WeekdayMask)
// Schaltwert
#define ParamLOG_fTd3Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3Value)) & LOG_fTd3ValueMask))
// Grad
#define ParamLOG_fTd3Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3Degree)) & LOG_fTd3DegreeMask) >> LOG_fTd3DegreeShift)
// Stunde
#define ParamLOG_fTd3HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3HourAbs)) & LOG_fTd3HourAbsMask) >> LOG_fTd3HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd3HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3HourRel)) & LOG_fTd3HourRelMask) >> LOG_fTd3HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd3HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3HourRelShort)) & LOG_fTd3HourRelShortMask) >> LOG_fTd3HourRelShortShift)
// Minute
#define ParamLOG_fTd3MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3MinuteAbs)))
// Minute
#define ParamLOG_fTd3MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3MinuteRel)))
// Wochentag
#define ParamLOG_fTd3Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd3Weekday)) & LOG_fTd3WeekdayMask)
// Schaltwert
#define ParamLOG_fTd4Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4Value)) & LOG_fTd4ValueMask))
// Grad
#define ParamLOG_fTd4Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4Degree)) & LOG_fTd4DegreeMask) >> LOG_fTd4DegreeShift)
// Stunde
#define ParamLOG_fTd4HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4HourAbs)) & LOG_fTd4HourAbsMask) >> LOG_fTd4HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd4HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4HourRel)) & LOG_fTd4HourRelMask) >> LOG_fTd4HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd4HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4HourRelShort)) & LOG_fTd4HourRelShortMask) >> LOG_fTd4HourRelShortShift)
// Minute
#define ParamLOG_fTd4MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4MinuteAbs)))
// Minute
#define ParamLOG_fTd4MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4MinuteRel)))
// Wochentag
#define ParamLOG_fTd4Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd4Weekday)) & LOG_fTd4WeekdayMask)
// Schaltwert
#define ParamLOG_fTd5Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5Value)) & LOG_fTd5ValueMask))
// Grad
#define ParamLOG_fTd5Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5Degree)) & LOG_fTd5DegreeMask) >> LOG_fTd5DegreeShift)
// Stunde
#define ParamLOG_fTd5HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5HourAbs)) & LOG_fTd5HourAbsMask) >> LOG_fTd5HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd5HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5HourRel)) & LOG_fTd5HourRelMask) >> LOG_fTd5HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd5HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5HourRelShort)) & LOG_fTd5HourRelShortMask) >> LOG_fTd5HourRelShortShift)
// Minute
#define ParamLOG_fTd5MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5MinuteAbs)))
// Minute
#define ParamLOG_fTd5MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5MinuteRel)))
// Wochentag
#define ParamLOG_fTd5Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd5Weekday)) & LOG_fTd5WeekdayMask)
// Schaltwert
#define ParamLOG_fTd6Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6Value)) & LOG_fTd6ValueMask))
// Grad
#define ParamLOG_fTd6Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6Degree)) & LOG_fTd6DegreeMask) >> LOG_fTd6DegreeShift)
// Stunde
#define ParamLOG_fTd6HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6HourAbs)) & LOG_fTd6HourAbsMask) >> LOG_fTd6HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd6HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6HourRel)) & LOG_fTd6HourRelMask) >> LOG_fTd6HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd6HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6HourRelShort)) & LOG_fTd6HourRelShortMask) >> LOG_fTd6HourRelShortShift)
// Minute
#define ParamLOG_fTd6MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6MinuteAbs)))
// Minute
#define ParamLOG_fTd6MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6MinuteRel)))
// Wochentag
#define ParamLOG_fTd6Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd6Weekday)) & LOG_fTd6WeekdayMask)
// Schaltwert
#define ParamLOG_fTd7Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7Value)) & LOG_fTd7ValueMask))
// Grad
#define ParamLOG_fTd7Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7Degree)) & LOG_fTd7DegreeMask) >> LOG_fTd7DegreeShift)
// Stunde
#define ParamLOG_fTd7HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7HourAbs)) & LOG_fTd7HourAbsMask) >> LOG_fTd7HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd7HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7HourRel)) & LOG_fTd7HourRelMask) >> LOG_fTd7HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd7HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7HourRelShort)) & LOG_fTd7HourRelShortMask) >> LOG_fTd7HourRelShortShift)
// Minute
#define ParamLOG_fTd7MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7MinuteAbs)))
// Minute
#define ParamLOG_fTd7MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7MinuteRel)))
// Wochentag
#define ParamLOG_fTd7Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd7Weekday)) & LOG_fTd7WeekdayMask)
// Schaltwert
#define ParamLOG_fTd8Value                           ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8Value)) & LOG_fTd8ValueMask))
// Grad
#define ParamLOG_fTd8Degree                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8Degree)) & LOG_fTd8DegreeMask) >> LOG_fTd8DegreeShift)
// Stunde
#define ParamLOG_fTd8HourAbs                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8HourAbs)) & LOG_fTd8HourAbsMask) >> LOG_fTd8HourAbsShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd8HourRel                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8HourRel)) & LOG_fTd8HourRelMask) >> LOG_fTd8HourRelShift)
// Sonnen auf-/untergang
#define ParamLOG_fTd8HourRelShort                    ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8HourRelShort)) & LOG_fTd8HourRelShortMask) >> LOG_fTd8HourRelShortShift)
// Minute
#define ParamLOG_fTd8MinuteAbs                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8MinuteAbs)))
// Minute
#define ParamLOG_fTd8MinuteRel                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8MinuteRel)))
// Wochentag
#define ParamLOG_fTd8Weekday                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fTd8Weekday)) & LOG_fTd8WeekdayMask)
// Mo
#define ParamLOG_fTy1Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday1)) & LOG_fTy1Weekday1Mask))
// Di
#define ParamLOG_fTy1Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday2)) & LOG_fTy1Weekday2Mask))
// Mi
#define ParamLOG_fTy1Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday3)) & LOG_fTy1Weekday3Mask))
// Do
#define ParamLOG_fTy1Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday4)) & LOG_fTy1Weekday4Mask))
// Fr
#define ParamLOG_fTy1Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday5)) & LOG_fTy1Weekday5Mask))
// Sa
#define ParamLOG_fTy1Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday6)) & LOG_fTy1Weekday6Mask))
// So
#define ParamLOG_fTy1Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Weekday7)) & LOG_fTy1Weekday7Mask))
// Tag
#define ParamLOG_fTy1Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Day)) & LOG_fTy1DayMask) >> LOG_fTy1DayShift)
// Wochentag
#define ParamLOG_fTy1IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1IsWeekday)) & LOG_fTy1IsWeekdayMask))
// Monat
#define ParamLOG_fTy1Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy1Month)) & LOG_fTy1MonthMask) >> LOG_fTy1MonthShift)
// Mo
#define ParamLOG_fTy2Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday1)) & LOG_fTy2Weekday1Mask))
// Di
#define ParamLOG_fTy2Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday2)) & LOG_fTy2Weekday2Mask))
// Mi
#define ParamLOG_fTy2Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday3)) & LOG_fTy2Weekday3Mask))
// Do
#define ParamLOG_fTy2Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday4)) & LOG_fTy2Weekday4Mask))
// Fr
#define ParamLOG_fTy2Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday5)) & LOG_fTy2Weekday5Mask))
// Sa
#define ParamLOG_fTy2Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday6)) & LOG_fTy2Weekday6Mask))
// So
#define ParamLOG_fTy2Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Weekday7)) & LOG_fTy2Weekday7Mask))
// Tag
#define ParamLOG_fTy2Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Day)) & LOG_fTy2DayMask) >> LOG_fTy2DayShift)
// Wochentag
#define ParamLOG_fTy2IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2IsWeekday)) & LOG_fTy2IsWeekdayMask))
// Monat
#define ParamLOG_fTy2Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy2Month)) & LOG_fTy2MonthMask) >> LOG_fTy2MonthShift)
// Mo
#define ParamLOG_fTy3Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday1)) & LOG_fTy3Weekday1Mask))
// Di
#define ParamLOG_fTy3Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday2)) & LOG_fTy3Weekday2Mask))
// Mi
#define ParamLOG_fTy3Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday3)) & LOG_fTy3Weekday3Mask))
// Do
#define ParamLOG_fTy3Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday4)) & LOG_fTy3Weekday4Mask))
// Fr
#define ParamLOG_fTy3Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday5)) & LOG_fTy3Weekday5Mask))
// Sa
#define ParamLOG_fTy3Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday6)) & LOG_fTy3Weekday6Mask))
// So
#define ParamLOG_fTy3Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Weekday7)) & LOG_fTy3Weekday7Mask))
// Tag
#define ParamLOG_fTy3Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Day)) & LOG_fTy3DayMask) >> LOG_fTy3DayShift)
// Wochentag
#define ParamLOG_fTy3IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3IsWeekday)) & LOG_fTy3IsWeekdayMask))
// Monat
#define ParamLOG_fTy3Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy3Month)) & LOG_fTy3MonthMask) >> LOG_fTy3MonthShift)
// Mo
#define ParamLOG_fTy4Weekday1                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday1)) & LOG_fTy4Weekday1Mask))
// Di
#define ParamLOG_fTy4Weekday2                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday2)) & LOG_fTy4Weekday2Mask))
// Mi
#define ParamLOG_fTy4Weekday3                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday3)) & LOG_fTy4Weekday3Mask))
// Do
#define ParamLOG_fTy4Weekday4                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday4)) & LOG_fTy4Weekday4Mask))
// Fr
#define ParamLOG_fTy4Weekday5                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday5)) & LOG_fTy4Weekday5Mask))
// Sa
#define ParamLOG_fTy4Weekday6                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday6)) & LOG_fTy4Weekday6Mask))
// So
#define ParamLOG_fTy4Weekday7                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Weekday7)) & LOG_fTy4Weekday7Mask))
// Tag
#define ParamLOG_fTy4Day                             ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Day)) & LOG_fTy4DayMask) >> LOG_fTy4DayShift)
// Wochentag
#define ParamLOG_fTy4IsWeekday                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4IsWeekday)) & LOG_fTy4IsWeekdayMask))
// Monat
#define ParamLOG_fTy4Month                           ((knx.paramByte(LOG_ParamCalcIndex(LOG_fTy4Month)) & LOG_fTy4MonthMask) >> LOG_fTy4MonthShift)
// Interner Eingang 3
#define ParamLOG_fI1                                 (PT_InputEnable)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI1)) & LOG_fI1Mask) >> LOG_fI1Shift)
// Art der Verknüpfung
#define ParamLOG_fI1Kind                             (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI1Kind)) & LOG_fI1KindMask) >> LOG_fI1KindShift)
// Internen Eingang als Trigger nutzen(ist immer logisch EIN)
#define ParamLOG_fI1AsTrigger                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fI1AsTrigger)) & LOG_fI1AsTriggerMask))
// Interner Eingang wird versorgt vom
#define ParamLOG_fI1InternalInputType                (PT_InternalInputType)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI1InternalInputType)) & LOG_fI1InternalInputTypeMask) >> LOG_fI1InternalInputTypeShift)
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI1Function                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fI1Function)))
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI1FunctionRel                      ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fI1FunctionRel)))
// Statuskanal
#define ParamLOG_fI1StatusLed                        (knx.paramWord(LOG_ParamCalcIndex(LOG_fI1StatusLed)))
// Interner Eingang 4
#define ParamLOG_fI2                                 (PT_InputEnable)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI2)) & LOG_fI2Mask) >> LOG_fI2Shift)
// Art der Verknüpfung
#define ParamLOG_fI2Kind                             (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI2Kind)) & LOG_fI2KindMask) >> LOG_fI2KindShift)
// Internen Eingang als Trigger nutzen(ist immer logisch EIN)
#define ParamLOG_fI2AsTrigger                        ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fI2AsTrigger)) & LOG_fI2AsTriggerMask))
// Interner Eingang wird versorgt vom
#define ParamLOG_fI2InternalInputType                (PT_InternalInputType)((knx.paramByte(LOG_ParamCalcIndex(LOG_fI2InternalInputType)) & LOG_fI2InternalInputTypeMask) >> LOG_fI2InternalInputTypeShift)
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI2Function                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fI2Function)))
// Internen Eingang verbinden mit Kanal Nr.
#define ParamLOG_fI2FunctionRel                      ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fI2FunctionRel)))
// Statuskanal
#define ParamLOG_fI2StatusLed                        (knx.paramWord(LOG_ParamCalcIndex(LOG_fI2StatusLed)))
// Zeit für Treppenlicht
#define ParamLOG_fOStairtimeBase                     ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOStairtimeBase)) & LOG_fOStairtimeBaseMask) >> LOG_fOStairtimeBaseShift)
// Zeit für Treppenlicht
#define ParamLOG_fOStairtimeTime                     (knx.paramWord(LOG_ParamCalcIndex(LOG_fOStairtimeTime)) & LOG_fOStairtimeTimeMask)
// Zeit für Treppenlicht (in Millisekunden)
#define ParamLOG_fOStairtimeTimeMS                   (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fOStairtimeTime))))
// Treppenlicht blinkt im Rhythmus
#define ParamLOG_fOBlinkBase                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOBlinkBase)) & LOG_fOBlinkBaseMask) >> LOG_fOBlinkBaseShift)
// Treppenlicht blinkt im Rhythmus
#define ParamLOG_fOBlinkTime                         (knx.paramWord(LOG_ParamCalcIndex(LOG_fOBlinkTime)) & LOG_fOBlinkTimeMask)
// Treppenlicht blinkt im Rhythmus (in Millisekunden)
#define ParamLOG_fOBlinkTimeMS                       (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fOBlinkTime))))
// EINschalten wird verzögert um
#define ParamLOG_fODelayOnBase                       ((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOnBase)) & LOG_fODelayOnBaseMask) >> LOG_fODelayOnBaseShift)
// EINschalten wird verzögert um
#define ParamLOG_fODelayOnTime                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOnTime)) & LOG_fODelayOnTimeMask)
// EINschalten wird verzögert um (in Millisekunden)
#define ParamLOG_fODelayOnTimeMS                     (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOnTime))))
// AUSschalten wird verzögert um
#define ParamLOG_fODelayOffBase                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOffBase)) & LOG_fODelayOffBaseMask) >> LOG_fODelayOffBaseShift)
// AUSschalten wird verzögert um
#define ParamLOG_fODelayOffTime                      (knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOffTime)) & LOG_fODelayOffTimeMask)
// AUSschalten wird verzögert um (in Millisekunden)
#define ParamLOG_fODelayOffTimeMS                    (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fODelayOffTime))))
// EIN-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOnBase                      ((knx.paramByte(LOG_ParamCalcIndex(LOG_fORepeatOnBase)) & LOG_fORepeatOnBaseMask) >> LOG_fORepeatOnBaseShift)
// EIN-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOnTime                      (knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOnTime)) & LOG_fORepeatOnTimeMask)
// EIN-Telegramm wird wiederholt alle (in Millisekunden)
#define ParamLOG_fORepeatOnTimeMS                    (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOnTime))))
// AUS-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOffBase                     ((knx.paramByte(LOG_ParamCalcIndex(LOG_fORepeatOffBase)) & LOG_fORepeatOffBaseMask) >> LOG_fORepeatOffBaseShift)
// AUS-Telegramm wird wiederholt alle
#define ParamLOG_fORepeatOffTime                     (knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOffTime)) & LOG_fORepeatOffTimeMask)
// AUS-Telegramm wird wiederholt alle (in Millisekunden)
#define ParamLOG_fORepeatOffTimeMS                   (paramDelay(knx.paramWord(LOG_ParamCalcIndex(LOG_fORepeatOffTime))))
// Ausgang schaltet zeitverzögert
#define ParamLOG_fODelay                             ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fODelay)) & LOG_fODelayMask))
// Erneutes EIN führt zu
#define ParamLOG_fODelayOnRepeat                     (PT_OnOffRepeat)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOnRepeat)) & LOG_fODelayOnRepeatMask) >> LOG_fODelayOnRepeatShift)
// Darauffolgendes AUS führt zu
#define ParamLOG_fODelayOnReset                      (PT_OnOffReset)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOnReset)) & LOG_fODelayOnResetMask) >> LOG_fODelayOnResetShift)
// Erneutes AUS führt zu
#define ParamLOG_fODelayOffRepeat                    (PT_OnOffRepeat)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOffRepeat)) & LOG_fODelayOffRepeatMask) >> LOG_fODelayOffRepeatShift)
// Darauffolgendes EIN führt zu
#define ParamLOG_fODelayOffReset                     (PT_OnOffReset)((knx.paramByte(LOG_ParamCalcIndex(LOG_fODelayOffReset)) & LOG_fODelayOffResetMask) >> LOG_fODelayOffResetShift)
// Ausgang hat eine Treppenlichtfunktion
#define ParamLOG_fOStair                             ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOStair)) & LOG_fOStairMask))
// Treppenlicht kann verlängert werden
#define ParamLOG_fORetrigger                         ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fORetrigger)) & LOG_fORetriggerMask))
// Treppenlicht kann ausgeschaltet werden
#define ParamLOG_fOStairOff                          ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOStairOff)) & LOG_fOStairOffMask))
// Ausgang wiederholt zyklisch
#define ParamLOG_fORepeat                            ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fORepeat)) & LOG_fORepeatMask))
// Wiederholungsfilter
#define ParamLOG_fOOutputFilter                      (PT_OutputFilter)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOutputFilter)) & LOG_fOOutputFilterMask) >> LOG_fOOutputFilterShift)
// Sendeverhalten für Ausgang
#define ParamLOG_fOSendOnChange                      (PT_SendOnChange)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOSendOnChange)) & LOG_fOSendOnChangeMask) >> LOG_fOSendOnChangeShift)
// Sperre aktivieren
#define ParamLOG_fOLockEnabled                       ((bool)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockEnabled)) & LOG_fOLockEnabledMask))
// DPT für Ausgang
#define ParamLOG_fODpt                               (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fODpt)))
// Beim Sperren
#define ParamLOG_fOLockTriggerLock                   (PT_LockTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockTriggerLock)) & LOG_fOLockTriggerLockMask) >> LOG_fOLockTriggerLockShift)
// Beim Entsperren
#define ParamLOG_fOLockTriggerUnlock                 (PT_LockTrigger)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockTriggerUnlock)) & LOG_fOLockTriggerUnlockMask) >> LOG_fOLockTriggerUnlockShift)
// Anschließend die Signalverarbeitung
#define ParamLOG_fOLockResetQueue                    (PT_LockResetQueue)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockResetQueue)) & LOG_fOLockResetQueueMask) >> LOG_fOLockResetQueueShift)
// Art der Verknüpfung
#define ParamLOG_fOLockKind                          (PT_KORelInput)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockKind)) & LOG_fOLockKindMask)
// Sperre verbinden mit Kanal Nr.
#define ParamLOG_fOLockFunction                      (knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockFunction)))
// Sperre verbinden mit Kanal Nr.
#define ParamLOG_fOLockFunctionRel                   ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fOLockFunctionRel)))
// Wert für EIN senden?
#define ParamLOG_fOOnAll                             (PT_OutputSend)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnAll)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt1                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt1)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt2                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt2)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt3Dir                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt3Dir)) & LOG_fOOnDpt3DirMask) >> LOG_fOOnDpt3DirShift)
// 
#define ParamLOG_fOOnDpt3Dim                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt3Dim)) & LOG_fOOnDpt3DimMask)
//     Wert für EIN senden als 
#define ParamLOG_fOOnDpt5                            (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt5)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt5001                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt5001)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt6                            ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt6)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt7                            (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnDpt7)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt8                            ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnDpt8)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt9                            (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOnDpt9), Float_Enc_IEEE754Single))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt12                           (knx.paramInt(LOG_ParamCalcIndex(LOG_fOOnDpt12)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt13                           ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fOOnDpt13)))
//     Wert für EIN senden als
#define ParamLOG_fOOnDpt14                           (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOnDpt14), Float_Enc_IEEE754Single))
//     Wert für EIN senden als 
#define ParamLOG_fOOnDpt16                           (knx.paramData(LOG_ParamCalcIndex(LOG_fOOnDpt16)))
#define ParamLOG_fOOnDpt16Str                        (knx.paramString(LOG_ParamCalcIndex(LOG_fOOnDpt16), LOG_fOOnDpt16Length))
//     Wert für EIN senden als 
#define ParamLOG_fOOnDpt17                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnDpt17)))
//     Wert für EIN senden als (3-Byte-RGB)
#define ParamLOG_fOOnRGB                             ((knx.paramInt(LOG_ParamCalcIndex(LOG_fOOnRGB)) & LOG_fOOnRGBMask) >> LOG_fOOnRGBShift)
//     Status-LED Kanal
#define ParamLOG_fOOnLedProvider                     (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnLedProvider)) & LOG_fOOnLedProviderMask)
//     Status-LED Effekt
#define ParamLOG_fOOnLedEffect                       (PT_StatusLedEffect)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnLedEffect)) & LOG_fOOnLedEffectMask)
//     Status-LED Effektdauer
#define ParamLOG_fOOnLedDuration                     (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnLedDuration)))
// 
#define ParamLOG_fOOnPAArea                          ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnPAArea)) & LOG_fOOnPAAreaMask) >> LOG_fOOnPAAreaShift)
// 
#define ParamLOG_fOOnPALine                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnPALine)) & LOG_fOOnPALineMask)
// 
#define ParamLOG_fOOnPADevice                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnPADevice)))
//     Wert für EIN ermitteln als
#define ParamLOG_fOOnFunction                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnFunction)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOnKOKind                          (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnKOKind)) & LOG_fOOnKOKindMask) >> LOG_fOOnKOKindShift)
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOnKONumber                        (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKONumber)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOnKONumberRel                     ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKONumberRel)))
//     DPT des Kommunikationsobjekts
#define ParamLOG_fOOnKODpt                           (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnKODpt)))
//     Wert für EIN an ein zusätzliches    KO senden?
#define ParamLOG_fOOnKOSend                          (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOnKOSend)) & LOG_fOOnKOSendMask) >> LOG_fOOnKOSendShift)
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOnKOSendNumber                    (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKOSendNumber)))
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOnKOSendNumberRel                 ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOnKOSendNumberRel)))
// Wert für AUS senden?
#define ParamLOG_fOOffAll                            (PT_OutputSend)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffAll)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt1                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt1)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt2                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt2)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt3Dir                        ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt3Dir)) & LOG_fOOffDpt3DirMask) >> LOG_fOOffDpt3DirShift)
// 
#define ParamLOG_fOOffDpt3Dim                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt3Dim)) & LOG_fOOffDpt3DimMask)
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt5                           (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt5)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt5001                        (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt5001)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt6                           ((int8_t)knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt6)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt7                           (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffDpt7)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt8                           ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffDpt8)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt9                           (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOffDpt9), Float_Enc_IEEE754Single))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt12                          (knx.paramInt(LOG_ParamCalcIndex(LOG_fOOffDpt12)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt13                          ((int32_t)knx.paramInt(LOG_ParamCalcIndex(LOG_fOOffDpt13)))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt14                          (knx.paramFloat(LOG_ParamCalcIndex(LOG_fOOffDpt14), Float_Enc_IEEE754Single))
//     Wert für AUS senden als
#define ParamLOG_fOOffDpt16                          (knx.paramData(LOG_ParamCalcIndex(LOG_fOOffDpt16)))
#define ParamLOG_fOOffDpt16Str                       (knx.paramString(LOG_ParamCalcIndex(LOG_fOOffDpt16), LOG_fOOffDpt16Length))
//     Wert für AUS senden als 
#define ParamLOG_fOOffDpt17                          (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffDpt17)))
//     Wert für AUS senden als (3-Byte-RGB)
#define ParamLOG_fOOffRGB                            ((knx.paramInt(LOG_ParamCalcIndex(LOG_fOOffRGB)) & LOG_fOOffRGBMask) >> LOG_fOOffRGBShift)
//     Status-LED-Kanal
#define ParamLOG_fOOffLedProvider                    (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffLedProvider)) & LOG_fOOffLedProviderMask)
//     Status-LED Effekt
#define ParamLOG_fOOffLedEffect                      (PT_StatusLedEffect)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffLedEffect)) & LOG_fOOffLedEffectMask)
//     Status-LED Effektdauer
#define ParamLOG_fOOffLedDuration                    (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffLedDuration)))
// 
#define ParamLOG_fOOffPAArea                         ((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffPAArea)) & LOG_fOOffPAAreaMask) >> LOG_fOOffPAAreaShift)
// 
#define ParamLOG_fOOffPALine                         (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffPALine)) & LOG_fOOffPALineMask)
// 
#define ParamLOG_fOOffPADevice                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffPADevice)))
//     Wert für AUS ermitteln als
#define ParamLOG_fOOffFunction                       (knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffFunction)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOffKOKind                         (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffKOKind)) & LOG_fOOffKOKindMask) >> LOG_fOOffKOKindShift)
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOffKONumber                       (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKONumber)))
//     Nummer des Kommunikationsobjekts
#define ParamLOG_fOOffKONumberRel                    ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKONumberRel)))
//     DPT des Kommunikationsobjekts
#define ParamLOG_fOOffKODpt                          (PT_LogicDpt)(knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffKODpt)))
//     Wert für AUS an ein zusätzliches    KO senden?
#define ParamLOG_fOOffKOSend                         (PT_KORelInput)((knx.paramByte(LOG_ParamCalcIndex(LOG_fOOffKOSend)) & LOG_fOOffKOSendMask) >> LOG_fOOffKOSendShift)
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOffKOSendNumber                   (knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKOSendNumber)))
//         Nummer des zusätzlichen KO
#define ParamLOG_fOOffKOSendNumberRel                ((int16_t)knx.paramWord(LOG_ParamCalcIndex(LOG_fOOffKOSendNumberRel)))

// deprecated
#define LOG_KoOffset 920

// Communication objects per channel (multiple occurrence)
#define LOG_KoBlockOffset 920
#define LOG_KoBlockSize 3

#define LOG_KoCalcNumber(index) (index + LOG_KoBlockOffset + _channelIndex * LOG_KoBlockSize)
#define LOG_KoCalcIndex(number) ((number >= LOG_KoCalcNumber(0) && number < LOG_KoCalcNumber(LOG_KoBlockSize)) ? (number - LOG_KoBlockOffset) % LOG_KoBlockSize : -1)
#define LOG_KoCalcChannel(number) ((number >= LOG_KoBlockOffset && number < LOG_KoBlockOffset + LOG_ChannelCount * LOG_KoBlockSize) ? (number - LOG_KoBlockOffset) / LOG_KoBlockSize : -1)

#define LOG_KoKOfE1 0
#define LOG_KoKOfE2 1
#define LOG_KoKOfO 2

// Eingang 1
#define KoLOG_KOfE1                               (knx.getGroupObject(LOG_KoCalcNumber(LOG_KoKOfE1)))
// Eingang 2
#define KoLOG_KOfE2                               (knx.getGroupObject(LOG_KoCalcNumber(LOG_KoKOfE2)))
// Ausgang
#define KoLOG_KOfO                                (knx.getGroupObject(LOG_KoCalcNumber(LOG_KoKOfO)))

#define FCB_VisibleChannels                     20790      // uint8_t

// Verfügbare Kanäle
#define ParamFCB_VisibleChannels                     (knx.paramByte(FCB_VisibleChannels))

#define FCB_ChannelCount 10

// Parameter per channel
#define FCB_ParamBlockOffset 20791
#define FCB_ParamBlockSize 81
#define FCB_ParamCalcIndex(index) (index + FCB_ParamBlockOffset + _channelIndex * FCB_ParamBlockSize)

#define FCB_CHChannelType                        0      // 8 Bits, Bit 7-0
#define FCB_CHChannelDisabled                    1      // 1 Bit, Bit 7
#define     FCB_CHChannelDisabledMask 0x80
#define     FCB_CHChannelDisabledShift 7
#define FCB_CHLogicKo0D                          2      // 2 Bits, Bit 7-6
#define     FCB_CHLogicKo0DMask 0xC0
#define     FCB_CHLogicKo0DShift 6
#define FCB_CHLogicKo1D                          2      // 2 Bits, Bit 5-4
#define     FCB_CHLogicKo1DMask 0x30
#define     FCB_CHLogicKo1DShift 4
#define FCB_CHLogicKo2D                          2      // 2 Bits, Bit 3-2
#define     FCB_CHLogicKo2DMask 0x0C
#define     FCB_CHLogicKo2DShift 2
#define FCB_CHLogicKo3D                          2      // 2 Bits, Bit 1-0
#define     FCB_CHLogicKo3DMask 0x03
#define     FCB_CHLogicKo3DShift 0
#define FCB_CHLogicKo4D                          3      // 2 Bits, Bit 7-6
#define     FCB_CHLogicKo4DMask 0xC0
#define     FCB_CHLogicKo4DShift 6
#define FCB_CHLogicKo5D                          3      // 2 Bits, Bit 5-4
#define     FCB_CHLogicKo5DMask 0x30
#define     FCB_CHLogicKo5DShift 4
#define FCB_CHLogicKo6D                          3      // 2 Bits, Bit 3-2
#define     FCB_CHLogicKo6DMask 0x0C
#define     FCB_CHLogicKo6DShift 2
#define FCB_CHLogicKo7D                          3      // 2 Bits, Bit 1-0
#define     FCB_CHLogicKo7DMask 0x03
#define     FCB_CHLogicKo7DShift 0
#define FCB_CHLogicKo8D                          4      // 2 Bits, Bit 7-6
#define     FCB_CHLogicKo8DMask 0xC0
#define     FCB_CHLogicKo8DShift 6
#define FCB_CHLogicOutInv                        4      // 1 Bit, Bit 4
#define     FCB_CHLogicOutInvMask 0x10
#define     FCB_CHLogicOutInvShift 4
#define FCB_CHLogicBehavOut                      4      // 1 Bit, Bit 3
#define     FCB_CHLogicBehavOutMask 0x08
#define     FCB_CHLogicBehavOutShift 3
#define FCB_CHLogicBehavKo0                      5      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo0Mask 0xF0
#define     FCB_CHLogicBehavKo0Shift 4
#define FCB_CHLogicBehavKo1                      5      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo1Mask 0x0F
#define     FCB_CHLogicBehavKo1Shift 0
#define FCB_CHLogicBehavKo2                      6      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo2Mask 0xF0
#define     FCB_CHLogicBehavKo2Shift 4
#define FCB_CHLogicBehavKo3                      6      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo3Mask 0x0F
#define     FCB_CHLogicBehavKo3Shift 0
#define FCB_CHLogicBehavKo4                      7      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo4Mask 0xF0
#define     FCB_CHLogicBehavKo4Shift 4
#define FCB_CHLogicBehavKo5                      7      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo5Mask 0x0F
#define     FCB_CHLogicBehavKo5Shift 0
#define FCB_CHLogicBehavKo6                      8      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo6Mask 0xF0
#define     FCB_CHLogicBehavKo6Shift 4
#define FCB_CHLogicBehavKo7                      8      // 4 Bits, Bit 3-0
#define     FCB_CHLogicBehavKo7Mask 0x0F
#define     FCB_CHLogicBehavKo7Shift 0
#define FCB_CHLogicBehavKo8                      9      // 4 Bits, Bit 7-4
#define     FCB_CHLogicBehavKo8Mask 0xF0
#define     FCB_CHLogicBehavKo8Shift 4
#define FCB_CHBayesianPrior                     10      // uint8_t
#define FCB_CHBayesianThreshold                 11      // uint8_t
#define FCB_CHBayesianEnableProbOutput          12      // 1 Bit, Bit 7
#define     FCB_CHBayesianEnableProbOutputMask 0x80
#define     FCB_CHBayesianEnableProbOutputShift 7
#define FCB_CHLogicKo0BayesProbTrue             15      // uint8_t
#define FCB_CHLogicKo0BayesProbFalse            16      // uint8_t
#define FCB_CHLogicKo1BayesProbTrue             17      // uint8_t
#define FCB_CHLogicKo1BayesProbFalse            18      // uint8_t
#define FCB_CHLogicKo2BayesProbTrue             19      // uint8_t
#define FCB_CHLogicKo2BayesProbFalse            20      // uint8_t
#define FCB_CHLogicKo3BayesProbTrue             21      // uint8_t
#define FCB_CHLogicKo3BayesProbFalse            22      // uint8_t
#define FCB_CHLogicKo4BayesProbTrue             23      // uint8_t
#define FCB_CHLogicKo4BayesProbFalse            24      // uint8_t
#define FCB_CHLogicKo5BayesProbTrue             25      // uint8_t
#define FCB_CHLogicKo5BayesProbFalse            26      // uint8_t
#define FCB_CHLogicKo6BayesProbTrue             27      // uint8_t
#define FCB_CHLogicKo6BayesProbFalse            28      // uint8_t
#define FCB_CHLogicKo7BayesProbTrue             29      // uint8_t
#define FCB_CHLogicKo7BayesProbFalse            30      // uint8_t
#define FCB_CHLogicKo8BayesProbTrue             31      // uint8_t
#define FCB_CHLogicKo8BayesProbFalse            32      // uint8_t
#define FCB_CHPrioKo0D                           2      // 2 Bits, Bit 7-6
#define     FCB_CHPrioKo0DMask 0xC0
#define     FCB_CHPrioKo0DShift 6
#define FCB_CHPrioKo1D                           2      // 2 Bits, Bit 5-4
#define     FCB_CHPrioKo1DMask 0x30
#define     FCB_CHPrioKo1DShift 4
#define FCB_CHPrioKo2D                           2      // 2 Bits, Bit 3-2
#define     FCB_CHPrioKo2DMask 0x0C
#define     FCB_CHPrioKo2DShift 2
#define FCB_CHPrioKo3D                           2      // 2 Bits, Bit 1-0
#define     FCB_CHPrioKo3DMask 0x03
#define     FCB_CHPrioKo3DShift 0
#define FCB_CHPrioKo4D                           3      // 2 Bits, Bit 7-6
#define     FCB_CHPrioKo4DMask 0xC0
#define     FCB_CHPrioKo4DShift 6
#define FCB_CHPrioKo5D                           3      // 2 Bits, Bit 5-4
#define     FCB_CHPrioKo5DMask 0x30
#define     FCB_CHPrioKo5DShift 4
#define FCB_CHPrioKo6D                           3      // 2 Bits, Bit 3-2
#define     FCB_CHPrioKo6DMask 0x0C
#define     FCB_CHPrioKo6DShift 2
#define FCB_CHPrioKo7D                           3      // 2 Bits, Bit 1-0
#define     FCB_CHPrioKo7DMask 0x03
#define     FCB_CHPrioKo7DShift 0
#define FCB_CHPrioKo8D                           4      // 2 Bits, Bit 7-6
#define     FCB_CHPrioKo8DMask 0xC0
#define     FCB_CHPrioKo8DShift 6
#define FCB_CHPrioOutputType                     4      // 2 Bits, Bit 5-4
#define     FCB_CHPrioOutputTypeMask 0x30
#define     FCB_CHPrioOutputTypeShift 4
#define FCB_CHPrioOutPKo0                        5      // uint8_t
#define FCB_CHPrioOutByteKo0                     5      // uint8_t
#define FCB_CHPrioOutSceneKo0                    5      // uint8_t
#define FCB_CHPrioOutPKo1                        6      // uint8_t
#define FCB_CHPrioOutByteKo1                     6      // uint8_t
#define FCB_CHPrioOutSceneKo1                    6      // uint8_t
#define FCB_CHPrioOutPKo2                        7      // uint8_t
#define FCB_CHPrioOutByteKo2                     7      // uint8_t
#define FCB_CHPrioOutSceneKo2                    7      // uint8_t
#define FCB_CHPrioOutPKo3                        8      // uint8_t
#define FCB_CHPrioOutByteKo3                     8      // uint8_t
#define FCB_CHPrioOutSceneKo3                    8      // uint8_t
#define FCB_CHPrioOutPKo4                        9      // uint8_t
#define FCB_CHPrioOutByteKo4                     9      // uint8_t
#define FCB_CHPrioOutSceneKo4                    9      // uint8_t
#define FCB_CHPrioOutPKo5                       10      // uint8_t
#define FCB_CHPrioOutByteKo5                    10      // uint8_t
#define FCB_CHPrioOutSceneKo5                   10      // uint8_t
#define FCB_CHPrioOutPKo6                       11      // uint8_t
#define FCB_CHPrioOutByteKo6                    11      // uint8_t
#define FCB_CHPrioOutSceneKo6                   11      // uint8_t
#define FCB_CHPrioOutPKo7                       12      // uint8_t
#define FCB_CHPrioOutByteKo7                    12      // uint8_t
#define FCB_CHPrioOutSceneKo7                   12      // uint8_t
#define FCB_CHPrioOutPKo8                       13      // uint8_t
#define FCB_CHPrioOutByteKo8                    13      // uint8_t
#define FCB_CHPrioOutSceneKo8                   13      // uint8_t
#define FCB_CHPrioOutPDefault                   14      // uint8_t
#define FCB_CHPrioOutByteDefault                14      // uint8_t
#define FCB_CHPrioOutSceneDefault               14      // uint8_t
#define FCB_CHPrioBehavKo0                      15      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo0Mask 0xF0
#define     FCB_CHPrioBehavKo0Shift 4
#define FCB_CHPrioBehavKo1                      15      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo1Mask 0x0F
#define     FCB_CHPrioBehavKo1Shift 0
#define FCB_CHPrioBehavKo2                      16      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo2Mask 0xF0
#define     FCB_CHPrioBehavKo2Shift 4
#define FCB_CHPrioBehavKo3                      16      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo3Mask 0x0F
#define     FCB_CHPrioBehavKo3Shift 0
#define FCB_CHPrioBehavKo4                      17      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo4Mask 0xF0
#define     FCB_CHPrioBehavKo4Shift 4
#define FCB_CHPrioBehavKo5                      17      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo5Mask 0x0F
#define     FCB_CHPrioBehavKo5Shift 0
#define FCB_CHPrioBehavKo6                      18      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo6Mask 0xF0
#define     FCB_CHPrioBehavKo6Shift 4
#define FCB_CHPrioBehavKo7                      18      // 4 Bits, Bit 3-0
#define     FCB_CHPrioBehavKo7Mask 0x0F
#define     FCB_CHPrioBehavKo7Shift 0
#define FCB_CHPrioBehavKo8                      19      // 4 Bits, Bit 7-4
#define     FCB_CHPrioBehavKo8Mask 0xF0
#define     FCB_CHPrioBehavKo8Shift 4
#define FCB_CHPrioBehavOut                      19      // 1 Bit, Bit 3
#define     FCB_CHPrioBehavOutMask 0x08
#define     FCB_CHPrioBehavOutShift 3
#define FCB_CHAggWeight                          2      // 1 Bit, Bit 7
#define     FCB_CHAggWeightMask 0x80
#define     FCB_CHAggWeightShift 7
#define FCB_CHAggType                            2      // 7 Bits, Bit 6-0
#define     FCB_CHAggTypeMask 0x7F
#define     FCB_CHAggTypeShift 0
#define FCB_CHAggKo0D                            3      // 2 Bits, Bit 7-6
#define     FCB_CHAggKo0DMask 0xC0
#define     FCB_CHAggKo0DShift 6
#define FCB_CHAggKo1D                            3      // 2 Bits, Bit 5-4
#define     FCB_CHAggKo1DMask 0x30
#define     FCB_CHAggKo1DShift 4
#define FCB_CHAggKo2D                            3      // 2 Bits, Bit 3-2
#define     FCB_CHAggKo2DMask 0x0C
#define     FCB_CHAggKo2DShift 2
#define FCB_CHAggKo3D                            3      // 2 Bits, Bit 1-0
#define     FCB_CHAggKo3DMask 0x03
#define     FCB_CHAggKo3DShift 0
#define FCB_CHAggKo4D                            4      // 2 Bits, Bit 7-6
#define     FCB_CHAggKo4DMask 0xC0
#define     FCB_CHAggKo4DShift 6
#define FCB_CHAggKo5D                            4      // 2 Bits, Bit 5-4
#define     FCB_CHAggKo5DMask 0x30
#define     FCB_CHAggKo5DShift 4
#define FCB_CHAggKo6D                            4      // 2 Bits, Bit 3-2
#define     FCB_CHAggKo6DMask 0x0C
#define     FCB_CHAggKo6DShift 2
#define FCB_CHAggKo7D                            4      // 2 Bits, Bit 1-0
#define     FCB_CHAggKo7DMask 0x03
#define     FCB_CHAggKo7DShift 0
#define FCB_CHAggKo8D                            5      // 2 Bits, Bit 7-6
#define     FCB_CHAggKo8DMask 0xC0
#define     FCB_CHAggKo8DShift 6
#define FCB_CHAggBehavOut                        5      // 1 Bit, Bit 5
#define     FCB_CHAggBehavOutMask 0x20
#define     FCB_CHAggBehavOutShift 5
#define FCB_CHAggOutputRounding                  5      // 1 Bit, Bit 3
#define     FCB_CHAggOutputRoundingMask 0x08
#define     FCB_CHAggOutputRoundingShift 3
#define FCB_CHAggOutputOverflow                  5      // 2 Bits, Bit 2-1
#define     FCB_CHAggOutputOverflowMask 0x06
#define     FCB_CHAggOutputOverflowShift 1
#define FCB_CHAggInputDpt                        6      // 8 Bits, Bit 7-0
#define FCB_CHAggOutputDptEff                    7      // 8 Bits, Bit 7-0
#define FCB_CHAggKo0W                            8      // int8_t
#define FCB_CHAggKo1W                            9      // int8_t
#define FCB_CHAggKo2W                           10      // int8_t
#define FCB_CHAggKo3W                           11      // int8_t
#define FCB_CHAggKo4W                           12      // int8_t
#define FCB_CHAggKo5W                           13      // int8_t
#define FCB_CHAggKo6W                           14      // int8_t
#define FCB_CHAggKo7W                           15      // int8_t
#define FCB_CHAggKo8W                           16      // int8_t
#define FCB_CHCountDownTimeStartKo               2      // 4 Bits, Bit 7-4
#define     FCB_CHCountDownTimeStartKoMask 0xF0
#define     FCB_CHCountDownTimeStartKoShift 4
#define FCB_CHCountDownDelayBase                 3      // 2 Bits, Bit 7-6
#define     FCB_CHCountDownDelayBaseMask 0xC0
#define     FCB_CHCountDownDelayBaseShift 6
#define FCB_CHCountDownDelayTime                 3      // 14 Bits, Bit 13-0
#define     FCB_CHCountDownDelayTimeMask 0x3FFF
#define     FCB_CHCountDownDelayTimeShift 0
#define FCB_CHCountDownTimeOffset                5      // 4 Bits, Bit 7-4
#define     FCB_CHCountDownTimeOffsetMask 0xF0
#define     FCB_CHCountDownTimeOffsetShift 4
#define FCB_CHCountDownTrigger                   5      // 4 Bits, Bit 3-0
#define     FCB_CHCountDownTriggerMask 0x0F
#define     FCB_CHCountDownTriggerShift 0
#define FCB_CHCountDownTemplate                  6      // char*, 14 Byte
#define     FCB_CHCountDownTemplateLength 14
#define FCB_CHCountDownTemplate1h               20      // char*, 14 Byte
#define     FCB_CHCountDownTemplate1hLength 14
#define FCB_CHCountDownTemplate1m               34      // char*, 14 Byte
#define     FCB_CHCountDownTemplate1mLength 14
#define FCB_CHCountDownTemplateEnd              48      // char*, 14 Byte
#define     FCB_CHCountDownTemplateEndLength 14
#define FCB_CHCountDownTextPause                62      // char*, 1 Byte
#define     FCB_CHCountDownTextPauseLength 1
#define FCB_CHCountDownTextRun                  63      // char*, 1 Byte
#define     FCB_CHCountDownTextRunLength 1
#define FCB_CHCountDownCounterKo                64      // 4 Bits, Bit 7-4
#define     FCB_CHCountDownCounterKoMask 0xF0
#define     FCB_CHCountDownCounterKoShift 4
#define FCB_CHCountDownTextKo                   64      // 2 Bits, Bit 3-2
#define     FCB_CHCountDownTextKoMask 0x0C
#define     FCB_CHCountDownTextKoShift 2
#define FCB_CHCountDownTemplateStopp            65      // char*, 14 Byte
#define     FCB_CHCountDownTemplateStoppLength 14
#define FCB_CHCountDownMaxDelayBase             79      // 2 Bits, Bit 7-6
#define     FCB_CHCountDownMaxDelayBaseMask 0xC0
#define     FCB_CHCountDownMaxDelayBaseShift 6
#define FCB_CHCountDownMaxDelayTime             79      // 14 Bits, Bit 13-0
#define     FCB_CHCountDownMaxDelayTimeMask 0x3FFF
#define     FCB_CHCountDownMaxDelayTimeShift 0
#define FCB_CHMonitoringValueType                2      // 8 Bits, Bit 7-0
#define FCB_CHMonitoringWDEnabled                3      // 1 Bit, Bit 7
#define     FCB_CHMonitoringWDEnabledMask 0x80
#define     FCB_CHMonitoringWDEnabledShift 7
#define FCB_CHMonitoringWDTTimeoutDelayBase      4      // 2 Bits, Bit 7-6
#define     FCB_CHMonitoringWDTTimeoutDelayBaseMask 0xC0
#define     FCB_CHMonitoringWDTTimeoutDelayBaseShift 6
#define FCB_CHMonitoringWDTTimeoutDelayTime      4      // 14 Bits, Bit 13-0
#define     FCB_CHMonitoringWDTTimeoutDelayTimeMask 0x3FFF
#define     FCB_CHMonitoringWDTTimeoutDelayTimeShift 0
#define FCB_CHMonitoringWDBehavior               6      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringWDBehaviorMask 0xF0
#define     FCB_CHMonitoringWDBehaviorShift 4
#define FCB_CHMonitoringStart                    6      // 2 Bits, Bit 3-2
#define     FCB_CHMonitoringStartMask 0x0C
#define     FCB_CHMonitoringStartShift 2
#define FCB_CHMonitoringWDDpt1                   7      // 8 Bits, Bit 7-0
#define FCB_CHMonitoringWDDpt5                   7      // uint8_t
#define FCB_CHMonitoringWDDpt5001                7      // uint8_t
#define FCB_CHMonitoringWDDpt6                   7      // int8_t
#define FCB_CHMonitoringWDDpt7                   7      // uint16_t
#define FCB_CHMonitoringWDDpt8                   7      // int16_t
#define FCB_CHMonitoringWDDpt9                   7      // float (4 Byte)
#define FCB_CHMonitoringWDDpt12                  7      // uint32_t
#define FCB_CHMonitoringWDDpt13                  7      // int32_t
#define FCB_CHMonitoringWDDpt14                  7      // float (4 Byte)
#define FCB_CHMonitoringWDDpt16                  7      // char*, 14 Byte
#define     FCB_CHMonitoringWDDpt16Length 14
#define FCB_CHMonitoringMin                     22      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringMinMask 0xF0
#define     FCB_CHMonitoringMinShift 4
#define FCB_CHMonitoringMinDpt1                 23      // 1 Bit, Bit 7
#define     FCB_CHMonitoringMinDpt1Mask 0x80
#define     FCB_CHMonitoringMinDpt1Shift 7
#define FCB_CHMonitoringMinDpt5                 23      // uint8_t
#define FCB_CHMonitoringMinDpt5001              23      // uint8_t
#define FCB_CHMonitoringMinDpt6                 23      // int8_t
#define FCB_CHMonitoringMinDpt7                 23      // uint16_t
#define FCB_CHMonitoringMinDpt8                 23      // int16_t
#define FCB_CHMonitoringMinDpt9                 23      // float (4 Byte)
#define FCB_CHMonitoringMinDpt12                23      // uint32_t
#define FCB_CHMonitoringMinDpt13                23      // int32_t
#define FCB_CHMonitoringMinDpt14                23      // float (4 Byte)
#define FCB_CHMonitoringMax                     27      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringMaxMask 0xF0
#define     FCB_CHMonitoringMaxShift 4
#define FCB_CHMonitoringMaxDpt1                 28      // 1 Bit, Bit 7
#define     FCB_CHMonitoringMaxDpt1Mask 0x80
#define     FCB_CHMonitoringMaxDpt1Shift 7
#define FCB_CHMonitoringMaxDpt5                 28      // uint8_t
#define FCB_CHMonitoringMaxDpt5001              28      // uint8_t
#define FCB_CHMonitoringMaxDpt6                 28      // int8_t
#define FCB_CHMonitoringMaxDpt7                 28      // uint16_t
#define FCB_CHMonitoringMaxDpt8                 28      // int16_t
#define FCB_CHMonitoringMaxDpt9                 28      // float (4 Byte)
#define FCB_CHMonitoringMaxDpt12                28      // uint32_t
#define FCB_CHMonitoringMaxDpt13                28      // int32_t
#define FCB_CHMonitoringMaxDpt14                28      // float (4 Byte)
#define FCB_CHMonitoringOutput                  32      // 4 Bits, Bit 7-4
#define     FCB_CHMonitoringOutputMask 0xF0
#define     FCB_CHMonitoringOutputShift 4
#define FCB_CHSelectionValueType                 2      // 8 Bits, Bit 7-0
#define FCB_CHSelectionType                      3      // 8 Bits, Bit 7-0
#define FCB_CHSelectionSwitching                 4      // 4 Bits, Bit 7-4
#define     FCB_CHSelectionSwitchingMask 0xF0
#define     FCB_CHSelectionSwitchingShift 4
#define FCB_CHSelectionStateOutput               4      // 1 Bit, Bit 3
#define     FCB_CHSelectionStateOutputMask 0x08
#define     FCB_CHSelectionStateOutputShift 3
#define FCB_CHBlinkerOnDelayBase                 4      // 2 Bits, Bit 7-6
#define     FCB_CHBlinkerOnDelayBaseMask 0xC0
#define     FCB_CHBlinkerOnDelayBaseShift 6
#define FCB_CHBlinkerOnDelayTime                 4      // 14 Bits, Bit 13-0
#define     FCB_CHBlinkerOnDelayTimeMask 0x3FFF
#define     FCB_CHBlinkerOnDelayTimeShift 0
#define FCB_CHBlinkerOffDelayBase                6      // 2 Bits, Bit 7-6
#define     FCB_CHBlinkerOffDelayBaseMask 0xC0
#define     FCB_CHBlinkerOffDelayBaseShift 6
#define FCB_CHBlinkerOffDelayTime                6      // 14 Bits, Bit 13-0
#define     FCB_CHBlinkerOffDelayTimeMask 0x3FFF
#define     FCB_CHBlinkerOffDelayTimeShift 0
#define FCB_CHBlinkerStart                       8      // 4 Bits, Bit 7-4
#define     FCB_CHBlinkerStartMask 0xF0
#define     FCB_CHBlinkerStartShift 4
#define FCB_CHBlinkerStop                        8      // 4 Bits, Bit 3-0
#define     FCB_CHBlinkerStopMask 0x0F
#define     FCB_CHBlinkerStopShift 0
#define FCB_CHBlinkerBreak                       9      // 4 Bits, Bit 7-4
#define     FCB_CHBlinkerBreakMask 0xF0
#define     FCB_CHBlinkerBreakShift 4
#define FCB_CHBlinkerBreakWithoutBreak           9      // 4 Bits, Bit 7-4
#define     FCB_CHBlinkerBreakWithoutBreakMask 0xF0
#define     FCB_CHBlinkerBreakWithoutBreakShift 4
#define FCB_CHBlinkerOutputDpt                  10      // 8 Bits, Bit 7-0
#define FCB_CHBlinkerOnPercentage               11      // uint8_t
#define FCB_CHBlinkerOffPercentage              12      // uint8_t
#define FCB_CHBlinkerCount                      13      // 8 Bits, Bit 7-0
#define FCB_CHBlinkerStartAnzahl                14      // 1 Bit, Bit 7
#define     FCB_CHBlinkerStartAnzahlMask 0x80
#define     FCB_CHBlinkerStartAnzahlShift 7
#define FCB_CHFormatString                       2      // char*, 28 Byte
#define     FCB_CHFormatStringLength 28
#define FCB_CHFormatOff                         30      // char*, 14 Byte
#define     FCB_CHFormatOffLength 14
#define FCB_CHFormatOn                          44      // char*, 14 Byte
#define     FCB_CHFormatOnLength 14
#define FCB_CHFormatThousand                    58      // char*, 1 Byte
#define     FCB_CHFormatThousandLength 1
#define FCB_CHFormatIn1                         59      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat1                 60      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat1Mask 0xC0
#define     FCB_CHFormatRoundFloat1Shift 6
#define FCB_CHFormatRound1                      60      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound1Mask 0xC0
#define     FCB_CHFormatRound1Shift 6
#define FCB_CHFCBFormatRound5_1                 60      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_1Mask 0x20
#define     FCB_CHFCBFormatRound5_1Shift 5
#define FCB_CHFormatDecimalPlaces1              60      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces1Mask 0x0F
#define     FCB_CHFormatDecimalPlaces1Shift 0
#define FCB_CHFormatSignificant1                60      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant1Mask 0x0F
#define     FCB_CHFormatSignificant1Shift 0
#define FCB_CHFormatFillupPrecomma1             61      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma1Mask 0xF0
#define     FCB_CHFormatFillupPrecomma1Shift 4
#define FCB_CHFormatFillupMode1                 61      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode1Mask 0xF0
#define     FCB_CHFormatFillupMode1Shift 4
#define FCB_CHFormatFillupAfterComma1           61      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma1Mask 0x0F
#define     FCB_CHFormatFillupAfterComma1Shift 0
#define FCB_CHFCBFormatRoundType1               62      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType1Mask 0xF0
#define     FCB_CHFCBFormatRoundType1Shift 4
#define FCB_CHFormatFillupLength1               62      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength1Mask 0x0F
#define     FCB_CHFormatFillupLength1Shift 0
#define FCB_CHFormatBit1                        60      // 8 Bits, Bit 7-0
#define FCB_CHFormatIn2                         63      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat2                 64      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat2Mask 0xC0
#define     FCB_CHFormatRoundFloat2Shift 6
#define FCB_CHFormatRound2                      64      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound2Mask 0xC0
#define     FCB_CHFormatRound2Shift 6
#define FCB_CHFCBFormatRound5_2                 64      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_2Mask 0x20
#define     FCB_CHFCBFormatRound5_2Shift 5
#define FCB_CHFormatDecimalPlaces2              64      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces2Mask 0x0F
#define     FCB_CHFormatDecimalPlaces2Shift 0
#define FCB_CHFormatSignificant2                64      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant2Mask 0x0F
#define     FCB_CHFormatSignificant2Shift 0
#define FCB_CHFormatFillupPrecomma2             65      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma2Mask 0xF0
#define     FCB_CHFormatFillupPrecomma2Shift 4
#define FCB_CHFormatFillupMode2                 65      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode2Mask 0xF0
#define     FCB_CHFormatFillupMode2Shift 4
#define FCB_CHFormatFillupAfterComma2           65      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma2Mask 0x0F
#define     FCB_CHFormatFillupAfterComma2Shift 0
#define FCB_CHFCBFormatRoundType2               66      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType2Mask 0xF0
#define     FCB_CHFCBFormatRoundType2Shift 4
#define FCB_CHFormatFillupLength2               66      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength2Mask 0x0F
#define     FCB_CHFormatFillupLength2Shift 0
#define FCB_CHFormatBit2                        64      // 8 Bits, Bit 7-0
#define FCB_CHFormatIn3                         67      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat3                 68      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat3Mask 0xC0
#define     FCB_CHFormatRoundFloat3Shift 6
#define FCB_CHFormatRound3                      68      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound3Mask 0xC0
#define     FCB_CHFormatRound3Shift 6
#define FCB_CHFCBFormatRound5_3                 68      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_3Mask 0x20
#define     FCB_CHFCBFormatRound5_3Shift 5
#define FCB_CHFormatDecimalPlaces3              68      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces3Mask 0x0F
#define     FCB_CHFormatDecimalPlaces3Shift 0
#define FCB_CHFormatSignificant3                68      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant3Mask 0x0F
#define     FCB_CHFormatSignificant3Shift 0
#define FCB_CHFormatFillupPrecomma3             69      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma3Mask 0xF0
#define     FCB_CHFormatFillupPrecomma3Shift 4
#define FCB_CHFormatFillupMode3                 69      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode3Mask 0xF0
#define     FCB_CHFormatFillupMode3Shift 4
#define FCB_CHFormatFillupAfterComma3           69      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma3Mask 0x0F
#define     FCB_CHFormatFillupAfterComma3Shift 0
#define FCB_CHFCBFormatRoundType3               70      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType3Mask 0xF0
#define     FCB_CHFCBFormatRoundType3Shift 4
#define FCB_CHFormatFillupLength3               70      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength3Mask 0x0F
#define     FCB_CHFormatFillupLength3Shift 0
#define FCB_CHFormatBit3                        68      // 8 Bits, Bit 7-0
#define FCB_CHFormatIn4                         71      // 8 Bits, Bit 7-0
#define FCB_CHFormatRoundFloat4                 72      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRoundFloat4Mask 0xC0
#define     FCB_CHFormatRoundFloat4Shift 6
#define FCB_CHFormatRound4                      72      // 2 Bits, Bit 7-6
#define     FCB_CHFormatRound4Mask 0xC0
#define     FCB_CHFormatRound4Shift 6
#define FCB_CHFCBFormatRound5_4                 72      // 1 Bit, Bit 5
#define     FCB_CHFCBFormatRound5_4Mask 0x20
#define     FCB_CHFCBFormatRound5_4Shift 5
#define FCB_CHFormatDecimalPlaces4              72      // 4 Bits, Bit 3-0
#define     FCB_CHFormatDecimalPlaces4Mask 0x0F
#define     FCB_CHFormatDecimalPlaces4Shift 0
#define FCB_CHFormatSignificant4                72      // 4 Bits, Bit 3-0
#define     FCB_CHFormatSignificant4Mask 0x0F
#define     FCB_CHFormatSignificant4Shift 0
#define FCB_CHFormatFillupPrecomma4             73      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupPrecomma4Mask 0xF0
#define     FCB_CHFormatFillupPrecomma4Shift 4
#define FCB_CHFormatFillupMode4                 73      // 4 Bits, Bit 7-4
#define     FCB_CHFormatFillupMode4Mask 0xF0
#define     FCB_CHFormatFillupMode4Shift 4
#define FCB_CHFormatFillupAfterComma4           73      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupAfterComma4Mask 0x0F
#define     FCB_CHFormatFillupAfterComma4Shift 0
#define FCB_CHFCBFormatRoundType4               74      // 4 Bits, Bit 7-4
#define     FCB_CHFCBFormatRoundType4Mask 0xF0
#define     FCB_CHFCBFormatRoundType4Shift 4
#define FCB_CHFormatFillupLength4               74      // 4 Bits, Bit 3-0
#define     FCB_CHFormatFillupLength4Mask 0x0F
#define     FCB_CHFormatFillupLength4Shift 0
#define FCB_CHFormatBit4                        72      // 8 Bits, Bit 7-0

// Type
#define ParamFCB_CHChannelType                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHChannelType)))
// Kanal deaktivieren (zu Testzwecken)
#define ParamFCB_CHChannelDisabled                   ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHChannelDisabled)) & FCB_CHChannelDisabledMask))
// Eingang 1
#define ParamFCB_CHLogicKo0D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo0D)) & FCB_CHLogicKo0DMask) >> FCB_CHLogicKo0DShift)
// Eingang 2
#define ParamFCB_CHLogicKo1D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo1D)) & FCB_CHLogicKo1DMask) >> FCB_CHLogicKo1DShift)
// Eingang 3
#define ParamFCB_CHLogicKo2D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo2D)) & FCB_CHLogicKo2DMask) >> FCB_CHLogicKo2DShift)
// Eingang 4
#define ParamFCB_CHLogicKo3D                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo3D)) & FCB_CHLogicKo3DMask)
// Eingang 5
#define ParamFCB_CHLogicKo4D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo4D)) & FCB_CHLogicKo4DMask) >> FCB_CHLogicKo4DShift)
// Eingang 6
#define ParamFCB_CHLogicKo5D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo5D)) & FCB_CHLogicKo5DMask) >> FCB_CHLogicKo5DShift)
// Eingang 7
#define ParamFCB_CHLogicKo6D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo6D)) & FCB_CHLogicKo6DMask) >> FCB_CHLogicKo6DShift)
// Eingang 8
#define ParamFCB_CHLogicKo7D                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo7D)) & FCB_CHLogicKo7DMask)
// Eingang 9
#define ParamFCB_CHLogicKo8D                         ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo8D)) & FCB_CHLogicKo8DMask) >> FCB_CHLogicKo8DShift)
// Invertiert
#define ParamFCB_CHLogicOutInv                       ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicOutInv)) & FCB_CHLogicOutInvMask))
// Sendeverhalten
#define ParamFCB_CHLogicBehavOut                     ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavOut)) & FCB_CHLogicBehavOutMask))
// Initialisierung
#define ParamFCB_CHLogicBehavKo0                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo0)) & FCB_CHLogicBehavKo0Mask) >> FCB_CHLogicBehavKo0Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo1                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo1)) & FCB_CHLogicBehavKo1Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo2                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo2)) & FCB_CHLogicBehavKo2Mask) >> FCB_CHLogicBehavKo2Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo3                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo3)) & FCB_CHLogicBehavKo3Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo4                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo4)) & FCB_CHLogicBehavKo4Mask) >> FCB_CHLogicBehavKo4Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo5                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo5)) & FCB_CHLogicBehavKo5Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo6                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo6)) & FCB_CHLogicBehavKo6Mask) >> FCB_CHLogicBehavKo6Shift)
// Initialisierung
#define ParamFCB_CHLogicBehavKo7                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo7)) & FCB_CHLogicBehavKo7Mask)
// Initialisierung
#define ParamFCB_CHLogicBehavKo8                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicBehavKo8)) & FCB_CHLogicBehavKo8Mask) >> FCB_CHLogicBehavKo8Shift)
// Prior-Wahrscheinlichkeit
#define ParamFCB_CHBayesianPrior                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBayesianPrior)))
// Schwellwert für binären Ausgang
#define ParamFCB_CHBayesianThreshold                 (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBayesianThreshold)))
// Wahrscheinlichkeits-Ausgang aktivieren
#define ParamFCB_CHBayesianEnableProbOutput          ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHBayesianEnableProbOutput)) & FCB_CHBayesianEnableProbOutputMask))
// P(A|E_1)
#define ParamFCB_CHLogicKo0BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo0BayesProbTrue)))
// P(A|!E_1)
#define ParamFCB_CHLogicKo0BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo0BayesProbFalse)))
// P(A|E_2)
#define ParamFCB_CHLogicKo1BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo1BayesProbTrue)))
// P(A|!E_2)
#define ParamFCB_CHLogicKo1BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo1BayesProbFalse)))
// P(A|E_3)
#define ParamFCB_CHLogicKo2BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo2BayesProbTrue)))
// P(A|!E_3)
#define ParamFCB_CHLogicKo2BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo2BayesProbFalse)))
// P(A|E_4)
#define ParamFCB_CHLogicKo3BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo3BayesProbTrue)))
// P(A|!E_4)
#define ParamFCB_CHLogicKo3BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo3BayesProbFalse)))
// P(A|E_5)
#define ParamFCB_CHLogicKo4BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo4BayesProbTrue)))
// P(A|!E_5)
#define ParamFCB_CHLogicKo4BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo4BayesProbFalse)))
// P(A|E_6)
#define ParamFCB_CHLogicKo5BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo5BayesProbTrue)))
// P(A|!E_6)
#define ParamFCB_CHLogicKo5BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo5BayesProbFalse)))
// P(A|E_7)
#define ParamFCB_CHLogicKo6BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo6BayesProbTrue)))
// P(A|!E_7)
#define ParamFCB_CHLogicKo6BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo6BayesProbFalse)))
// P(A|E_8)
#define ParamFCB_CHLogicKo7BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo7BayesProbTrue)))
// P(A|!E_8)
#define ParamFCB_CHLogicKo7BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo7BayesProbFalse)))
// P(A|E_9)
#define ParamFCB_CHLogicKo8BayesProbTrue             (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo8BayesProbTrue)))
// P(A|!E_9)
#define ParamFCB_CHLogicKo8BayesProbFalse            (knx.paramByte(FCB_ParamCalcIndex(FCB_CHLogicKo8BayesProbFalse)))
// Eingang 1
#define ParamFCB_CHPrioKo0D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo0D)) & FCB_CHPrioKo0DMask) >> FCB_CHPrioKo0DShift)
// Eingang 2
#define ParamFCB_CHPrioKo1D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo1D)) & FCB_CHPrioKo1DMask) >> FCB_CHPrioKo1DShift)
// Eingang 3
#define ParamFCB_CHPrioKo2D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo2D)) & FCB_CHPrioKo2DMask) >> FCB_CHPrioKo2DShift)
// Eingang 4
#define ParamFCB_CHPrioKo3D                          (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo3D)) & FCB_CHPrioKo3DMask)
// Eingang 5
#define ParamFCB_CHPrioKo4D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo4D)) & FCB_CHPrioKo4DMask) >> FCB_CHPrioKo4DShift)
// Eingang 6
#define ParamFCB_CHPrioKo5D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo5D)) & FCB_CHPrioKo5DMask) >> FCB_CHPrioKo5DShift)
// Eingang 7
#define ParamFCB_CHPrioKo6D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo6D)) & FCB_CHPrioKo6DMask) >> FCB_CHPrioKo6DShift)
// Eingang 8
#define ParamFCB_CHPrioKo7D                          (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo7D)) & FCB_CHPrioKo7DMask)
// Eingang 9
#define ParamFCB_CHPrioKo8D                          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioKo8D)) & FCB_CHPrioKo8DMask) >> FCB_CHPrioKo8DShift)
// Type
#define ParamFCB_CHPrioOutputType                    ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutputType)) & FCB_CHPrioOutputTypeMask) >> FCB_CHPrioOutputTypeShift)
// Ausgangswert
#define ParamFCB_CHPrioOutPKo0                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo0)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo0                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo0)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo0                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo0)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo1                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo1)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo1                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo1)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo1                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo1)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo2                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo2)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo2                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo2)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo2                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo2)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo3                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo3)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo3                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo3)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo3                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo3)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo4                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo4)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo4                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo4)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo4                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo4)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo5                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo5)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo5                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo5)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo5                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo5)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo6                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo6)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo6                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo6)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo6                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo6)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo7                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo7)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo7                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo7)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo7                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo7)))
// Ausgangswert
#define ParamFCB_CHPrioOutPKo8                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPKo8)))
// Ausgangswert
#define ParamFCB_CHPrioOutByteKo8                    (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteKo8)))
// Ausgangswert Szenennummer
#define ParamFCB_CHPrioOutSceneKo8                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneKo8)))
// Ausgangswert wenn alle Eingänge AUS
#define ParamFCB_CHPrioOutPDefault                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutPDefault)))
// Ausgangswert wenn alle Eingänge AUS
#define ParamFCB_CHPrioOutByteDefault                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutByteDefault)))
// Ausgangswert Szenennummer wenn alle Eingänge AUS
#define ParamFCB_CHPrioOutSceneDefault               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioOutSceneDefault)))
// Initialisierung
#define ParamFCB_CHPrioBehavKo0                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo0)) & FCB_CHPrioBehavKo0Mask) >> FCB_CHPrioBehavKo0Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo1                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo1)) & FCB_CHPrioBehavKo1Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo2                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo2)) & FCB_CHPrioBehavKo2Mask) >> FCB_CHPrioBehavKo2Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo3                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo3)) & FCB_CHPrioBehavKo3Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo4                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo4)) & FCB_CHPrioBehavKo4Mask) >> FCB_CHPrioBehavKo4Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo5                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo5)) & FCB_CHPrioBehavKo5Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo6                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo6)) & FCB_CHPrioBehavKo6Mask) >> FCB_CHPrioBehavKo6Shift)
// Initialisierung
#define ParamFCB_CHPrioBehavKo7                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo7)) & FCB_CHPrioBehavKo7Mask)
// Initialisierung
#define ParamFCB_CHPrioBehavKo8                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavKo8)) & FCB_CHPrioBehavKo8Mask) >> FCB_CHPrioBehavKo8Shift)
// Sendeverhalten
#define ParamFCB_CHPrioBehavOut                      ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHPrioBehavOut)) & FCB_CHPrioBehavOutMask))
// Gewichtung der Eingänge
#define ParamFCB_CHAggWeight                         ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggWeight)) & FCB_CHAggWeightMask))
// Funktion
#define ParamFCB_CHAggType                           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggType)) & FCB_CHAggTypeMask)
// Eingang 1
#define ParamFCB_CHAggKo0D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo0D)) & FCB_CHAggKo0DMask) >> FCB_CHAggKo0DShift)
// Eingang 2
#define ParamFCB_CHAggKo1D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo1D)) & FCB_CHAggKo1DMask) >> FCB_CHAggKo1DShift)
// Eingang 3
#define ParamFCB_CHAggKo2D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo2D)) & FCB_CHAggKo2DMask) >> FCB_CHAggKo2DShift)
// Eingang 4
#define ParamFCB_CHAggKo3D                           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo3D)) & FCB_CHAggKo3DMask)
// Eingang 5
#define ParamFCB_CHAggKo4D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo4D)) & FCB_CHAggKo4DMask) >> FCB_CHAggKo4DShift)
// Eingang 6
#define ParamFCB_CHAggKo5D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo5D)) & FCB_CHAggKo5DMask) >> FCB_CHAggKo5DShift)
// Eingang 7
#define ParamFCB_CHAggKo6D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo6D)) & FCB_CHAggKo6DMask) >> FCB_CHAggKo6DShift)
// Eingang 8
#define ParamFCB_CHAggKo7D                           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo7D)) & FCB_CHAggKo7DMask)
// Eingang 9
#define ParamFCB_CHAggKo8D                           ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo8D)) & FCB_CHAggKo8DMask) >> FCB_CHAggKo8DShift)
// Sendeverhalten
#define ParamFCB_CHAggBehavOut                       ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggBehavOut)) & FCB_CHAggBehavOutMask))
// Rundungsmodus
#define ParamFCB_CHAggOutputRounding                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggOutputRounding)) & FCB_CHAggOutputRoundingMask))
// Bei Überschreiten des Wertebereichs
#define ParamFCB_CHAggOutputOverflow                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggOutputOverflow)) & FCB_CHAggOutputOverflowMask) >> FCB_CHAggOutputOverflowShift)
// Wertetype / DPT
#define ParamFCB_CHAggInputDpt                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggInputDpt)))
// DPT Ausgang
#define ParamFCB_CHAggOutputDptEff                   (knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggOutputDptEff)))
// Gewicht Eingang 1
#define ParamFCB_CHAggKo0W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo0W)))
// Gewicht Eingang 2
#define ParamFCB_CHAggKo1W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo1W)))
// Gewicht Eingang 3
#define ParamFCB_CHAggKo2W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo2W)))
// Gewicht Eingang 4
#define ParamFCB_CHAggKo3W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo3W)))
// Gewicht Eingang 5
#define ParamFCB_CHAggKo4W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo4W)))
// Gewicht Eingang 6
#define ParamFCB_CHAggKo5W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo5W)))
// Gewicht Eingang 7
#define ParamFCB_CHAggKo6W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo6W)))
// Gewicht Eingang 8
#define ParamFCB_CHAggKo7W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo7W)))
// Gewicht Eingang 9
#define ParamFCB_CHAggKo8W                           ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHAggKo8W)))
// Start mit Zeit
#define ParamFCB_CHCountDownTimeStartKo              ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTimeStartKo)) & FCB_CHCountDownTimeStartKoMask) >> FCB_CHCountDownTimeStartKoShift)
// Ablaufzeit Einheit
#define ParamFCB_CHCountDownDelayBase                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownDelayBase)) & FCB_CHCountDownDelayBaseMask) >> FCB_CHCountDownDelayBaseShift)
// Ablaufzeit
#define ParamFCB_CHCountDownDelayTime                (knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownDelayTime)) & FCB_CHCountDownDelayTimeMask)
// Ablaufzeit (in Millisekunden)
#define ParamFCB_CHCountDownDelayTimeMS              (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownDelayTime))))
// Laufzeit Verringern / Erhöhen
#define ParamFCB_CHCountDownTimeOffset               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTimeOffset)) & FCB_CHCountDownTimeOffsetMask) >> FCB_CHCountDownTimeOffsetShift)
// Auslöser / Ende
#define ParamFCB_CHCountDownTrigger                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTrigger)) & FCB_CHCountDownTriggerMask)
// Standard
#define ParamFCB_CHCountDownTemplate                 (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplate)))
#define ParamFCB_CHCountDownTemplateStr              (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplate), FCB_CHCountDownTemplateLength))
// kleiner eine Stunde
#define ParamFCB_CHCountDownTemplate1h               (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1h)))
#define ParamFCB_CHCountDownTemplate1hStr            (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1h), FCB_CHCountDownTemplate1hLength))
// kleiner eine Minute
#define ParamFCB_CHCountDownTemplate1m               (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1m)))
#define ParamFCB_CHCountDownTemplate1mStr            (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplate1m), FCB_CHCountDownTemplate1mLength))
// Ende
#define ParamFCB_CHCountDownTemplateEnd              (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplateEnd)))
#define ParamFCB_CHCountDownTemplateEndStr           (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplateEnd), FCB_CHCountDownTemplateEndLength))
// Pause
#define ParamFCB_CHCountDownTextPause                (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTextPause)))
#define ParamFCB_CHCountDownTextPauseStr             (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTextPause), FCB_CHCountDownTextPauseLength))
// Läuft
#define ParamFCB_CHCountDownTextRun                  (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTextRun)))
#define ParamFCB_CHCountDownTextRunStr               (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTextRun), FCB_CHCountDownTextRunLength))
// Zähler
#define ParamFCB_CHCountDownCounterKo                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownCounterKo)) & FCB_CHCountDownCounterKoMask) >> FCB_CHCountDownCounterKoShift)
// Text
#define ParamFCB_CHCountDownTextKo                   ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownTextKo)) & FCB_CHCountDownTextKoMask) >> FCB_CHCountDownTextKoShift)
// Stopp
#define ParamFCB_CHCountDownTemplateStopp            (knx.paramData(FCB_ParamCalcIndex(FCB_CHCountDownTemplateStopp)))
#define ParamFCB_CHCountDownTemplateStoppStr         (knx.paramString(FCB_ParamCalcIndex(FCB_CHCountDownTemplateStopp), FCB_CHCountDownTemplateStoppLength))
// Maximalzeit Einheit
#define ParamFCB_CHCountDownMaxDelayBase             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHCountDownMaxDelayBase)) & FCB_CHCountDownMaxDelayBaseMask) >> FCB_CHCountDownMaxDelayBaseShift)
// Maximalzeit
#define ParamFCB_CHCountDownMaxDelayTime             (knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownMaxDelayTime)) & FCB_CHCountDownMaxDelayTimeMask)
// Maximalzeit (in Millisekunden)
#define ParamFCB_CHCountDownMaxDelayTimeMS           (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHCountDownMaxDelayTime))))
// Werttype
#define ParamFCB_CHMonitoringValueType               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringValueType)))
// Zeitüberwachung aktiv
#define ParamFCB_CHMonitoringWDEnabled               ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDEnabled)) & FCB_CHMonitoringWDEnabledMask))
// Watchdog Zeitbasis
#define ParamFCB_CHMonitoringWDTTimeoutDelayBase     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDTTimeoutDelayBase)) & FCB_CHMonitoringWDTTimeoutDelayBaseMask) >> FCB_CHMonitoringWDTTimeoutDelayBaseShift)
// Watchdog Zeit
#define ParamFCB_CHMonitoringWDTTimeoutDelayTime     (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDTTimeoutDelayTime)) & FCB_CHMonitoringWDTTimeoutDelayTimeMask)
// Watchdog Zeit (in Millisekunden)
#define ParamFCB_CHMonitoringWDTTimeoutDelayTimeMS   (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDTTimeoutDelayTime))))
// Verhalten bei Zeitüberschreitung
#define ParamFCB_CHMonitoringWDBehavior              ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDBehavior)) & FCB_CHMonitoringWDBehaviorMask) >> FCB_CHMonitoringWDBehaviorShift)
// Verhalten beim Start
#define ParamFCB_CHMonitoringStart                   ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringStart)) & FCB_CHMonitoringStartMask) >> FCB_CHMonitoringStartShift)
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt1                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt1)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt5                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt5)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt5001               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt5001)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt6                  ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt6)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt7                  (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt7)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt8                  ((int16_t)knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt8)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt9                  (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt9), Float_Enc_IEEE754Single))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt12                 (knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt12)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt13                 ((int32_t)knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt13)))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt14                 (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt14), Float_Enc_IEEE754Single))
// Ersatzwert
#define ParamFCB_CHMonitoringWDDpt16                 (knx.paramData(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt16)))
#define ParamFCB_CHMonitoringWDDpt16Str              (knx.paramString(FCB_ParamCalcIndex(FCB_CHMonitoringWDDpt16), FCB_CHMonitoringWDDpt16Length))
// Verhalten bei Wertunterschreitung
#define ParamFCB_CHMonitoringMin                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMin)) & FCB_CHMonitoringMinMask) >> FCB_CHMonitoringMinShift)
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt1                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt1)) & FCB_CHMonitoringMinDpt1Mask))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt5                 (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt5)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt5001              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt5001)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt6                 ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt6)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt7                 (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt7)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt8                 ((int16_t)knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt8)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt9                 (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt9), Float_Enc_IEEE754Single))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt12                (knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt12)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt13                ((int32_t)knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt13)))
// Minimaler zulässiger Wert
#define ParamFCB_CHMonitoringMinDpt14                (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMinDpt14), Float_Enc_IEEE754Single))
// Verhalten bei Wertüberschreitung
#define ParamFCB_CHMonitoringMax                     ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMax)) & FCB_CHMonitoringMaxMask) >> FCB_CHMonitoringMaxShift)
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt1                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt1)) & FCB_CHMonitoringMaxDpt1Mask))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt5                 (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt5)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt5001              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt5001)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt6                 ((int8_t)knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt6)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt7                 (knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt7)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt8                 ((int16_t)knx.paramWord(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt8)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt9                 (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt9), Float_Enc_IEEE754Single))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt12                (knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt12)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt13                ((int32_t)knx.paramInt(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt13)))
// Maximaler zulässiger Wert
#define ParamFCB_CHMonitoringMaxDpt14                (knx.paramFloat(FCB_ParamCalcIndex(FCB_CHMonitoringMaxDpt14), Float_Enc_IEEE754Single))
// Sendeverhalten
#define ParamFCB_CHMonitoringOutput                  ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHMonitoringOutput)) & FCB_CHMonitoringOutputMask) >> FCB_CHMonitoringOutputShift)
// Datentype
#define ParamFCB_CHSelectionValueType                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionValueType)))
// Anzahl und Typ der Auswahlen (mit gemeinsamen Auswahl-Eingang)
#define ParamFCB_CHSelectionType                     (knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionType)))
// Bei Umschaltung
#define ParamFCB_CHSelectionSwitching                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionSwitching)) & FCB_CHSelectionSwitchingMask) >> FCB_CHSelectionSwitchingShift)
// Auswahl Status Objekt
#define ParamFCB_CHSelectionStateOutput              ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHSelectionStateOutput)) & FCB_CHSelectionStateOutputMask))
// Blinker EIN Zeitbasis
#define ParamFCB_CHBlinkerOnDelayBase                ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOnDelayBase)) & FCB_CHBlinkerOnDelayBaseMask) >> FCB_CHBlinkerOnDelayBaseShift)
// Blinker EIN Zeit
#define ParamFCB_CHBlinkerOnDelayTime                (knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOnDelayTime)) & FCB_CHBlinkerOnDelayTimeMask)
// Blinker EIN Zeit (in Millisekunden)
#define ParamFCB_CHBlinkerOnDelayTimeMS              (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOnDelayTime))))
// Blinker AUS Zeitbasis
#define ParamFCB_CHBlinkerOffDelayBase               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOffDelayBase)) & FCB_CHBlinkerOffDelayBaseMask) >> FCB_CHBlinkerOffDelayBaseShift)
// Blinker AUS Zeit
#define ParamFCB_CHBlinkerOffDelayTime               (knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOffDelayTime)) & FCB_CHBlinkerOffDelayTimeMask)
// Blinker AUS Zeit (in Millisekunden)
#define ParamFCB_CHBlinkerOffDelayTimeMS             (paramDelay(knx.paramWord(FCB_ParamCalcIndex(FCB_CHBlinkerOffDelayTime))))
// Start
#define ParamFCB_CHBlinkerStart                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerStart)) & FCB_CHBlinkerStartMask) >> FCB_CHBlinkerStartShift)
// Ende
#define ParamFCB_CHBlinkerStop                       (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerStop)) & FCB_CHBlinkerStopMask)
// AUS Telegram am 'Start' Eingang
#define ParamFCB_CHBlinkerBreak                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerBreak)) & FCB_CHBlinkerBreakMask) >> FCB_CHBlinkerBreakShift)
// AUS Telegram am 'Start' Eingang
#define ParamFCB_CHBlinkerBreakWithoutBreak          ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerBreakWithoutBreak)) & FCB_CHBlinkerBreakWithoutBreakMask) >> FCB_CHBlinkerBreakWithoutBreakShift)
// Ausgang
#define ParamFCB_CHBlinkerOutputDpt                  (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOutputDpt)))
// Wert für EIN
#define ParamFCB_CHBlinkerOnPercentage               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOnPercentage)))
// Wert für AUS
#define ParamFCB_CHBlinkerOffPercentage              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerOffPercentage)))
// Anzahl der Blinkvorgänge
#define ParamFCB_CHBlinkerCount                      (knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerCount)))
// Objekt zum Starten mit Anzahl
#define ParamFCB_CHBlinkerStartAnzahl                ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHBlinkerStartAnzahl)) & FCB_CHBlinkerStartAnzahlMask))
// Format
#define ParamFCB_CHFormatString                      (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatString)))
#define ParamFCB_CHFormatStringStr                   (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatString), FCB_CHFormatStringLength))
// Textbaustein Aus
#define ParamFCB_CHFormatOff                         (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatOff)))
#define ParamFCB_CHFormatOffStr                      (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatOff), FCB_CHFormatOffLength))
// Textbaustein Ein
#define ParamFCB_CHFormatOn                          (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatOn)))
#define ParamFCB_CHFormatOnStr                       (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatOn), FCB_CHFormatOnLength))
// Tausendertrennzeichen
#define ParamFCB_CHFormatThousand                    (knx.paramData(FCB_ParamCalcIndex(FCB_CHFormatThousand)))
#define ParamFCB_CHFormatThousandStr                 (knx.paramString(FCB_ParamCalcIndex(FCB_CHFormatThousand), FCB_CHFormatThousandLength))
// Datentype
#define ParamFCB_CHFormatIn1                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn1)))
// Runden
#define ParamFCB_CHFormatRoundFloat1                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat1)) & FCB_CHFormatRoundFloat1Mask) >> FCB_CHFormatRoundFloat1Shift)
// Runden
#define ParamFCB_CHFormatRound1                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound1)) & FCB_CHFormatRound1Mask) >> FCB_CHFormatRound1Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_1                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_1)) & FCB_CHFCBFormatRound5_1Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces1              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces1)) & FCB_CHFormatDecimalPlaces1Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant1                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant1)) & FCB_CHFormatSignificant1Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma1             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma1)) & FCB_CHFormatFillupPrecomma1Mask) >> FCB_CHFormatFillupPrecomma1Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode1                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode1)) & FCB_CHFormatFillupMode1Mask) >> FCB_CHFormatFillupMode1Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma1           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma1)) & FCB_CHFormatFillupAfterComma1Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType1               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType1)) & FCB_CHFCBFormatRoundType1Mask) >> FCB_CHFCBFormatRoundType1Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength1               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength1)) & FCB_CHFormatFillupLength1Mask)
// Anzeige als
#define ParamFCB_CHFormatBit1                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit1)))
// Datentype
#define ParamFCB_CHFormatIn2                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn2)))
// Runden
#define ParamFCB_CHFormatRoundFloat2                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat2)) & FCB_CHFormatRoundFloat2Mask) >> FCB_CHFormatRoundFloat2Shift)
// Runden
#define ParamFCB_CHFormatRound2                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound2)) & FCB_CHFormatRound2Mask) >> FCB_CHFormatRound2Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_2                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_2)) & FCB_CHFCBFormatRound5_2Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces2              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces2)) & FCB_CHFormatDecimalPlaces2Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant2                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant2)) & FCB_CHFormatSignificant2Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma2             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma2)) & FCB_CHFormatFillupPrecomma2Mask) >> FCB_CHFormatFillupPrecomma2Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode2                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode2)) & FCB_CHFormatFillupMode2Mask) >> FCB_CHFormatFillupMode2Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma2           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma2)) & FCB_CHFormatFillupAfterComma2Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType2               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType2)) & FCB_CHFCBFormatRoundType2Mask) >> FCB_CHFCBFormatRoundType2Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength2               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength2)) & FCB_CHFormatFillupLength2Mask)
// Anzeige als
#define ParamFCB_CHFormatBit2                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit2)))
// Datentype
#define ParamFCB_CHFormatIn3                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn3)))
// Runden
#define ParamFCB_CHFormatRoundFloat3                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat3)) & FCB_CHFormatRoundFloat3Mask) >> FCB_CHFormatRoundFloat3Shift)
// Runden
#define ParamFCB_CHFormatRound3                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound3)) & FCB_CHFormatRound3Mask) >> FCB_CHFormatRound3Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_3                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_3)) & FCB_CHFCBFormatRound5_3Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces3              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces3)) & FCB_CHFormatDecimalPlaces3Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant3                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant3)) & FCB_CHFormatSignificant3Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma3             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma3)) & FCB_CHFormatFillupPrecomma3Mask) >> FCB_CHFormatFillupPrecomma3Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode3                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode3)) & FCB_CHFormatFillupMode3Mask) >> FCB_CHFormatFillupMode3Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma3           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma3)) & FCB_CHFormatFillupAfterComma3Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType3               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType3)) & FCB_CHFCBFormatRoundType3Mask) >> FCB_CHFCBFormatRoundType3Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength3               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength3)) & FCB_CHFormatFillupLength3Mask)
// Anzeige als
#define ParamFCB_CHFormatBit3                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit3)))
// Datentype
#define ParamFCB_CHFormatIn4                         (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatIn4)))
// Runden
#define ParamFCB_CHFormatRoundFloat4                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRoundFloat4)) & FCB_CHFormatRoundFloat4Mask) >> FCB_CHFormatRoundFloat4Shift)
// Runden
#define ParamFCB_CHFormatRound4                      ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatRound4)) & FCB_CHFormatRound4Mask) >> FCB_CHFormatRound4Shift)
// Auf 5 Runden
#define ParamFCB_CHFCBFormatRound5_4                 ((bool)(knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRound5_4)) & FCB_CHFCBFormatRound5_4Mask))
// Stellen
#define ParamFCB_CHFormatDecimalPlaces4              (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatDecimalPlaces4)) & FCB_CHFormatDecimalPlaces4Mask)
// Stellenanzahl
#define ParamFCB_CHFormatSignificant4                (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatSignificant4)) & FCB_CHFormatSignificant4Mask)
// Auffüllen
#define ParamFCB_CHFormatFillupPrecomma4             ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupPrecomma4)) & FCB_CHFormatFillupPrecomma4Mask) >> FCB_CHFormatFillupPrecomma4Shift)
// Auffüllen
#define ParamFCB_CHFormatFillupMode4                 ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupMode4)) & FCB_CHFormatFillupMode4Mask) >> FCB_CHFormatFillupMode4Shift)
// Auffüllen nach Komma
#define ParamFCB_CHFormatFillupAfterComma4           (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupAfterComma4)) & FCB_CHFormatFillupAfterComma4Mask)
// Rundungsart
#define ParamFCB_CHFCBFormatRoundType4               ((knx.paramByte(FCB_ParamCalcIndex(FCB_CHFCBFormatRoundType4)) & FCB_CHFCBFormatRoundType4Mask) >> FCB_CHFCBFormatRoundType4Shift)
// Stellen
#define ParamFCB_CHFormatFillupLength4               (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatFillupLength4)) & FCB_CHFormatFillupLength4Mask)
// Anzeige als
#define ParamFCB_CHFormatBit4                        (knx.paramByte(FCB_ParamCalcIndex(FCB_CHFormatBit4)))

// deprecated
#define FCB_KoOffset 1220

// Communication objects per channel (multiple occurrence)
#define FCB_KoBlockOffset 1220
#define FCB_KoBlockSize 10

#define FCB_KoCalcNumber(index) (index + FCB_KoBlockOffset + _channelIndex * FCB_KoBlockSize)
#define FCB_KoCalcIndex(number) ((number >= FCB_KoCalcNumber(0) && number < FCB_KoCalcNumber(FCB_KoBlockSize)) ? (number - FCB_KoBlockOffset) % FCB_KoBlockSize : -1)
#define FCB_KoCalcChannel(number) ((number >= FCB_KoBlockOffset && number < FCB_KoBlockOffset + FCB_ChannelCount * FCB_KoBlockSize) ? (number - FCB_KoBlockOffset) / FCB_KoBlockSize : -1)

#define FCB_KoCHKO0 0
#define FCB_KoCHKO1 1
#define FCB_KoCHKO2 2
#define FCB_KoCHKO3 3
#define FCB_KoCHKO4 4
#define FCB_KoCHKO5 5
#define FCB_KoCHKO6 6
#define FCB_KoCHKO7 7
#define FCB_KoCHKO8 8
#define FCB_KoCHKO9 9

// 
#define KoFCB_CHKO0                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO0)))
// 
#define KoFCB_CHKO1                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO1)))
// 
#define KoFCB_CHKO2                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO2)))
// 
#define KoFCB_CHKO3                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO3)))
// 
#define KoFCB_CHKO4                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO4)))
// 
#define KoFCB_CHKO5                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO5)))
// 
#define KoFCB_CHKO6                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO6)))
// 
#define KoFCB_CHKO7                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO7)))
// 
#define KoFCB_CHKO8                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO8)))
// 
#define KoFCB_CHKO9                               (knx.getGroupObject(FCB_KoCalcNumber(FCB_KoCHKO9)))



// Header generation for Module 'BASE_KommentarModule'

#define BASE_KommentarModuleCount 0
#define BASE_KommentarModuleModuleParamSize 0
#define BASE_KommentarModuleSubmodulesParamSize 0
#define BASE_KommentarModuleParamSize 0
#define BASE_KommentarModuleParamOffset 21601
#define BASE_KommentarModuleCalcIndex(index, m1) (index + BASE_KommentarModuleParamOffset + _channelIndex * BASE_KommentarModuleCount * BASE_KommentarModuleParamSize + m1 * BASE_KommentarModuleParamSize)




// enumeration types
enum class PT_PirSensor
{
    None = 0,
    Digital = 1,
    Analog = 2
};

enum class PT_OutputType
{
    Inaktiv = 0,
    Schalten = 1,
    Wert = 2,
    Szene = 3,
    Dimmen = 4
};

enum class PT_OutputFilterPM
{
    nichts = 0,
    nur_EIN = 1,
    nur_AUS = 2,
    EIN_und_AUS = 3
};

enum class PT_ChannelActive
{
    Inaktiv = 0,
    Aktiv = 1,
    Funktionslos = 2
};

enum class PT_PMLock
{
    nichts_gesendet = 0,
    AUS_gesendet = 1,
    EIN_gesendet = 2,
    Aktueller_Zustand_gesendet = 3
};

enum class PT_SceneAction
{
    keine_Aktion = 0,
    aendert_Helligkeit_im_Raum = 1,
    Automatik_uebersteuern_mit_AUS = 2,
    Automatik_uebersteuern_mit_EIN = 3,
    Manuell_uebersteuern_mit_AUS = 4,
    Manuell_uebersteuern_mit_EIN = 5,
    Manuell_aktivieren = 24,
    Manuell_deaktivieren = 25,
    Sperren_und_AUS_senden = 6,
    Sperren_und_EIN_senden = 7,
    Sperren_und_nichts_senden = 8,
    Sperre_aufheben_und_nichts_senden = 10,
    Sperre_aufheben_und_EIN_senden = 11,
    Sperre_aufheben_und_AUS_senden = 12,
    Sperre_aufheben_und_Zustand_senden = 9,
    Raum_verlassen = 14,
    Reset_ausloesen = 15,
    Zur_Tagesphase_1_wechseln = 16,
    Zur_Tagesphase_2_wechseln = 17,
    Zur_Tagesphase_3_wechseln = 18,
    Zur_Tagesphase_4_wechseln = 19,
    Zur_Tagesphase_1_sofort_wechseln = 20,
    Zur_Tagesphase_2_sofort_wechseln = 21,
    Zur_Tagesphase_3_sofort_wechseln = 22,
    Zur_Tagesphase_4_sofort_wechseln = 23
};

enum class PT_KeyCount
{
    Eintastenbedienung = 0,
    Zweitastenbedienung = 1
};

enum class PT_LeaveRoomMode
{
    Raum_verlassen_inaktiv = 0,
    Totzeit = 1,
    Totzeit_Reset = 2,
    Bewegung_Totzeit = 3,
    Bewegung_Totzeit_Reset = 4
};

enum class PT_Logic
{
    AUS = 0,
    UND = 1,
    ODER = 2,
    EXOR = 3,
    TOR = 4,
    SCHALTER = 6,
    ZEITSCHALTUHR = 5
};

enum class PT_Calculate
{
    Invalid = 0,
    Valid = 1
};

enum class PT_GateTrigger
{
    None = 0,
    Off = 1,
    On = 2,
    Input = 3
};

enum class PT_LockTrigger
{
    None = 0,
    Off = 1,
    On = 2,
    Value = 3
};

enum class PT_LockResetQueue
{
    None = 0,
    ResetAfterLock = 1,
    ResetAfterUnlock = 2
};

enum class PT_InputEnable
{
    Inactive = 0,
    ActiveNormal = 1,
    ActiveInverted = 2
};

enum class PT_InputConv
{
    Wertintervall = 0,
    Differenzintervall = 1,
    Hysterese = 2,
    Differenzhysterese = 3,
    Einzelwerte = 4,
    Konstante = 5,
    Eingangswert = 6,
    Trigger = 7
};

enum class PT_LogicDpt
{
    DPT_1 = 0,
    DPT_2 = 1,
    DPT_3 = 17,
    DPT_5 = 2,
    DPT_5001 = 3,
    DPT_6 = 4,
    DPT_7 = 5,
    DPT_8 = 6,
    DPT_9 = 7,
    DPT_12 = 13,
    DPT_13 = 14,
    DPT_14 = 15,
    DPT_16 = 8,
    DPT_17 = 9,
    DPT_232 = 10
};

enum class PT_InputDefault
{
    None = 0,
    Bus = 1,
    Off = 2,
    On = 3
};

enum class PT_OnOffRepeat
{
    Verzoegerung_bleibt_bestehen = 0,
    Verzoegerung_wird_verlaengert = 1,
    Sofort_schalten_ohne_Verzoegerung = 2
};

enum class PT_OnOffReset
{
    Verzoegerung_bleibt_bestehen = 0,
    Verzoegerung_beenden_ohne_zu_schalten = 1
};

enum class PT_OutputFilter
{
    Alle_Wiederholungen_durchlassen = 0,
    Nur_EIN_Wiederholungen_durchlassen = 1,
    Nur_AUS_Wiederholungen_durchlassen = 2,
    Keine_Wiederholungen_durchlassen = 3
};

enum class PT_SendOnChange
{
    Alle_Werte_senden = 0,
    Nur_geaenderte_Werte_senden = 1
};

enum class PT_OutputSend
{
    None = 0,
    Constant = 1,
    ValueInput1 = 2,
    ValueInput2 = 3,
    OtherKo = 9,
    Function = 8,
    ReadRequest = 4,
    RestartDevice = 5,
    StatusLed = 7
};

enum class PT_YearDay
{
    Tagesschaltuhr = 0,
    Jahresschaltuhr = 1,
    Tagesschaltuhr_verbunden = 2,
    Jahresschaltuhr_verbunden = 3
};

enum class PT_Holiday
{
    Feiertage_nicht_beachten = 0,
    An_Feiertagen_nicht_schalten = 1,
    Nur_an_Feiertagen_schalten = 2,
    Feiertage_wie_Sonntage_behandeln = 3
};

enum class PT_Vacation
{
    Urlaub_nicht_beachten = 0,
    Bei_Urlaub_nicht_schalten = 1,
    Nur_bei_Urlaub_schalten = 2,
    Urlaub_wie_Sonntag_behandeln = 3
};

enum class PT_DuskDawn
{
    Inactive = 0,
    PointInTime = 1,
    Sunrise_Plus = 4,
    Sunrise_Minus = 5,
    Sunrise_Earliest = 6,
    Sunrise_Latest = 7,
    Sunrise_DegreeUp = 12,
    Sunrise_DegreeDown = 14,
    Sunset_Plus = 8,
    Sunset_Minus = 9,
    Sunset_Earliest = 10,
    Sunset_Latest = 11,
    Sunset_DegreeUp = 13,
    Sunset_DegreeDown = 15
};

enum class PT_KORelInput
{
    None = 0,
    Absolute = 1,
    Relative = 2,
    Bitmask = 3
};

enum class PT_StatusLedEffect
{
    Aus = 0,
    Ein = 1,
    Blinken = 2,
    Pulsieren = 3,
    Aufblitzen = 4
};

enum class PT_InternalInputType
{
    Anderen_Logikkanal = 0,
    Statuskanal = 1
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
