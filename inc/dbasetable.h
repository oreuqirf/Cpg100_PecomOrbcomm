/******************** (C) COPYRIGHT 2008 ISISA *********************************
* File Name          : dBaseTable.h
* Author             : FRiq
* Version            : V0.0.1
* Date               : 12/11/2008
* Description        : Function Prototypes
********************************************************************************
* THE PRESENT  FIRMWARE  WHICH IS  FOR  GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
* WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE TIME.
* AS  A RESULT, STMICROELECTRONICS  SHALL  NOT BE HELD  LIABLE  FOR  ANY DIRECT,
* INDIRECT OR CONSEQUENTIAL  DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE
* CONTENT OF  SUCH  FIRMWARE  AND/OR THE USE MADE BY CUSTOMERS  OF THE  CODING
* INFORMATION CONTAINED  HEREIN IN CONNECTION WITH THEIR PRODUCTS.
*******************************************************************************/

void dbasetable_Upload(void);
void dbasetable_Download(void);
void dbasetable_Outputs(void);
void dbasetable_ShowConfig(void);
void dbasetable_SetManufacturerConfig(void);

// Addresses

#define COMMAND_ADD        0
#define CONFIG_BITS_ADD    0

#define MODBUS_ID_ADD      1

#define DI_ADD             2
#define DI_STATUS_0_ADD    3
#define DI_STATUS_1_ADD    4

#define DO_ADD             5
#define DO_STATUS_0_ADD    6
#define DO_STATUS_1_ADD    7

#define PI_FREC_0_ADD      8
#define PI_ACCUM_0_ADD     9
#define PI_FREC_1_ADD     11
#define PI_ACCUM_1_ADD    12
#define PI_FREC_2_ADD     14
#define PI_ACCUM_2_ADD    15
#define PI_FREC_3_ADD     17
#define PI_ACCUM_3_ADD    18

#define AI_ADJ_0_ADD      20
#define AI_ADJ_1_ADD      21
#define AI_ADJ_2_ADD      22
#define AI_ADJ_3_ADD      23
#define AI_ADJ_4_ADD      24
#define AI_ADJ_5_ADD      25
#define AI_ADJ_6_ADD      26
#define AI_ADJ_7_ADD      27
#define AI_ADJ_8_ADD      28

#define AO_ADJ_0_ADD      29
#define AO_ADJ_1_ADD      30

#define RTC_YEAR_ADD      31
#define RTC_MONTH_ADD     32
#define RTC_DAY_ADD       33
#define RTC_HOUR_ADD      34
#define RTC_MIN_ADD       35
#define RTC_SEC_ADD       36

#define PI_ACCUM_PRESET_0_ADD  37
#define PI_ACCUM_PRESET_1_ADD  39
#define PI_ACCUM_PRESET_2_ADD  41
#define PI_ACCUM_PRESET_3_ADD  43

#define AI_RAW_0_ADD          45
#define AI_RAWMIN_0_ADD       46
#define AI_RAWMAX_0_ADD       47
#define AI_DAMPING_0_ADD      48

#define AI_RAW_1_ADD          50
#define AI_RAW_2_ADD          55
#define AI_RAW_3_ADD          60
#define AI_RAW_4_ADD          65
#define AI_RAW_5_ADD          70
#define AI_RAW_6_ADD          75
#define AI_RAW_7_ADD          80
#define AI_RAW_8_ADD          85

#define AO_RAW_0_ADD          90
#define AO_RAWMIN_0_ADD       91
#define AO_RAWMAX_0_ADD       92
#define AO_DAMPING_0_ADD      93

#define AO_RAW_1_ADD          95
#define AO_RAWMIN_1_ADD       96
#define AO_RAWMAX_1_ADD       97
#define AO_DAMPING_1_ADD      98

#define RTC_PRESET_YEAR_ADD   100
#define RTC_PRESET_MONTH_ADD  101
#define RTC_PRESET_DAY_ADD    102
#define RTC_PRESET_HOUR_ADD   103
#define RTC_PRESET_MIN_ADD    104
#define RTC_PRESET_SEC_ADD    105

#define PI_Kt_0_ADD           110
#define PI_Kv_0_ADD           112
#define PI_FLOW_0_ADD         114
#define PI_VOLUME_0_ADD       116
#define PI_SETPOINTLO_0_ADD   118
#define PI_SETPOINTHI_0_ADD   120
#define PI_DEATHBAND_0_ADD    122
#define PI_ENGUNIT_0_ADD      124
#define PI_STATUS_0_ADD       126

#define PI_Kt_1_ADD           130
#define PI_Kt_2_ADD           150
#define PI_Kt_3_ADD           170
#define PI_Kv_4_ADD           190

#define AI_EUMIN_0_ADD        210
#define AI_EUMAX_0_ADD        212
#define AI_EUVALUE_0_ADD      214
#define AI_SETPOINTLO_0_ADD   216
#define AI_SETPOINTHI_0_ADD   218
#define AI_DEATHBAND_0_ADD    220
#define AI_ENGUNIT_0_ADD      222
#define AI_STATUS_0_ADD       224

#define AI_EUMIN_1_ADD        230
#define AI_EUMIN_2_ADD        250
#define AI_EUMIN_3_ADD        270
#define AI_EUMIN_4_ADD        290
#define AI_EUMIN_5_ADD        310
#define AI_EUMIN_6_ADD        330
#define AI_EUMIN_7_ADD        350
#define AI_EUMIN_8_ADD        370

#define AO_EUMIN_0_ADD        390
#define AO_EUMAX_0_ADD        392
#define AO_EUVALUE_0_ADD      394
#define AO_SETPOINTLO_0_ADD   396
#define AO_SETPOINTHI_0_ADD   398
#define AO_DEATHBAND_0_ADD    400
#define AO_ENGUNIT_0_ADD      402
#define AO_STATUS_0_ADD       404

#define AO_EUMIN_1_ADD        410
#define AO_EUMAX_1_ADD        412
#define AO_EUVALUE_1_ADD      414
#define AO_SETPOINTLO_1_ADD   416
#define AO_SETPOINTHI_1_ADD   418
#define AO_DEATHBAND_1_ADD    420
#define AO_ENGUNIT_1_ADD      422
#define AO_STATUS_1_ADD       424


#define LVL_LEVEL_ADD         500
#define LVL_TEMPERATURE_ADD   502
#define LVL_ANALOG_0_ADD      504
#define LVL_ANALOG_1_ADD      506
#define LVL_ANALOG_2_ADD      508
#define LVL_ANALOG_3_ADD      510
#define LVL_DIGITAL_ADD       512
#define LVL_STATUS_ADD        514

#define GPS_YEAR_ADD		  516
#define GPS_MONTH_ADD		  517
#define GPS_DAY_ADD  		  518
#define GPS_HOUR_ADD		  519
#define GPS_MIN_ADD		  	  520
#define GPS_SEC_ADD  		  521
#define GPS_VALID_ADD  		  522
#define GPS_LATITUDE_ADD	  524
#define GPS_LONGITUDE_ADD	  526



// ZONA DE SOLO LECTURA
#define FIRMWARE_REV_ADD        0
#define MANUFACTURER_YEAR_ADD   1
#define MANUFACTURER_MONTH_ADD  2
#define MANUFACTURER_DAY_ADD    3


/******************* (C) COPYRIGHT 2008 ISI SA *****END OF FILE*****************/
