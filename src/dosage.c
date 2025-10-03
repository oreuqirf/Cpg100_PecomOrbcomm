/*
 * dosage.c
 *
 *  Created on: 2 de nov. de 2022
 *      Author: friq
 */



/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

#include "dosage.h"
#include "sat_mssg.h"
#include "satellite.h"
#include "calendar.h"
#include "configuration.h"
#include "analog.h"
#include "level.h"


/* Private define ------------------------------------------------------------*/

#define _DOSAGE_PRINT_

#define _DOSAGE_REGISTRATION_TIMEOUT_      2000
#define _DOSAGE_GPS_TIMEOUT_              30000
#define _DOSAGE_TIMETOSEND_TIMEOUT_        3000
#define _DOSAGE_SEND_TIMEOUT_              1000
#define _DOSAGE_TIMETOACK_TIMEOUT_          500
#define _DOSAGE_ACK_TIMEOUT_                500
#define _DOSAGE_GPSCMD_TIMEOUT_           18000
#define _DOSAGE_UTC_TIMEOUT_                300
#define _DOSAGE_METRICS_TIMEOUT_            300
#define _DOSAGE_SATCONTROL_TIMEOUT_         300
#define _DOSAGE_TOMOBILE_TIMEOUT_          3000
#define _DOSAGE_SENSOR_ADC_CAL_              50
#define _DOSAGE_SENSOR_TIMEOUT_             500
#define _DOSAGE_MAINTENANCE_TIMEOUT_      30000


#define _DEBUG_SET_  1
#define _DEBUG_CLR_  0

/* Private macro -------------------------------------------------------------*/

/* Private enumeration -------------------------------------------------------*/

typedef enum {
	MODEM_INIT_status,
	MODEM_REGISTRATION_status,
	MODEM_SEND_status,
	MODEM_POWEROFF_status,
	}modem_status_Enum;

typedef enum {
   DOSAGE_INIT_st = 1,
   DOSAGE_SLEEP_st,
   DOSAGE_GOTOSLEEP_st,
   DOSAGE_REGISTRATION_st,
   DOSAGE_WAITREGISTRATION_st,
   DOSAGE_DELALL_st,
   DOSAGE_WAITDELALL_st,
   DOSAGE_NEXTTIMETOSEND_st,
   DOSAGE_CHECKTIMETOSEND_st,
   DOSAGE_SATCONTROL_st,
   DOSAGE_WAITSATCONTROL_st,
   DOSAGE_UTC_st,
   DOSAGE_WAITUTC_st,
   DOSAGE_METRICS_st,
   DOSAGE_WAITMETRICS_st,
   DOSAGE_SEND_st,
   DOSAGE_WAITSEND_st,
   DOSAGE_NEXTMSSGTOSEND_st,
   DOSAGE_TIMETOACK_st,
   DOSAGE_ACK_MSSGINC_st,
   DOSAGE_ACK_MSSGSTATUS_st,
   DOSAGE_ACK_st,
   DOSAGE_WAITACK_st,
   DOSAGE_AFTER_st,
   DOSAGE_WAITAFTER_st,
   DOSAGE_GPS_st,
   DOSAGE_WAITGPS_st,
   DOSAGE_MSSGGPS_st,
   DOSAGE_TOMOBILE_st,
   DOSAGE_WAITTOMOBILE_st,
   DOSAGE_MODEMPOWEROFF_st,
   DOSAGE_SENSORINIT_st,
   DOSAGE_SENSORCAL_st,
   DOSAGE_SENSORACQ_st,
   DOSAGE_IOINIT_st,
   DOSAGE_IOCAL_st,
   DOSAGE_IOACQ_st,
   DOSAGE_SETMAINTENANCE_st,
   DOSAGE_CALMAINTENANCE_st,
   DOSAGE_MAINTENANCE_st,
}dosage_Enum;


/* Private typedef -----------------------------------------------------------*/



typedef struct {
	dosage_Enum state;
	uint32_t hundredth;
	uint32_t old_hundredth;
	uint32_t delta_h;
	uint32_t timeout;
	uint32_t gps_timeout;
	uint32_t send_timeout;
	uint32_t ack_timeout;
	uint32_t flag;
	uint32_t rtcwakeup_flag;
	calendar_date_time_TypeDef _time;
	calendar_date_time_TypeDef modem_utc;
	uint32_t command_retries;
	uint32_t actual_seconds_counter;
	uint32_t old_seconds_counter;
	uint32_t tomobile_mssg_timeout;
	uint32_t registration_timeout;
	uint32_t modempoweroff_timeout;
	uint32_t frommobileack_timeout;
	uint32_t frommobileack_flag;
	uint32_t fixedmodeenabled_flag;
	uint32_t debugprint_flag;
	uint32_t sleep_counter;
	uint32_t loop_counter;
	uint32_t previous_seconds[10];
	uint32_t seconds;
	uint32_t remainder_seconds;
	 int32_t ret;
	uint32_t lastmessage_seconds;
	uint32_t nextmessage_seconds;
	uint32_t nextmessage_overflow;
	modem_status_Enum modem_status;
	uint32_t maintenance_timeout;
	uint32_t message_number;
	uint32_t message_ack_number;
	char     message_name[8];
	int32_t  message_state;
	}dosage_machine_typeDef;


/* Private variables ---------------------------------------------------------*/

dosage_machine_typeDef dosage_m;
dosage_config_typeDef  dosage_cfg;

const char firmware_version[9] = {'R','1','.','0','2','4','0','6','\0'};

/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

void sprintf_Float(char * buffer, float f, int digits);

/* Private functions ---------------------------------------------------------*/


void
dosage_SetDebugPrint(uint32_t flag)
{
	dosage_m.debugprint_flag = flag;
}

uint32_t
dosage_GetDebugPrint(void)
{
	return(dosage_m.debugprint_flag);
}


void
dosage_ManufacturerConfiguration(void)
{
	// mode periodic
	dosage_cfg.mode = 2;
	// minutes
	dosage_cfg.period_to_send = 60;

	// fixed times
	dosage_cfg.fixed[0].hour = 4;
	dosage_cfg.fixed[0].min  = 0;
	dosage_cfg.fixed[1].hour = 8;
	dosage_cfg.fixed[1].min  = 0;
	dosage_cfg.fixed[2].hour = 12;
	dosage_cfg.fixed[2].min  = 0;
	dosage_cfg.fixed[3].hour = 16;
	dosage_cfg.fixed[3].min  = 0;
	dosage_cfg.fixed[4].hour = 20;
	dosage_cfg.fixed[4].min  = 0;

}



dosage_config_typeDef *
dosage_GetCfgPointer(void)
{
	return(&dosage_cfg);
}

uint16_t
dosage_GetCfgMode(void)
{
	return(dosage_cfg.mode);
}

uint16_t
dosage_GetCfgPeriod(void)
{
	return(dosage_cfg.period_to_send);
}

void
dosage_GetCfgFixed(uint8_t ch, uint8_t * hour, uint8_t * min)
{
	// no more than 5 fixed times
	if(ch>4){
		ch = 4;
		}
	// return
	*hour = dosage_cfg.fixed[ch].hour;
	*min  = dosage_cfg.fixed[ch].min;
}


void
dosage_IncrementSleepCounter(void)
{
	dosage_m.sleep_counter++;
}

void
dosage_SetPreviousSeconds(uint32_t secs)
{
	dosage_m.previous_seconds[dosage_m.sleep_counter] = secs;
}


// Set RTC WakeUp Flag
void
dosage_SetRTCWakeUpFlag(void)
{
	dosage_m.rtcwakeup_flag = 1;
}


int32_t
dosage_CommandParser(uint8_t * array)
{
uint32_t i;
uint32_t tmpi;
level_pd_typeDef * lvl_ptr;


	// skip fist character MIN
	array++;

	// mode fixed time
	if(*array == 0x01){

		// Fixed Hour Mode
		dosage_cfg.mode = 1;

		// skip mode
		array++;

		for(i=0;i<5;i++){

			if(*array < 24){
				dosage_cfg.fixed[i].hour = *array;
				}else{
				dosage_cfg.fixed[i].hour = 24;
				}

			// skip hour
			array++;

			if(*array < 60){
				dosage_cfg.fixed[i].min = *array;
				}else{
				dosage_cfg.fixed[i].min = 0;
				}

			// skip minutes
			array++;

			}

		return(1);

		}

	// mode period
	if(*array == 0x02){

		// Periodic Mode
		dosage_cfg.mode = 2;

		// skip mode
		array++;

		dosage_cfg.period_to_send = *array;

		// skip high nibble
		array++;

		dosage_cfg.period_to_send *= 256;
		dosage_cfg.period_to_send |= *array;

		if(dosage_cfg.period_to_send>1440){
			dosage_cfg.period_to_send = 1440;
			}

		return(2);

	}


	// read level config
	if(*array == 0x03){

		return(3);

	}


	// config
	if(*array == 0x04){

		// skip mode
		array++;

		// ptr to level config
		lvl_ptr = level_pd_GetLevelPtr();

		// raw min high byte
		tmpi = *array;
		// skip high byte
		array++;
		// high
		tmpi *= 256;
		// raw min low byte
		tmpi += *array;
		// skip low byte
		array++;
		// raw min
		lvl_ptr->rawmin = tmpi;

		// raw max high byte
		tmpi = *array;
		// skip high byte
		array++;
		// high
		tmpi *= 256;
		// raw max low byte
		tmpi += *array;
		// skip low byte
		array++;
		// raw max
		lvl_ptr->rawmax = tmpi;

		// eu min high high byte
		tmpi = *array;
		// next
		array++;
		// shift
		tmpi *= 256;

		// eu min high low byte
		tmpi += *array;
		// next
		array++;
		// shift
		tmpi *= 256;

		// eu min low high byte
		tmpi += *array;
		// next
		array++;
		// shift
		tmpi *= 256;

		// eu min low low byte
		tmpi += *array;
		// next
		array++;

		// eu min
		lvl_ptr->eumin = tmpi;


		// eu max high high byte
		tmpi = *array;
		// next
		array++;
		// shift
		tmpi *= 256;

		// eu max high low byte
		tmpi += *array;
		// next
		array++;
		// shift
		tmpi *= 256;

		// eu max low high byte
		tmpi += *array;
		// next
		array++;
		// shift
		tmpi *= 256;

		// eu max low low byte
		tmpi += *array;

		// eu max
		lvl_ptr->eumax = tmpi;	// read level config

		return(4);
		}


	// Get Report
	if(*array == 0x05){
		// skip
		array++;

		// report 1
		if(*array == 0x01){
			return(5);
			}
		// report 2
		if(*array == 0x02){
			return(6);
			}
		// configuration mode
		if(*array == 0x03){
			return(7);
			}
		// firmware version
		if(*array == 0x04){
			return(8);
			}
		// Get I/O
		if(*array == 0x05){
			return(9);
			}
		}

	return(-1);

}

uint32_t
dosage_GetDeltaTime(void)
{
	// reset delta time
	dosage_m.delta_h = 0;
	// Hundred Counter
	dosage_m.hundredth = hw_tim_GetHundredthCounter();
	// new hundredth
	if(dosage_m.hundredth > dosage_m.old_hundredth){
		dosage_m.delta_h = dosage_m.hundredth - dosage_m.old_hundredth;
		}
	// new hundredth
	if(dosage_m.old_hundredth > dosage_m.hundredth){
		dosage_m.delta_h = (0x80000000 + dosage_m.hundredth) - dosage_m.old_hundredth;
		}
	// update old counter
	dosage_m.old_hundredth   = dosage_m.hundredth;

	return(dosage_m.delta_h);
}


void
dosage_DeleteAllFromMobileCommand(void)
{
	// DELETE ALL FROM MOBILE COMMAND
	satellite_SetCommand(SAT_DELALL_cmmnd);
	satellite_ResetFlag(SAT_DELALL_flag);
}


void
dosage_GPSUpdateCommand(void)
{
	// GPS COMMAND
	satellite_SetCommand(SAT_GPS_cmmnd);
	satellite_ResetFlag(SAT_GPS_flag);
}

void
dosage_SendMessageCommand(void)
{
	// update RTC
	hw_rtc_UpdateDateAndTime();
	// calendar RTC
	calendar_GetDateAndTime(&dosage_m._time);

	// Delete all messages
	satmssg_DeleteAllMssg();

	// Build message payload type = 2
	satmssg_BuildMessage2(&dosage_m._time);
	// increment message number
	dosage_m.message_number++;
	if(dosage_m.message_number>9999){
		dosage_m.message_number=0;
		}
	// Copy message
	satmssg_CopyMssg(dosage_m.message_number);

	// SEND COMMAND
	satellite_SetCommand(SAT_SEND_cmmnd);
	satellite_ResetFlag(SAT_SEND_flag);
}

void
dosage_AcknowledgeCommand(void)
{
int32_t i;
mssg_status_Enum mssg_status;

	for(i=0;i<8;i++){
		// Get Message Status
		mssg_status = satmssg_GetMssgStatusByIndex(i);

		if(mssg_status == MSSG_SENT){
			satmssg_GetMssgName(dosage_m.message_name,i);
			break;
			}
		}

	// Acknowledge COMMAND
	satellite_SetCommand(SAT_ACK_cmmnd);
	satellite_ResetFlag(SAT_ACK_flag);
}

void
dosage_MetricsCommand(void)
{
	// QoS COMMAND
	satellite_SetCommand(SAT_METRICS_cmmnd);
	satellite_ResetFlag(SAT_METRICS_flag);
}

void
dosage_ModemRegistrationCommand(void)
{
	// REGISTRATION COMMAND
	satellite_SetCommand(SAT_REGISTRATION_cmmnd);
	satellite_ResetFlag(SAT_REGISTRATION_flag);
}

void
dosage_ResetMaintenanceTimeout(void)
{
	dosage_m.maintenance_timeout = _DOSAGE_SENSOR_ADC_CAL_+1;
}

void
dosage_LogoutMaintenance(void)
{
	dosage_m.maintenance_timeout = _DOSAGE_MAINTENANCE_TIMEOUT_+1;
}

char *
dosage_GetMssgName(void)
{
	return(dosage_m.message_name);
}


void
dosage_Machine(void)
{
USART_InitTypeDef USART_InitStructure;
char dosage_buffer[256];
mssg_status_Enum mssg_status;
uint16_t status;
uint32_t tmp;
uint8_t * ptr8;
uint32_t i;
level_pd_typeDef * lvl_pd_p;


	void hw_io_WatchDogUpdate(void);
	hw_io_WatchDogUpdate();


	switch(dosage_m.state){

	case DOSAGE_INIT_st:
		// Reset
		dosage_m.state = DOSAGE_INIT_st;

		// Reset sleep counter
		dosage_m.sleep_counter   = 0;
		dosage_m.loop_counter    = 0;

		// reset command retries
		dosage_m.command_retries = 0;

		// Actual seconds
		dosage_m.actual_seconds_counter = RTC_GetCounter();
		dosage_m.old_seconds_counter    = dosage_m.actual_seconds_counter;
		// Reset ToMobile Seconds Counter Limit
		dosage_m.tomobile_mssg_timeout  = 0;
		// Reset Registration Seconds Counter Limit
		dosage_m.registration_timeout   = 0;
		// Reset PowerOff Seconds Counter Limit
		dosage_m.modempoweroff_timeout  = 0;
		// Reset Modem status
		dosage_m.modem_status = MODEM_INIT_status;
		// Reset Fixed Mode Enabled flag
		dosage_m.fixedmodeenabled_flag  = 1;


		// Enable Modem Power Supply
		hw_io_ModemPowerPinConfiguration();
		hw_io_ModemPowerPinAction(MODEMPOWER_ENABLE);

		// Configuration
		config_RestoreDosageConfiguration();
		config_RestoreLevel();
		config_RestoreAnalogConfig();

		// Next Message Initialization
		satmssg_InitNextMssg();


		/*
		////////////////////////////  DEBUG  /////////////////////////////////////////////

		// Dosage Default Configuration Mode Period
		// dosage_cfg.mode = DOSAGE_FIXED_mode;
		dosage_cfg.mode = DOSAGE_PERIODIC_mode;
		// Dosage Default Configuration Period in minutes
		dosage_cfg.period_to_send = 5;

		dosage_cfg.fixed[0].hour = 17;
		dosage_cfg.fixed[0].min  = 25;

		dosage_cfg.fixed[1].hour = 17;
		dosage_cfg.fixed[1].min  = 27;

		dosage_cfg.fixed[2].hour = 17;
		dosage_cfg.fixed[2].min  = 29;

		dosage_cfg.fixed[3].hour = 24;
		dosage_cfg.fixed[3].min  = 0;

		dosage_cfg.fixed[4].hour = 24;
		dosage_cfg.fixed[4].min  = 0;

		////////////////////////////  DEBUG  /////////////////////////////////////////////
		*/

		// Maintenance Pin Configuration
		hw_extint_EXTI1_Config();
		// Maintenance Accumulator Reset
		hw_extint_AccumPreset(1, 0);

		// Configure RTC Alarm
		dosage_m.seconds  = RTC_GetCounter();

		dosage_m.remainder_seconds = dosage_m.seconds%10;

		if(dosage_m.remainder_seconds > 5){
			//
			dosage_m.seconds += 20 - dosage_m.remainder_seconds;
			// reconfigure RTC Wake Up Alarm
			hw_lpmode_ConfigureRTCAlarm(dosage_m.seconds);
			//
			}else{
			//
			dosage_m.seconds += 10 - dosage_m.remainder_seconds;
			// reconfigure RTC Wake Up Alarm
			hw_lpmode_ConfigureRTCAlarm(dosage_m.seconds);
			}

		// update RTC
		hw_rtc_UpdateDateAndTime();
		// Last Message Sent in seconds
		calendar_GetDateAndTime(&dosage_m._time);

		// Reset Last message seconds
		dosage_m.lastmessage_seconds  = dosage_m._time.hour * 3600;
		dosage_m.lastmessage_seconds += dosage_m._time.min * 60;

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();

		// After reset update GPS
		if(dosage_m.timeout > 200){
			dosage_m.timeout  = 0;
			// dosage_m.state = DOSAGE_REGISTRATION_st;
			// dosage_m.state = DOSAGE_SLEEP_st;
			// dosage_m.state = DOSAGE_TOMOBILE_st;
			// Next state set next time to send
			dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
			// Sensor Acquisition
			// dosage_m.state = DOSAGE_SENSORINIT_st;
			}
		break;


	// HARDWARE IN LOW POWER
	case DOSAGE_SLEEP_st:

		// Disable IO Pins and Peripheral Clocks
		// platform_DisableIOPins();
		// Request to enter STOP mode with regulator in low power mode

		// Default State
		dosage_m.state = DOSAGE_SLEEP_st;

		// loop counter
		dosage_m.loop_counter++;


		hw_lpmode_AllPeripheralsPowerDown();
		// Enter STOP Mode
		hw_lpmode_StopMode();

		// --- --- At this stage the system has resumed from STOP mode --- ---

		// Reload IWDG counter
		// IWDG_ReloadCounter();

		// SystemInit();
		// SystemCoreClockUpdate();

		// Configure RTC Alarm
		dosage_m.seconds  = RTC_GetCounter();

		dosage_m.remainder_seconds = dosage_m.seconds%10;

		if(dosage_m.remainder_seconds > 5){
			//
			dosage_m.seconds += 20 - dosage_m.remainder_seconds;
			// reconfigure RTC Wake Up Alarm
			hw_lpmode_ReconfigureRTCAlarm(dosage_m.seconds);
			//
			}else{
			//
			dosage_m.seconds += 10 - dosage_m.remainder_seconds;
			// reconfigure RTC Wake Up Alarm
			hw_lpmode_ReconfigureRTCAlarm(dosage_m.seconds);
			}

		// Default State
		dosage_m.state = DOSAGE_SLEEP_st;

		// RTC WakeUp event
		if(dosage_m.rtcwakeup_flag == TRUE){

			// reset RTC WakeUp Flag
			dosage_m.rtcwakeup_flag = 0;

			// measure counter is incremented every 10 seconds
			dosage_m.sleep_counter++;

			if(dosage_m.sleep_counter >= 3){

				// Clock Initialization
				SystemInit();
				SystemCoreClockUpdate();

				// Enable Power Supply
				hw_io_CpuPowerPinConfiguration();
				hw_io_CpuPowerPinAction(CPUPOWER_ENABLE);

				// Enable General Purpose Timer
				hw_tim_BaseTimeInit();

				USART_InitStructure.USART_BaudRate = 9600;
				USART_InitStructure.USART_WordLength = USART_WordLength_8b;
				USART_InitStructure.USART_StopBits = USART_StopBits_1;
				USART_InitStructure.USART_Parity = USART_Parity_No;
				USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
				USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

				// COM1 Initialization
				// hw_usart_COM1Init(&USART_InitStructure);
				hw_usart_COM1Init(&USART_InitStructure);
				// hw_usart_COM3Init(9600);

				// Configure RTC Alarm
				dosage_m.seconds  = RTC_GetCounter();
				dosage_m.seconds &= 0x0000FFFF;

				// printf("\r\nP %d",(int)dosage_m.previous_seconds[0]);
				// printf("\r\nP %d",(int)dosage_m.previous_seconds[1]);
				// printf("\r\nP %d",(int)dosage_m.previous_seconds[2]);
				// printf("\r\nP %d",(int)dosage_m.previous_seconds[3]);
				// printf("\r\nP %d",(int)dosage_m.previous_seconds[4]);
				// printf("\r\nP %d",(int)dosage_m.previous_seconds[5]);
				// print
				#ifdef  _DOSAGE_PRINT_
				 printf("\n\rWAKEUP %d ",(int)dosage_m.seconds);
				#endif
				dosage_m.sleep_counter = 0;

				// Configure RTC Alarm
				// dosage_m.seconds  = RTC_GetCounter();

				// update RTC
				// hw_rtc_UpdateDateAndTime();
				// Last Message Sent in seconds
				// calendar_GetDateAndTime(&dosage_m._time);

				// Delta Time
				dosage_m.timeout = dosage_GetDeltaTime();
				// reset timeout
				dosage_m.timeout = 0;

				// Default next state - IS time to send message ?
				dosage_m.state = DOSAGE_CHECKTIMETOSEND_st;

				if(dosage_m.modem_status == MODEM_INIT_status){
					// next state
					dosage_m.state = DOSAGE_REGISTRATION_st;
					}
				if(dosage_m.modem_status == MODEM_POWEROFF_status){
					// next state IS time to send message ?
					dosage_m.state = DOSAGE_MODEMPOWEROFF_st;
					}

				// Enable Digital Inputs
				// hw_di_Config();
				// hw_di_Update();
				// tmp = hw_di_GetDIs();
				// printf("\r\nDI %d",(int)tmp);
				// if(tmp&2){
				//	// next state IS time to send message ?
				//	dosage_m.state = DOSAGE_SETMAINTENANCE_st;
				//	}

				// Pulse Inputs
				hw_extint_AccumUpdate();

				tmp = hw_extint_GetAccum(1);
				#ifdef  _DOSAGE_PRINT_
				 printf("\n\rACC %d",(int)tmp);
				#endif
				if(tmp > 0){
					// maintenance state
					dosage_m.state = DOSAGE_SETMAINTENANCE_st;
					}

				}
			}

		break;


	// Configure RTC Alarm
	case DOSAGE_GOTOSLEEP_st:

		// Configure RTC Alarm
		dosage_m.seconds  = RTC_GetCounter();

		dosage_m.remainder_seconds = dosage_m.seconds%10;

		if(dosage_m.remainder_seconds > 5){
			//
			dosage_m.seconds += 20 - dosage_m.remainder_seconds;
			// reconfigure RTC Wake Up Alarm
			hw_lpmode_ReconfigureRTCAlarm(dosage_m.seconds);
			//
			}else{
			//
			dosage_m.seconds += 10 - dosage_m.remainder_seconds;
			// reconfigure RTC Wake Up Alarm
			hw_lpmode_ReconfigureRTCAlarm(dosage_m.seconds);
			}

		// Next State
		dosage_m.state = DOSAGE_SLEEP_st;

		break;

	/*
	case DOSAGE_WAKEUP_st:

		// Default State
		dosage_m.state = DOSAGE_WAKEUP_st;

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();

		// After reset update GPS
		if(dosage_m.timeout > 30){

			// reset loop counter
			dosage_m.loop_counter = 0;

			dosage_m.timeout  = 0;
			// dosage_m.state = DOSAGE_REGISTRATION_st;
			dosage_m.state = DOSAGE_SLEEP_st;
			}
		break;
	 */


	case DOSAGE_REGISTRATION_st:

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"REGISTRATION COMMAND");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Enable Modem Power Supply
		hw_io_ModemPowerPinConfiguration();
		hw_io_ModemPowerPinAction(MODEMPOWER_ENABLE);

		// COM3 Initialization
		hw_usart_COM3Init(9600);
		// COM2 Initialization
		// hw_usart_COM2Init(9600);

		dosage_m.timeout  = 0;
		dosage_m.state = DOSAGE_WAITREGISTRATION_st;
		// REGISTRATION COMMAND
		satellite_SetCommand(SAT_REGISTRATION_cmmnd);
		satellite_ResetFlag(SAT_REGISTRATION_flag);
		break;

	case DOSAGE_WAITREGISTRATION_st:

		// Default State
		dosage_m.state = DOSAGE_WAITREGISTRATION_st;

		// satellite modem machine
		satellite_Machine();

		// Actual seconds
		dosage_m.actual_seconds_counter = RTC_GetCounter();

		if(dosage_m.actual_seconds_counter > dosage_m.old_seconds_counter){
			// increment to_mobile counter
			dosage_m.registration_timeout += (dosage_m.actual_seconds_counter - dosage_m.old_seconds_counter);
			}
		// update
		dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;

		// ToMobile Check
		if(dosage_m.registration_timeout>300){
			// Reset registration seconds counter
			dosage_m.registration_timeout = 0;
			// Reset modem power off seconds counter
			dosage_m.modempoweroff_timeout = 0;
			// Change modem status
			dosage_m.modem_status = MODEM_POWEROFF_status;
			// Check if new command
			dosage_m.state = DOSAGE_MODEMPOWEROFF_st;
			}


		dosage_m.flag = satellite_GetFlag(SAT_REGISTRATION_flag);
		// Next
		if(dosage_m.flag > 0){

			// go back
			dosage_m.state = DOSAGE_GOTOSLEEP_st;

			// Registration status
			status = mdm_GetRegistrationStatus();

			if((status == 7)||(status == 10)){
				// next
				// dosage_m.state = DOSAGE_GPS_st;
				dosage_m.modem_status = MODEM_REGISTRATION_status;
				// Reset Registration Timeout seconds counter
				dosage_m.registration_timeout = 0;
				// go back
				dosage_m.timeout = 0;
				dosage_m.command_retries = 0;
				dosage_m.state = DOSAGE_DELALL_st;
				// dosage_m.state = DOSAGE_GPS_st;
				// dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
				}

			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();

		// After reset update GPS
		if(dosage_m.timeout > _DOSAGE_REGISTRATION_TIMEOUT_){
			dosage_m.state   = DOSAGE_GOTOSLEEP_st;
			dosage_m.timeout = 0;
			}
		break;



	case DOSAGE_DELALL_st:

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"DELALL COMMAND");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		dosage_m.timeout  = 0;
		dosage_m.state    = DOSAGE_WAITDELALL_st;
		// REGISTRATION COMMAND
		satellite_SetCommand(SAT_DELALL_cmmnd);
		satellite_ResetFlag(SAT_DELALL_flag);
		break;


	case DOSAGE_WAITDELALL_st:

		// Default State
		dosage_m.state = DOSAGE_WAITDELALL_st;

		// satellite modem machine
		satellite_Machine();

		// Actual seconds
		dosage_m.actual_seconds_counter = RTC_GetCounter();

		if(dosage_m.actual_seconds_counter > dosage_m.old_seconds_counter){
			// increment to_mobile counter
			dosage_m.registration_timeout += (dosage_m.actual_seconds_counter - dosage_m.old_seconds_counter);
			}
		// update
		dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;


		dosage_m.flag = satellite_GetFlag(SAT_DELALL_flag);
		// Next
		if(dosage_m.flag > 0){
			// go back
			dosage_m.timeout = 0;
			dosage_m.command_retries = 0;
			dosage_m.state = DOSAGE_GPS_st;
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();

		// After reset update GPS
		if(dosage_m.timeout > _DOSAGE_REGISTRATION_TIMEOUT_){
			dosage_m.state   = DOSAGE_GOTOSLEEP_st;
			dosage_m.timeout = 0;
			}
		break;


	case DOSAGE_NEXTTIMETOSEND_st:

		// update RTC
		hw_rtc_UpdateDateAndTime();
		//
		calendar_GetDateAndTime(&dosage_m._time);
		// RTC seconds
		dosage_m.seconds  = dosage_m._time.hour * 3600;
		dosage_m.seconds += dosage_m._time.min * 60;

		// Periodic Mode
		if(dosage_cfg.mode == DOSAGE_PERIODIC_mode){

			dosage_m.nextmessage_seconds  = dosage_m.lastmessage_seconds;
			dosage_m.nextmessage_seconds += dosage_cfg.period_to_send * 60;

			// reset second counter
			if(dosage_m.nextmessage_seconds >= 86400){
				// next message start from zero (00:00 + period)
				dosage_m.nextmessage_seconds  = 0;
				dosage_m.nextmessage_overflow = 1;
				}else{
				dosage_m.nextmessage_overflow = 0;
				}

			// Time to Send
			// dosage_m.state = DOSAGE_WAITTIMETOSEND_st;

			}

		/*
		// Fixed Time Mode
		if(dosage_cfg.mode == DOSAGE_FIXED_mode){

			// Check minutes to avoid sending two messages in the same minutes
			if(dosage_m.seconds!=dosage_m.lastmessage_seconds){
				// Time to Send
				// dosage_m.state = DOSAGE_WAITTIMETOSEND_st;
				}

			}
		*/

		// NEXT state
		dosage_m.state   = DOSAGE_GOTOSLEEP_st;

		break;


	case DOSAGE_CHECKTIMETOSEND_st:

		// No Time to Send yet
		dosage_m.state = DOSAGE_SLEEP_st;

		// Actual seconds
		dosage_m.actual_seconds_counter = RTC_GetCounter();

		if(dosage_m.actual_seconds_counter > dosage_m.old_seconds_counter){
			// increment to_mobile counter
			dosage_m.tomobile_mssg_timeout += (dosage_m.actual_seconds_counter - dosage_m.old_seconds_counter);
			if(dosage_m.frommobileack_flag != 0){
				// increment from_mobile counter
				dosage_m.frommobileack_timeout += (dosage_m.actual_seconds_counter - dosage_m.old_seconds_counter);
				}
			}
		// update
		dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;

		// ToMobile Check
		// 300 seg =  5 min
		// 600 seg = 10 min
		if(dosage_m.tomobile_mssg_timeout>300){
			// Enable Modem Power Supply
			hw_io_ModemPowerPinConfiguration();
			hw_io_ModemPowerPinAction(MODEMPOWER_ENABLE);
			// COM3 Initialization
			hw_usart_COM3Init(9600);
			// hw_usart_COM2Init(9600);
			// Check if new command
			dosage_m.state = DOSAGE_TOMOBILE_st;
			break;
			}
		// FromMobile ACK Check
		// 300 seg  =  5 min
		// 600 seg  = 10 min
		// 3600 seg = 60 min
		if(dosage_m.frommobileack_timeout>3600){
			// Disable Modem Power Supply
			hw_io_ModemPowerPinConfiguration();
			hw_io_ModemPowerPinAction(MODEMPOWER_ENABLE);
			// COM3 Initialization
			hw_usart_COM3Init(9600);
			// hw_usart_COM2Init(9600);
			// reset
			dosage_m.command_retries=0;
			// Check if new command
			dosage_m.state = DOSAGE_AFTER_st;
			}

		// update RTC
		hw_rtc_UpdateDateAndTime();
		// calendar RTC
		calendar_GetDateAndTime(&dosage_m._time);

		// Periodic Mode
		if(dosage_cfg.mode == DOSAGE_PERIODIC_mode){

			// RTC hour are missing by now
			dosage_m.seconds  = dosage_m._time.hour * 3600;
			dosage_m.seconds += dosage_m._time.min * 60;
			dosage_m.seconds += dosage_m._time.sec;

			// reset overflow flag
			if(dosage_m._time.hour==0){
				dosage_m.nextmessage_overflow=0;
				}

			if((dosage_m.seconds >= dosage_m.nextmessage_seconds)&&(dosage_m.nextmessage_overflow==0)){

				// Update time of last message sent
				dosage_m.lastmessage_seconds  = dosage_m.nextmessage_seconds;

				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"DATE: %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"TIME: %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;

				// next state read Sensors
				dosage_m.state = DOSAGE_SENSORINIT_st;
				}
			}


		// Fixed Time Mode
		if(dosage_cfg.mode == DOSAGE_FIXED_mode){

			// RTC hour are missing by now
			dosage_m.seconds  = dosage_m._time.hour * 3600;
			dosage_m.seconds += dosage_m._time.min * 60;

			if(dosage_m.lastmessage_seconds != dosage_m.seconds){
				// Enable fixed mode again
				// This flag avoid sending two message in the same minute
				dosage_m.fixedmodeenabled_flag = 1;
				}


			// 5 Fixed Times
			i=0;
			while(i<5){

				if((dosage_m._time.hour==dosage_cfg.fixed[i].hour) &&
					(dosage_m._time.min==dosage_cfg.fixed[i].min) &&
					(dosage_m.fixedmodeenabled_flag!=0)){

					// This flag avoid sending two message in the same minute
					dosage_m.fixedmodeenabled_flag = 0;
					// Last message time
					dosage_m.lastmessage_seconds = dosage_m.seconds;

					#ifdef  _DOSAGE_PRINT_
						// print
						sprintf(dosage_buffer,"DATE: %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
						// Concatenate string
						console_DosageDebug(dosage_buffer);
						// print
						sprintf(dosage_buffer,"TIME: %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
						// Concatenate string
						console_DosageDebug(dosage_buffer);
					#endif

					dosage_m.command_retries = 0;
					dosage_m.timeout = 0;
					// Read Sensors
					dosage_m.state = DOSAGE_SENSORINIT_st;
					}

				i++;
				}
			}

		break;


	case DOSAGE_SATCONTROL_st:

		// next
		dosage_m.state = DOSAGE_UTC_st;
		dosage_m.command_retries = 0;
		dosage_m.timeout = 0;
		break;

		/*
		// print
		sprintf(dosage_buffer,"\r\n SATCONTROL COMMAND");
		// Concatenate string
		console_DosageDebug(dosage_buffer);

		// Send
		dosage_m.state = DOSAGE_WAITSATCONTROL_st;
		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// SEND COMMAND
		satellite_SetCommand(SAT_SATCONTROL_cmmnd);
		satellite_ResetFlag(SAT_SATCONTROL_flag);
		// increment command
		dosage_m.command_retries++;
		break;

	case DOSAGE_WAITSATCONTROL_st:

		// Wait Sat Control
		dosage_m.state = DOSAGE_WAITSATCONTROL_st;

		// satellite modem machine
		satellite_Machine();

		// many command retries
		if(dosage_m.command_retries > 3){
			// Actual seconds
			dosage_m.actual_seconds_counter = RTC_GetCounter();
			// update
			dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;
			// Reset registration seconds counter
			dosage_m.registration_timeout = 0;
			// Reset modem power off seconds counter
			dosage_m.modempoweroff_timeout = 0;
			// Change modem status
			dosage_m.modem_status = MODEM_POWEROFF_status;
			// Next State
			dosage_m.state = DOSAGE_MODEMPOWEROFF_st;
			}


		dosage_m.flag = satellite_GetFlag(SAT_SATCONTROL_flag);
		// Next
		if(dosage_m.flag > 0){

			// Registration status
			status = mdm_GetRegistrationStatus();

			if((status == 7)||(status == 10)){
				// next
				dosage_m.state = DOSAGE_UTC_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				// dosage_m.state = DOSAGE_METRICS_st;
				}else{
				// go back
				dosage_m.state = DOSAGE_GOTOSLEEP_st;
				}
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// Sat Control Error
		if(dosage_m.timeout > _DOSAGE_SATCONTROL_TIMEOUT_){
			dosage_m.state = DOSAGE_SATCONTROL_st;
			dosage_m.timeout  = 0;
			}

		break;
		*/

	case DOSAGE_UTC_st:

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"UTC COMMAND");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Send
		dosage_m.state = DOSAGE_WAITUTC_st;
		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// SEND COMMAND
		satellite_SetCommand(SAT_UTC_cmmnd);
		satellite_ResetFlag(SAT_UTC_flag);
		// increment command
		dosage_m.command_retries++;
		break;

	case DOSAGE_WAITUTC_st:

		// Wait UTC
		dosage_m.state = DOSAGE_WAITUTC_st;
		// satellite modem machine
		satellite_Machine();

		// many command retries
		if(dosage_m.command_retries > 3){
			// Actual seconds
			dosage_m.actual_seconds_counter = RTC_GetCounter();
			// update
			dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;
			// Reset registration seconds counter
			dosage_m.registration_timeout = 0;
			// Reset modem power off seconds counter
			dosage_m.modempoweroff_timeout = 0;
			// Change modem status
			dosage_m.modem_status = MODEM_POWEROFF_status;
			// Next State
			dosage_m.state = DOSAGE_MODEMPOWEROFF_st;
			}

		dosage_m.flag = satellite_GetFlag(SAT_UTC_flag);
		// Next
		if(dosage_m.flag > 0){

			// Get UTC Time
			mdm_GetModemUTCTime(&dosage_m.modem_utc);

			if(dosage_m.modem_utc.year>2021){
				// Update RTC
				mdm_UpdateRTCfromUTC();
				}

			dosage_m.state = DOSAGE_METRICS_st;
			dosage_m.command_retries = 0;
			dosage_m.timeout  = 0;
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// UTC Error
		if(dosage_m.timeout > _DOSAGE_UTC_TIMEOUT_){
			dosage_m.state = DOSAGE_UTC_st;
			dosage_m.timeout  = 0;
			}

		break;


	case DOSAGE_METRICS_st:

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"METRICS COMMAND");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Send
		dosage_m.state = DOSAGE_WAITMETRICS_st;
		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// QoS COMMAND
		satellite_SetCommand(SAT_METRICS_cmmnd);
		satellite_ResetFlag(SAT_METRICS_flag);
		// increment command
		dosage_m.command_retries++;
		break;

	case DOSAGE_WAITMETRICS_st:

		// Wait Metrics
		dosage_m.state = DOSAGE_WAITMETRICS_st;
		// satellite modem machine
		satellite_Machine();

		// many command retries
		if(dosage_m.command_retries > 3){
			// Actual seconds
			dosage_m.actual_seconds_counter = RTC_GetCounter();
			// update
			dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;
			// Reset registration seconds counter
			dosage_m.registration_timeout = 0;
			// Reset modem power off seconds counter
			dosage_m.modempoweroff_timeout = 0;
			// Change modem status
			dosage_m.modem_status = MODEM_POWEROFF_status;
			// Next State
			dosage_m.state = DOSAGE_MODEMPOWEROFF_st;
			}

		dosage_m.flag = satellite_GetFlag(SAT_METRICS_flag);
		// Next
		if(dosage_m.flag > 0){
			dosage_m.command_retries = 0;
			dosage_m.message_ack_number = 0;
			dosage_m.state = DOSAGE_ACK_MSSGSTATUS_st;
			dosage_m.timeout  = 0;
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// Metrics Timeout
		if(dosage_m.timeout > _DOSAGE_METRICS_TIMEOUT_){
			dosage_m.state = DOSAGE_METRICS_st;
			dosage_m.timeout  = 0;
			}

		break;

	/*
	case DOSAGE_TIMETOACK_st:
		// Time to Send
		dosage_m.state = DOSAGE_TIMETOACK_st;

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// Send
		if(dosage_m.timeout > _DOSAGE_TIMETOACK_TIMEOUT_){
			dosage_m.state = DOSAGE_ACK_st;
			}
		break;
	*/


	case DOSAGE_ACK_MSSGINC_st:

		// default state
		dosage_m.state = DOSAGE_ACK_MSSGSTATUS_st;

		// next message to acknowledge
		dosage_m.message_ack_number++;

		if(dosage_m.message_ack_number>7){
			dosage_m.message_ack_number = 0;
			dosage_m.timeout  = 0;
			dosage_m.state = DOSAGE_SEND_st;
			}
		break;


	case DOSAGE_ACK_MSSGSTATUS_st:

		// default state
		dosage_m.state = DOSAGE_ACK_MSSGSTATUS_st;

		// Get Message Status
		mssg_status = satmssg_GetMssgStatusByIndex(dosage_m.message_ack_number);

		if(mssg_status == MSSG_SENT){

			satmssg_GetMssgName(dosage_m.message_name,dosage_m.message_ack_number);

			dosage_m.state = DOSAGE_ACK_st;
			dosage_m.timeout  = 0;

			}else{

			// next message to acknowledge
			dosage_m.message_ack_number++;
			}

		if(dosage_m.message_ack_number>7){
			dosage_m.message_ack_number = 0;
			dosage_m.timeout  = 0;
			dosage_m.state = DOSAGE_SEND_st;
			}

		break;


	case DOSAGE_ACK_st:

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"ACK COMMAND");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Send
		dosage_m.state = DOSAGE_WAITACK_st;
		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// Acknowledge COMMAND
		satellite_SetCommand(SAT_ACK_cmmnd);
		satellite_ResetFlag(SAT_ACK_flag);
		break;

	case DOSAGE_WAITACK_st:

		// satellite modem machine
		satellite_Machine();

		// ACK
		dosage_m.state = DOSAGE_WAITACK_st;

		dosage_m.flag = satellite_GetFlag(SAT_ACK_flag);
		// Next
		if(dosage_m.flag > 0){

			status = mdm_GetReturnStatus();
			// Transmission Completed
			if(status == 6){
				// if((status == 0)||(status==6)){
				// Delete all messages
				satmssg_DeleteMssgByIndex(dosage_m.message_ack_number);
				// FromMobile Completed
				dosage_m.frommobileack_flag = 0;
				}
			// Transmission Failed
			if(status == 7){
				// Retry all messages
				// Reset Next Message To Send
				satmssg_ResetMssgByIndex(dosage_m.message_ack_number);
				// FromMobile Completed
				dosage_m.frommobileack_flag = 1;
				}
			// Transmission Failed or Message Doesn't Exist
			if(status <= 0){
				// Retry all messages
				// Reset Next Message To Send
				satmssg_ResetMssgByIndex(dosage_m.message_ack_number);
				// FromMobile Completed
				dosage_m.frommobileack_flag = 1;
				}

			// next message to acknowledge
			dosage_m.state =  DOSAGE_ACK_MSSGINC_st;
			dosage_m.timeout  = 0;
			dosage_m.command_retries=0;
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// After reset update GPS
		if(dosage_m.timeout > _DOSAGE_ACK_TIMEOUT_){
			dosage_m.state =  DOSAGE_ACK_MSSGINC_st;
			//dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
			dosage_m.timeout  = 0;
			dosage_m.command_retries=0;
			}

		break;


	case DOSAGE_SEND_st:

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"SEND COMMAND");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Send
		dosage_m.state = DOSAGE_WAITSEND_st;
		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// SEND COMMAND
		satellite_SetCommand(SAT_SEND_cmmnd);
		satellite_ResetFlag(SAT_SEND_flag);
		// increment command
		dosage_m.command_retries++;
		break;

	case DOSAGE_WAITSEND_st:

		// WAIT SEND
		dosage_m.state = DOSAGE_WAITSEND_st;
		// satellite modem machine
		satellite_Machine();

		// many command retries
		if(dosage_m.command_retries > 3){
			// Actual seconds
			dosage_m.actual_seconds_counter = RTC_GetCounter();
			// update
			dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;
			// Reset registration seconds counter
			dosage_m.registration_timeout = 0;
			// Reset modem power off seconds counter
			dosage_m.modempoweroff_timeout = 0;
			// Change modem status
			dosage_m.modem_status = MODEM_POWEROFF_status;
			// Next State
			dosage_m.state = DOSAGE_MODEMPOWEROFF_st;
			}

		dosage_m.flag = satellite_GetFlag(SAT_SEND_flag);
		// Next
		if(dosage_m.flag > 0){
			// At this point the message has been loaded into Modem's buffer
			// And will be sent as soon as possible
			dosage_m.frommobileack_flag    = 1;
			// Reset timeout
			dosage_m.frommobileack_timeout = 0;
			// reset retries
			dosage_m.command_retries = 0;
			// next state go back to sleep
			// dosage_m.state = DOSAGE_TIMETOACK_st;
			dosage_m.state = DOSAGE_NEXTMSSGTOSEND_st;
			// dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
			dosage_m.timeout  = 0;
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// After reset update GPS
		if(dosage_m.timeout > _DOSAGE_SEND_TIMEOUT_){
			dosage_m.state = DOSAGE_SEND_st;
			dosage_m.timeout  = 0;
			}

		break;


	case DOSAGE_NEXTMSSGTOSEND_st:

		// default state
		dosage_m.timeout  = 0;
		dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;

		for(i=0;i<8;i++){

			satmssg_SetNextMssg(i);

			// Get Message Status
			status = satmssg_GetNextMssgStatus();

			if(status == MSSG_READY){
				dosage_m.state = DOSAGE_SEND_st;
				dosage_m.timeout  = 0;
				break;
				}
			}
		break;


	// ACK after send FromMobile Message
	case DOSAGE_AFTER_st:

		#ifdef  _DOSAGE_PRINT_
		 // print
		 strcpy(dosage_buffer,"AFTER COMMAND");
		 // Concatenate string
		 console_DosageDebug(dosage_buffer);
		#endif

		// Send
		dosage_m.state = DOSAGE_WAITAFTER_st;
		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// ACK COMMAND
		satellite_SetCommand(SAT_ACK_cmmnd);
		satellite_ResetFlag(SAT_ACK_flag);
		break;


	case DOSAGE_WAITAFTER_st:

		// satellite modem machine
		satellite_Machine();

		// ACK
		dosage_m.state = DOSAGE_WAITAFTER_st;

		dosage_m.flag = satellite_GetFlag(SAT_ACK_flag);
		// Next
		if(dosage_m.flag > 0){

			// Default next state
			// FromMobile ACK Reset Timeout
			dosage_m.frommobileack_timeout = 0;
			dosage_m.timeout  = 0;
			dosage_m.command_retries = 0;
			dosage_m.state    = DOSAGE_NEXTTIMETOSEND_st;

			status = mdm_GetReturnStatus();
			// Transmission Completed
			if(status == 6){
				// if((status == 0)||(status==6)){
				// Delete all messages
				satmssg_DeleteAllMssg();
				// FromMobile Completed
				dosage_m.frommobileack_flag = 0;
				// Sent OK
				dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
				}
			// Transmission Failed
			if(status == 7){
				// Retry all messages
				// Reset Next Message To Send
				satmssg_ResetNextMssg();
				// FromMobile Completed
				dosage_m.frommobileack_flag = 1;
				// Send again
				dosage_m.state = DOSAGE_SEND_st;
				}
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// After reset update GPS
		if(dosage_m.timeout > _DOSAGE_ACK_TIMEOUT_){
			dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
			dosage_m.timeout  = 0;
			}

		break;


	case DOSAGE_GPS_st:

		// Enable Sensors Power Supply
		hw_io_SensorPowerPinConfiguration();
		hw_io_SensorPowerPinAction(SENSORPOWER_ENABLE);

		#ifdef  _DOSAGE_PRINT_
		 // print
		 sprintf(dosage_buffer,"GPS COMMAND");
		 // Concatenate string
		 console_DosageDebug(dosage_buffer);
		#endif

		// START SENSOR LEVEL ACQ
		// COM4 Initialization 9600 bps
		// hw_usart_COM4Init();
		// Level Sensor Machine
		// level_MachineInit();

		// ADC Enable
		hw_adc_ADCWithDmaConfig();

		// Restore Configuration from Eeprom
		config_RestoreDosageConfiguration();
		config_RestoreLevel();
		config_RestoreAnalogConfig();

		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout  = 0;
		dosage_m.state = DOSAGE_WAITGPS_st;
		// GPS COMMAND
		satellite_SetCommand(SAT_GPS_cmmnd);
		satellite_ResetFlag(SAT_GPS_flag);
		// increment command
		dosage_m.command_retries++;
		break;

	case DOSAGE_WAITGPS_st:

		// GPS
		dosage_m.state = DOSAGE_WAITGPS_st;
		// Level Sensor Machine
		// level_Machine();

		// Analog Inputs Update
		analog_AnalogInputsRawUpdate();
		// Analog
		for (i=0;i<5;i++){
			// Pressure Mean Value
			analog_InterquatileMeanValue(i);
			// Engineering Units
			analog_EngineeringUnits(i);
			// Adjusted Value
			analog_AdjustValue(i);
			}

		// satellite modem machine
		satellite_Machine();

		// many command retries
		if(dosage_m.command_retries > 5){
			// Actual seconds
			dosage_m.actual_seconds_counter = RTC_GetCounter();
			// update
			dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;
			// Reset registration seconds counter
			dosage_m.registration_timeout = 0;
			// Reset modem power off seconds counter
			dosage_m.modempoweroff_timeout = 0;
			// Change modem status
			dosage_m.modem_status = MODEM_POWEROFF_status;
			// Next State
			dosage_m.state = DOSAGE_MODEMPOWEROFF_st;
			}

		dosage_m.flag = satellite_GetFlag(SAT_GPS_flag);
		// Next
		if(dosage_m.flag > 0){

			mdm_GetModemUTCTime(&dosage_m.modem_utc);
			if(dosage_m.modem_utc.year >2021){
				// Update RTC
				mdm_UpdateRTCfromUTC();
				}

			// next state SEND
			dosage_m.state = DOSAGE_MSSGGPS_st;
			dosage_m.timeout = 0;
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// After reset update GPS
		if(dosage_m.timeout > _DOSAGE_GPSCMD_TIMEOUT_){
			dosage_m.timeout  = 0;
			dosage_m.state = DOSAGE_GPS_st;
			}
		break;


	case DOSAGE_MSSGGPS_st:

		// update RTC
		hw_rtc_UpdateDateAndTime();
		// Get Time
		calendar_GetDateAndTime(&dosage_m._time);


		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"REPORT 1 MSSG");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Build Message with payload type = 1
		satmssg_BuildMessage1(&dosage_m._time);
		// increment message number
		dosage_m.message_number++;
		if(dosage_m.message_number>9999){
			dosage_m.message_number=0;
			}

		// Copy message
		satmssg_CopyMssg(dosage_m.message_number);

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"REPORT 2 MSSG");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Build Message with payload type = 1
		satmssg_BuildMessage2(&dosage_m._time);
		// increment message number
		dosage_m.message_number++;
		if(dosage_m.message_number>9999){
			dosage_m.message_number=0;
			}

		// Copy message
		satmssg_CopyMssg(dosage_m.message_number);



		// Fixed Time Mode
		if(dosage_cfg.mode == DOSAGE_FIXED_mode){

			#ifdef  _DOSAGE_PRINT_
				// print
				strcpy(dosage_buffer,"REPORT 3 MSSG");
				// Concatenate string
				console_DosageDebug(dosage_buffer);
			#endif

			// Build Message with payload type = 3
			satmssg_BuildMessage3(&dosage_m._time,&dosage_cfg);
			// increment message number
			dosage_m.message_number++;
			if(dosage_m.message_number>9999){
				dosage_m.message_number=0;
				}
			// Copy message
			satmssg_CopyMssg(dosage_m.message_number);

			}


		// Periodic Mode
		if(dosage_cfg.mode == DOSAGE_PERIODIC_mode){

			#ifdef  _DOSAGE_PRINT_
				// print
				strcpy(dosage_buffer,"REPORT 4 MSSG");
				// Concatenate string
				console_DosageDebug(dosage_buffer);
			#endif

			// Build Message with payload type = 4
			satmssg_BuildMessage4(&dosage_m._time,&dosage_cfg);
			// increment message number
			dosage_m.message_number++;
			if(dosage_m.message_number>9999){
				dosage_m.message_number=0;
				}
			// Copy message
			satmssg_CopyMssg(dosage_m.message_number);

			}


		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"REPORT 5 MSSG");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Build Message with payload type = 5
		lvl_pd_p = level_pd_GetLevelPtr();
		satmssg_BuildMessage5(&dosage_m._time,lvl_pd_p);
		// increment message number
		dosage_m.message_number++;
		if(dosage_m.message_number>9999){
			dosage_m.message_number=0;
			}
		// Copy message
		satmssg_CopyMssg(dosage_m.message_number);


		// update first message sent like the last message sent
		dosage_m.lastmessage_seconds  = dosage_m._time.hour * 3600;
		dosage_m.lastmessage_seconds += dosage_m._time.min * 60;

		#ifdef  _DOSAGE_PRINT_
			// print
			sprintf(dosage_buffer,"DATE: %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
			// Concatenate string
			console_DosageDebug(dosage_buffer);
			// print
			sprintf(dosage_buffer,"TIME: %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// next state SEND
		dosage_m.state = DOSAGE_SATCONTROL_st;
		dosage_m.timeout = 0;
		break;


	case DOSAGE_TOMOBILE_st:

		#ifdef  _DOSAGE_PRINT_
			// print
			sprintf(dosage_buffer,"\r\n TOMOBILE COMMAND");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// ToMobile Message ?
		dosage_m.state = DOSAGE_WAITTOMOBILE_st;
		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// SEND COMMAND
		satellite_SetCommand(SAT_TOMOBILE_cmmnd);
		satellite_ResetFlag(SAT_TOMOBILE_flag);

		// Reset previous received command
	    mdm_ResetCmmdArray();

		// Reset ToMobile Mssg Counter Limit
		dosage_m.tomobile_mssg_timeout  = 0;

		break;

	case DOSAGE_WAITTOMOBILE_st:

		// satellite modem machine
		satellite_Machine();

		// Wait Metrics
		dosage_m.state = DOSAGE_WAITTOMOBILE_st;

		dosage_m.flag = satellite_GetFlag(SAT_TOMOBILE_flag);
		// Next
		if(dosage_m.flag > 0){

			ptr8 = mdm_GetArrayPtr();

			dosage_m.ret = dosage_CommandParser(ptr8);

			#ifdef  _DOSAGE_PRINT_
				// print
				sprintf(dosage_buffer,"COMMAND %d",(int)dosage_m.ret);
				// Concatenate string
				console_DosageDebug(dosage_buffer);
			#endif

			// Default Next State
			dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
			dosage_m.timeout  = 0;

			// Fixed Hours Mode
			if(dosage_m.ret == 1){

				// update RTC
				hw_rtc_UpdateDateAndTime();
				// Get Time
				calendar_GetDateAndTime(&dosage_m._time);

				// Save Dosage Configuration
				config_SaveDosageConfiguration();

				// Build Message with payload type = 3
				satmssg_BuildMessage3(&dosage_m._time,&dosage_cfg);
				// increment message number
				dosage_m.message_number++;
				if(dosage_m.message_number>9999){
					dosage_m.message_number=0;
					}
				// Copy message
				satmssg_CopyMssg(dosage_m.message_number);

				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"\r\n %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"\r\n %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				// next state SEND
				dosage_m.state = DOSAGE_SATCONTROL_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				break;
				}

			// Periodic Mode
			if(dosage_m.ret == 2){

				// update RTC
				hw_rtc_UpdateDateAndTime();
				// Get Time
				calendar_GetDateAndTime(&dosage_m._time);

				// Reset Last message seconds
				dosage_m.lastmessage_seconds  = dosage_m._time.hour * 3600;
				dosage_m.lastmessage_seconds += dosage_m._time.min * 60;

				// Save Dosage Configuration
				config_SaveDosageConfiguration();

				// Build Message with payload type = 4
				satmssg_BuildMessage4(&dosage_m._time,&dosage_cfg);
				// increment message number
				dosage_m.message_number++;
				if(dosage_m.message_number>9999){
					dosage_m.message_number=0;
					}
				// Copy message
				satmssg_CopyMssg(dosage_m.message_number);

				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"\r\n %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"\r\n %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				// next state SEND
				dosage_m.state = DOSAGE_SATCONTROL_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				break;
				}

			// Read Or Write Sensor Configuration
			if((dosage_m.ret == 3)||(dosage_m.ret == 4)){

				// update RTC
				hw_rtc_UpdateDateAndTime();
				// Get Time
				calendar_GetDateAndTime(&dosage_m._time);

				// Reset Last message seconds
				dosage_m.lastmessage_seconds  = dosage_m._time.hour * 3600;
				dosage_m.lastmessage_seconds += dosage_m._time.min * 60;

				// Save level configuration
				if(dosage_m.ret == 4){
					config_SaveLevel();
					}

				// Build Message with payload type = 5
				lvl_pd_p = level_pd_GetLevelPtr();
				satmssg_BuildMessage5(&dosage_m._time,lvl_pd_p);
				// increment message number
				dosage_m.message_number++;
				if(dosage_m.message_number>9999){
					dosage_m.message_number=0;
					}
				// Copy message
				satmssg_CopyMssg(dosage_m.message_number);

				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"\r\n %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"\r\n %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				// next state SEND
				dosage_m.state = DOSAGE_SATCONTROL_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				break;
				}

			// Get Report1
			if(dosage_m.ret == 5){

				// update RTC
				hw_rtc_UpdateDateAndTime();
				// Get Time
				calendar_GetDateAndTime(&dosage_m._time);


				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"\r\n %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"\r\n %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				// go back
				dosage_m.timeout = 0;
				dosage_m.command_retries = 0;
				dosage_m.state = DOSAGE_GPS_st;
				break;
				}

			// Get Report2
			if(dosage_m.ret == 6){

				// update RTC
				hw_rtc_UpdateDateAndTime();
				// Get Time
				calendar_GetDateAndTime(&dosage_m._time);

				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"DATE: %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"TIME: %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				// next state read Sensors
				dosage_m.state = DOSAGE_SENSORINIT_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				break;
				}


			// Get Configuration Mode
			if(dosage_m.ret == 7){

				// Fixed Time Mode
				if(dosage_cfg.mode == DOSAGE_FIXED_mode){

					#ifdef  _DOSAGE_PRINT_
						// print
						strcpy(dosage_buffer,"REPORT 3 MSSG");
						// Concatenate string
						console_DosageDebug(dosage_buffer);
					#endif

					// Build Message with payload type = 3
					satmssg_BuildMessage3(&dosage_m._time,&dosage_cfg);
					// increment message number
					dosage_m.message_number++;
					if(dosage_m.message_number>9999){
						dosage_m.message_number=0;
						}
					// Copy message
					satmssg_CopyMssg(dosage_m.message_number);

					}

				// Periodic Mode
				if(dosage_cfg.mode == DOSAGE_PERIODIC_mode){

					#ifdef  _DOSAGE_PRINT_
						// print
						strcpy(dosage_buffer,"REPORT 4 MSSG");
						// Concatenate string
						console_DosageDebug(dosage_buffer);
					#endif

					// Build Message with payload type = 4
					satmssg_BuildMessage4(&dosage_m._time,&dosage_cfg);
					// increment message number
					dosage_m.message_number++;
					if(dosage_m.message_number>9999){
						dosage_m.message_number=0;
						}
					// Copy message
					satmssg_CopyMssg(dosage_m.message_number);

					}

				// next state SEND
				dosage_m.state = DOSAGE_SATCONTROL_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				break;
				}


			// Get Firmware Version
			if(dosage_m.ret == 8){

				// update RTC
				hw_rtc_UpdateDateAndTime();
				// Get Time
				calendar_GetDateAndTime(&dosage_m._time);

				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"DATE: %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"TIME: %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif


				#ifdef  _DOSAGE_PRINT_
					// print
					strcpy(dosage_buffer,"FIRMWARE VERSION MSSG");
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				// Build Message with payload type = 7
				satmssg_BuildMessage7(&dosage_m._time,&firmware_version);
				// increment message number
				dosage_m.message_number++;
				if(dosage_m.message_number>9999){
					dosage_m.message_number=0;
					}
				// Copy message
				satmssg_CopyMssg(dosage_m.message_number);

				// next state SEND
				dosage_m.state = DOSAGE_SATCONTROL_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				break;
				}


			// Read Digital Inputs & ADC Inputs
			if(dosage_m.ret == 9){

				// update RTC
				hw_rtc_UpdateDateAndTime();
				// Get Time
				calendar_GetDateAndTime(&dosage_m._time);

				#ifdef  _DOSAGE_PRINT_
					// print
					sprintf(dosage_buffer,"DATE: %d/%d/%d",(int)dosage_m._time.year,(int)dosage_m._time.month,(int)dosage_m._time.day);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
					// print
					sprintf(dosage_buffer,"TIME: %d:%d:%d",(int)dosage_m._time.hour,(int)dosage_m._time.min,(int)dosage_m._time.sec);
					// Concatenate string
					console_DosageDebug(dosage_buffer);
				#endif

				// next state read ADC and DI channels
				dosage_m.state = DOSAGE_IOINIT_st;
				dosage_m.command_retries = 0;
				dosage_m.timeout = 0;
				}

			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// ToMobile Message Timeout
		if(dosage_m.timeout > _DOSAGE_TOMOBILE_TIMEOUT_){
			// No Messages
			dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
			dosage_m.timeout  = 0;
			//dosage_m.state = DOSAGE_TOMOBILE_st;
			//dosage_m.timeout  = 0;
			}

		break;


	// Reset Satellite Modem
	case DOSAGE_MODEMPOWEROFF_st:

		// Modem Power OFF
		///////////////////////// Power Off Here /////////////////////////////////////////////////////////
		// Disable Modem Power Supply
		hw_io_ModemPowerPinConfiguration();
		hw_io_ModemPowerPinAction(MODEMPOWER_DISABLE);

		// Go back to sleep and wait for three minutes to turn on again

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"FFO REWOP");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Actual seconds
		dosage_m.actual_seconds_counter = RTC_GetCounter();

		if(dosage_m.actual_seconds_counter > dosage_m.old_seconds_counter){
			// increment to_mobile counter
			dosage_m.modempoweroff_timeout += (dosage_m.actual_seconds_counter - dosage_m.old_seconds_counter);
			}
		// update
		dosage_m.old_seconds_counter = dosage_m.actual_seconds_counter;

		// ToMobile Check
		if(dosage_m.modempoweroff_timeout>180){
			// Disable Modem Power Supply
			hw_io_ModemPowerPinConfiguration();
			hw_io_ModemPowerPinAction(MODEMPOWER_ENABLE);
			// Reset registration seconds counter
			dosage_m.registration_timeout  = 0;
			// Reset modem power off seconds counter
			dosage_m.modempoweroff_timeout = 0;
			// Change modem status
			dosage_m.modem_status = MODEM_INIT_status;
			}

		// Next State
		dosage_m.state = DOSAGE_GOTOSLEEP_st;

		break;


	// Sensor Acquisition
	case DOSAGE_SENSORINIT_st:

		// Enable Sensors Power Supply
		hw_io_SensorPowerPinConfiguration();
		hw_io_SensorPowerPinAction(SENSORPOWER_ENABLE);

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"\r\n LEVEL SENSOR");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// COM4 Initialization 9600 bps
		// hw_usart_COM4Init();
		// Level Sensor Machine
		// level_MachineInit();

		// Restore Configuration from Eeprom
		config_RestoreDosageConfiguration();
		config_RestoreLevel();
		config_RestoreAnalogConfig();

		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout  = 0;
		// NEXT
		dosage_m.state = DOSAGE_SENSORCAL_st;

		break;


	// Sensor Acquisition
	case DOSAGE_SENSORCAL_st:

		// HERE
		dosage_m.state = DOSAGE_SENSORCAL_st;

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// ToMobile Message Timeout
		if(dosage_m.timeout > _DOSAGE_SENSOR_ADC_CAL_){
			// ADC Enable
			hw_adc_ADCWithDmaConfig();
			// NEXT
			dosage_m.state = DOSAGE_SENSORACQ_st;
			}
		break;

	// Sensor Acquisition
	case DOSAGE_SENSORACQ_st:

		// NEXT
		dosage_m.state = DOSAGE_SENSORACQ_st;

		// Level Sensor Machine
		// level_Machine();

		// Analog Inputs Update
		analog_AnalogInputsRawUpdate();
		// Analog
		for (i=0;i<5;i++){
			// Pressure Mean Value
			analog_InterquatileMeanValue(i);
			// Engineering Units
			analog_EngineeringUnits(i);
			// Adjusted Value
			analog_AdjustValue(i);
			}

		// Level with Differential Pressure Sensor
		// Temperature Fluid and Sensor
		level_pd_EU();

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// ToMobile Message Timeout
		if(dosage_m.timeout > _DOSAGE_SENSOR_TIMEOUT_){

			hw_io_SensorPowerPinAction(SENSORPOWER_DISABLE);

			// Build message payload type = 2
			satmssg_BuildMessage2(&dosage_m._time);
			// increment message number
			dosage_m.message_number++;
			if(dosage_m.message_number>9999){
				dosage_m.message_number=0;
				}
			// Copy message
			satmssg_CopyMssg(dosage_m.message_number);
			// COM3 Initialization
			hw_usart_COM3Init(9600);
			// hw_usart_COM2Init(9600);
			dosage_m.timeout  = 0;
			dosage_m.state = DOSAGE_SATCONTROL_st;
			//dosage_m.timeout  = 0;
			}

		break;


	// I/O Acquisition
	case DOSAGE_IOINIT_st:

		// Enable Sensors Power Supply
		hw_io_SensorPowerPinConfiguration();
		hw_io_SensorPowerPinAction(SENSORPOWER_ENABLE);

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"\r\n I/O INIT");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout  = 0;
		// NEXT
		dosage_m.state = DOSAGE_IOCAL_st;

		break;

	// I/O Acquisition
	case DOSAGE_IOCAL_st:

		// HERE
		dosage_m.state = DOSAGE_IOCAL_st;

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// ToMobile Message Timeout
		if(dosage_m.timeout > _DOSAGE_SENSOR_ADC_CAL_){
			// ADC Enable
			hw_adc_ADCWithDmaConfig();
			// NEXT
			dosage_m.state = DOSAGE_IOACQ_st;
			}
		break;

	// I/O Acquisition
	case DOSAGE_IOACQ_st:

		// NEXT
		dosage_m.state = DOSAGE_IOACQ_st;

		// Digital Inputs Update
		hw_di_Update();

		// Analog Inputs Update
		analog_AnalogInputsRawUpdate();
		// Analog
		for (i=0;i<5;i++){
			// Pressure Mean Value
			analog_InterquatileMeanValue(i);
			// Adjusted Value
			// analog_AdjustValue(i);
			}

		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();
		// ToMobile Message Timeout
		if(dosage_m.timeout > _DOSAGE_SENSOR_TIMEOUT_){

			hw_io_SensorPowerPinAction(SENSORPOWER_DISABLE);

			// Build message payload type = 2
			satmssg_BuildMessage6(&dosage_m._time);
			// increment message number
			dosage_m.message_number++;
			if(dosage_m.message_number>9999){
				dosage_m.message_number=0;
				}
			// Copy message
			satmssg_CopyMssg(dosage_m.message_number);
			// COM3 Initialization
			hw_usart_COM3Init(9600);
			// hw_usart_COM2Init(9600);
			dosage_m.timeout  = 0;
			dosage_m.state = DOSAGE_SATCONTROL_st;
			//dosage_m.timeout  = 0;
			}

		break;


	// Maintenance Configuration
	case DOSAGE_SETMAINTENANCE_st:

		// Disable Sensors Power Supply
		hw_io_SensorPowerPinConfiguration();
		hw_io_SensorPowerPinAction(SENSORPOWER_ENABLE);

		#ifdef  _DOSAGE_PRINT_
			// print
			strcpy(dosage_buffer,"LEVEL SENSOR");
			// Concatenate string
			console_DosageDebug(dosage_buffer);
		#endif

		// Restore Configuration from Eeprom
		config_RestoreDosageConfiguration();
		config_RestoreLevel();
		config_RestoreAnalogConfig();

		// COM4 Initialization 9600 bps
		// hw_usart_COM4Init();
		// Level Sensor Machine
		// level_MachineInit();

        // console
		console_MenuMachineInit();
		// Reset Maintenance Timeout
		dosage_m.maintenance_timeout = 0;

		// Disable Modem Power Supply
		hw_io_ModemPowerPinConfiguration();
		hw_io_ModemPowerPinAction(MODEMPOWER_ENABLE);

		// COM3 Initialization
		hw_usart_COM3Init(9600);
		// COM2 Initialization
		// hw_usart_COM2Init(9600);

		// REGISTRATION COMMAND
		satellite_SetCommand(SAT_REGISTRATION_cmmnd);
		satellite_ResetFlag(SAT_REGISTRATION_flag);

		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		dosage_m.timeout = 0;
		// NEXT
		dosage_m.state = DOSAGE_CALMAINTENANCE_st;

		break;


	// Maintenance Configuration
	case DOSAGE_CALMAINTENANCE_st:

		// here
		dosage_m.state = DOSAGE_CALMAINTENANCE_st;
		// Delta Time
		dosage_m.timeout += dosage_GetDeltaTime();

		// ToMobile Message Timeout
		if(dosage_m.timeout > _DOSAGE_SENSOR_ADC_CAL_){
			// ADC Enable
			hw_adc_ADCWithDmaConfig();
			// NEXT
			dosage_m.state = DOSAGE_MAINTENANCE_st;
			}
		break;


	// Maintenance Configuration
	case DOSAGE_MAINTENANCE_st:

		// NEXT
		dosage_m.state = DOSAGE_MAINTENANCE_st;

		// Analog Inputs Update
		analog_AnalogInputsRawUpdate();
		// Analog
		for (i=0;i<5;i++){
			// Pressure Mean Value
			analog_InterquatileMeanValue(i);
			// Engineering Units
			analog_EngineeringUnits(i);
			// Adjusted Value
			analog_AdjustValue(i);
			}

		// Level Sensor Machine
		// level_Machine();

		// Level with Differential Pressure Sensor
		// Temperature Fluid and Sensor
		level_pd_EU();

		// satellite modem machine
		satellite_Machine();

        // console
		console_MenuMachine();

		// Delta Time
		dosage_m.maintenance_timeout += dosage_GetDeltaTime();

		// hw_di_Update();
		// tmp = hw_di_GetDIs();
		// tmp &= 2;
		// if(tmp==0){
		if(dosage_m.maintenance_timeout > _DOSAGE_MAINTENANCE_TIMEOUT_){

			// Maintenance Pin Configuration
			hw_extint_EXTI1_Config();
			// Maintenance Accumulator Reset
			hw_extint_AccumPreset(1, 0);

			hw_io_SensorPowerPinAction(SENSORPOWER_DISABLE);

			// Reset ToMobile Seconds Counter Limit
			dosage_m.tomobile_mssg_timeout  = 0;
			// Reset Registration Seconds Counter Limit
			dosage_m.registration_timeout   = 0;
			// Reset PowerOff Seconds Counter Limit
			dosage_m.modempoweroff_timeout  = 0;
			// FromMobile Completed
			dosage_m.frommobileack_flag = 0;

			// Delete all messages
			satmssg_DeleteAllMssg();

			// update RTC
			hw_rtc_UpdateDateAndTime();
			// Last Message Sent in seconds
			calendar_GetDateAndTime(&dosage_m._time);

			// Reset Last message seconds
			dosage_m.lastmessage_seconds  = dosage_m._time.hour * 3600;
			dosage_m.lastmessage_seconds += dosage_m._time.min * 60;

			// Go Back To Dosage Machine
			dosage_m.state = DOSAGE_NEXTTIMETOSEND_st;
			}


		/*
		// ToMobile Message Timeout
		if(dosage_m.timeout > _DOSAGE_SENSOR_TIMEOUT_){
			// Build message payload type = 2
			satmssg_BuildMessage2(&dosage_m._time);
			// COM2 Initialization
			hw_usart_COM2Init(9600);
			dosage_m.timeout  = 0;
			dosage_m.state = DOSAGE_SATCONTROL_st;
			//dosage_m.timeout  = 0;
			}
		*/

		break;



	default:

		USART_InitStructure.USART_BaudRate = 9600;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		USART_InitStructure.USART_Parity = USART_Parity_No;
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

		// COM1 Initialization
		hw_usart_COM1Init(&USART_InitStructure);

		// Configure RTC Alarm
		dosage_m.seconds  = RTC_GetCounter();
		dosage_m.seconds &= 0x0000FFFF;

		#ifdef  _DOSAGE_PRINT_
			// print
			printf("\r\nR %d ",(int)dosage_m.seconds);
		#endif

		// Enable General Purpose Timer
		hw_tim_BaseTimeInit();

		// Delta Time
		dosage_m.timeout = dosage_GetDeltaTime();
		// reset timeout
		dosage_m.timeout = 0;

		// Reset
		dosage_m.state = DOSAGE_INIT_st;
		break;

	}
}
