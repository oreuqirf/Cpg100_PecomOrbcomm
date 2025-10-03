/*
 * level.c
 *
 *  Created on: 20 de set. de 2022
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

#include "consola.h"
#include "gps.h"
#include "satio.h"
#include "dosage.h"
#include "sat_mssg.h"
#include "satellite.h"

#include "dosage.h"

/* Private define ------------------------------------------------------------*/

#define LVL_FRAME_TIMEOUT	1000 // 10 Seconds

#define _SHORT_AT_TIMEOUT_ 	  10 // 0.1 Second
#define _NEXT_AT_TIMEOUT_ 	 100 // 1 Second
#define _WAIT_AT_TIMEOUT_ 	 300 // 3 Seconds
#define _WAIT_GPS_TIMEOUT_ 12000 // 120 Seconds


/* Private macro -------------------------------------------------------------*/

/* Private enumeration -------------------------------------------------------*/

typedef enum {
   SATELLITE_INIT_st = 1,
   SATELLITE_COMMAND_st,
   SATELLITE_CMD_AT_st,
   SATELLITE_WAIT_AT_st,
   SATELLITE_NEXT_AT_st,
   SATELLITE_CMD_FACTORY_st,
   SATELLITE_WAIT_FACTORY_st,
   SATELLITE_NEXT_FACTORY_st,
   SATELLITE_CMD_QUIET_st,
   SATELLITE_WAIT_QUIET_st,
   SATELLITE_NEXT_QUIET_st,
   SATELLITE_CMD_ECHO_st,
   SATELLITE_WAIT_ECHO_st,
   SATELLITE_NEXT_ECHO_st,
   SATELLITE_CMD_VERBOSE_st,
   SATELLITE_WAIT_VERBOSE_st,
   SATELLITE_NEXT_VERBOSE_st,
   SATELLITE_CMD_MODEL_st,
   SATELLITE_WAIT_MODEL_st,
   SATELLITE_NEXT_MODEL_st,
   SATELLITE_CMD_SOFT_st,
   SATELLITE_WAIT_SOFT_st,
   SATELLITE_NEXT_SOFT_st,
   SATELLITE_CMD_MOBILEID_st,
   SATELLITE_WAIT_MOBILEID_st,
   SATELLITE_NEXT_MOBILEID_st,
   SATELLITE_CMD_INDICATOR_STATUS_st,
   SATELLITE_WAIT_INDICATOR_STATUS_st,
   SATELLITE_NEXT_INDICATOR_STATUS_st,
   SATELLITE_CMD_LOWPOWER_st,
   SATELLITE_WAIT_LOWPOWER_st,
   SATELLITE_NEXT_LOWPOWER_st,
   SATELLITE_CMD_REGUTC_st,
   SATELLITE_WAIT_REGUTC_st,
   SATELLITE_NEXT_REGUTC_st,
   SATELLITE_CMD_REGISTRATION_st,
   SATELLITE_WAIT_REGISTRATION_st,
   SATELLITE_NEXT_REGISTRATION_st,

   SATELLITE_CMD_RXMETRICS_st,
   SATELLITE_WAIT_RXMETRICS_st,
   SATELLITE_NEXT_RXMETRICS_st,

   SATELLITE_CMD_GPS_st,
   SATELLITE_WAIT_GPS_st,
   SATELLITE_NEXT_GPS_st,

   SATELLITE_CMD_UTC_st,
   SATELLITE_WAIT_UTC_st,
   SATELLITE_NEXT_UTC_st,

   SATELLITE_CMD_SATCONTROL_st,
   SATELLITE_WAIT_SATCONTROL_st,
   SATELLITE_NEXT_SATCONTROL_st,

   SATELLITE_CMD_LISTFROMMOBILE_st,
   SATELLITE_WAIT_LISTFROMMOBILE_st,
   SATELLITE_DELAY_LISTFROMMOBILE_st,
   SATELLITE_NEXT_LISTFROMMOBILE_st,
   SATELLITE_CMD_FROMMOBILEDELETE_st,
   SATELLITE_WAIT_FROMMOBILEDELETE_st,
   SATELLITE_NEXT_FROMMOBILEDELETE_st,

   SATELLITE_CMD_FROMMOBILEDELALL_st,
   SATELLITE_WAIT_FROMMOBILEDELALL_st,
   SATELLITE_NEXT_FROMMOBILEDELALL_st,

   SATELLITE_CMD_FROMMOBILESEND_st,
   SATELLITE_WAIT_FROMMOBILESEND_st,
   SATELLITE_NEXT_FROMMOBILESEND_st,

   SATELLITE_CMD_CONTROLSTATE_st,
   SATELLITE_WAIT_CONTROLSTATE_st,
   SATELLITE_NEXT_CONTROLSTATE_st,

   SATELLITE_CMD_FROMMOBILELIST_st,
   SATELLITE_WAIT_FROMMOBILELIST_st,
   SATELLITE_DELAY_FROMMOBILELIST_st,
   SATELLITE_NEXT_FROMMOBILELIST_st,

   SATELLITE_CMD_TOMOBILENEW_st,
   SATELLITE_WAIT_TOMOBILENEW_st,
   SATELLITE_NEXT_TOMOBILENEW_st,

   SATELLITE_CMD_TOMOBILEGET_st,
   SATELLITE_WAIT_TOMOBILEGET_st,
   SATELLITE_NEXT_TOMOBILEGET_st,

   SATELLITE_CMD_TOMOBILERET_st,
   SATELLITE_WAIT_TOMOBILERET_st,
   SATELLITE_NEXT_TOMOBILERET_st,

   }satellite_Enum;




/* Private typedef -----------------------------------------------------------*/



typedef struct {
	satellite_Enum state;
	uint32_t hundredth;
	uint32_t old_hundredth;
	uint32_t delta_h;
	uint32_t timeout;
	uint32_t cmd_retries;
	uint32_t command;
	uint32_t registration_flag;
	uint32_t gps_flag;
	uint32_t send_flag;
	uint32_t ack_flag;
	uint32_t utc_flag;
	uint32_t metrics_flag;
	uint32_t satcontrol_flag;
	uint32_t tomobile_flag;
	uint32_t delall_flag;
	}satellite_machine_typeDef;

typedef struct {
	char date[32];
	char time[32];
	char registration[16];
	char gps[64];
	char mssg_status[8];
	char mssg_state[8];
	char new_mssg[32];
	char list[64];
	int32_t reg_status;
	int32_t message_state;
	char cn_strng[16];
	char samples_strng[16];
	int32_t cn;
	int32_t samples;
	char sin[32];
	}modem_strng_typeDef;


typedef struct {
	char model[32];
	char soft_revision[32];
	char mobile_id[32];
	char msg_name[32];
	uint32_t reg_status;
	uint32_t rxpower;
	 int32_t return_status;
	calendar_date_time_TypeDef time_stamp;
	wgs84_t  latitude;
	wgs84_t  longitude;
	uint32_t message_number;
	int32_t  message_state;
	uint8_t  tomobile[16];
}modem_t_typeDef;


/* Private variables ---------------------------------------------------------*/

satellite_machine_typeDef sat_machine;
modem_t_typeDef mdm_t;


/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

void sprintf_Float(char * buffer, float f, int digits);

/* Private functions ---------------------------------------------------------*/

void
mdm_ResetCmmdArray(void)
{
uint32_t i;

	for(i=0;i<16;i++){
		mdm_t.tomobile[i] = 0;
		}
}

uint8_t *
mdm_GetArrayPtr(void)
{
	return(mdm_t.tomobile);
}

void
mdm_GetMobileID(uint8_t * id)
{
	strncpy(id,mdm_t.mobile_id,32);
}

uint16_t
mdm_GetRxPower(void)
{
	return((uint16_t)mdm_t.rxpower);
	//return((uint16_t)389);
}

uint16_t
mdm_GetRegistrationStatus(void)
{
	return((uint16_t)mdm_t.reg_status);
}

int16_t
mdm_GetReturnStatus(void)
{
	return((int16_t)mdm_t.return_status);
}


int32_t
mdm_GetLatitude(void)
{
	return((int32_t)mdm_t.latitude.dd);
}

int32_t
mdm_GetLongitude(void)
{
	return((int32_t)mdm_t.longitude.dd);
}

void
mdm_UpdateRTCfromUTC(void)
{
	calendar_SetDateAndTime(&mdm_t.time_stamp);
}

void
mdm_GetModemUTCTime(calendar_date_time_TypeDef * time_p)
{
	time_p->year  = mdm_t.time_stamp.year;
	time_p->month = mdm_t.time_stamp.month;
	time_p->day   = mdm_t.time_stamp.day;
	time_p->hour  = mdm_t.time_stamp.hour;
	time_p->min   = mdm_t.time_stamp.min;
	time_p->sec   = mdm_t.time_stamp.sec;
}


void
mdm_SetMssgState(int32_t state)
{
	mdm_t.message_state = state;
}

int32_t
mdm_GetMssgState(void)
{
	return(mdm_t.message_state);
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////



/*
 * Satellite Machine
 */

void
satellite_SetCommand(sat_command_Enum cmmnd)
{
	sat_machine.command = cmmnd;
}


void
satellite_ResetFlag(sat_flags_Enum flag)
{
	if(flag == SAT_REGISTRATION_flag){
		sat_machine.registration_flag = 0;
		}
	if(flag == SAT_GPS_flag){
		sat_machine.gps_flag = 0;
		}
	if(flag == SAT_SEND_flag){
		sat_machine.send_flag = 0;
		}
	if(flag == SAT_ACK_flag){
		sat_machine.ack_flag = 0;
		}
	if(flag == SAT_UTC_flag){
		sat_machine.utc_flag = 0;
		}
	if(flag == SAT_METRICS_flag){
		sat_machine.metrics_flag = 0;
		}
	if(flag == SAT_SATCONTROL_flag){
		sat_machine.satcontrol_flag = 0;
		}
	if(flag == SAT_TOMOBILE_flag){
		sat_machine.tomobile_flag = 0;
		}
	if(flag == SAT_DELALL_flag){
		sat_machine.delall_flag = 0;
		}

	if(flag == SAT_ALL_flags){
		sat_machine.registration_flag = 0;
		sat_machine.gps_flag = 0;
		sat_machine.send_flag = 0;
		sat_machine.ack_flag = 0;
		sat_machine.utc_flag = 0;
		sat_machine.metrics_flag = 0;
		sat_machine.satcontrol_flag = 0;
		sat_machine.tomobile_flag = 0;
		sat_machine.delall_flag = 0;
		}

}


uint32_t
satellite_GetFlag(sat_flags_Enum flag)
{
	if(flag == SAT_REGISTRATION_flag){
		return(sat_machine.registration_flag);
		}
	if(flag == SAT_GPS_flag){
		return(sat_machine.gps_flag);
		}
	if(flag == SAT_SEND_flag){
		return(sat_machine.send_flag);
		}
	if(flag == SAT_ACK_flag){
		return(sat_machine.ack_flag);
		}
	if(flag == SAT_UTC_flag){
		return(sat_machine.utc_flag);
		}
	if(flag == SAT_METRICS_flag){
		return(sat_machine.metrics_flag);
		}
	if(flag == SAT_SATCONTROL_flag){
		return(sat_machine.satcontrol_flag);
		}
	if(flag == SAT_TOMOBILE_flag){
		return(sat_machine.tomobile_flag);
		}
	if(flag == SAT_DELALL_flag){
		return(sat_machine.delall_flag);
		}
	return(0);
}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////



/*
 * Satellite Machine
 */

void
satellite_Machine(void)
{
boolean success;
char debug_buffer[256];
int32_t ret;
int32_t i;
int32_t tmp;
int32_t tmp2;
char strng[64];
char strng2[32];
char * ptr;

	// reset delta time
	sat_machine.delta_h = 0;
	// Hundred Counter
	sat_machine.hundredth = hw_tim_GetHundredthCounter();
	// new hundredth
	if(sat_machine.hundredth > sat_machine.old_hundredth){
		sat_machine.delta_h = sat_machine.hundredth - sat_machine.old_hundredth;
		}
	// new hundredth
	if(sat_machine.old_hundredth > sat_machine.hundredth){
		sat_machine.delta_h = (0x80000000 + sat_machine.hundredth) - sat_machine.old_hundredth;
		}
	// update old counter
	sat_machine.old_hundredth   = sat_machine.hundredth;
	// increment end of transmission timeout
	sat_machine.timeout += sat_machine.delta_h;




	///////////////////////
	// DEBUG ONLY
	///////////////////////
	return;


	switch(sat_machine.state){


	case SATELLITE_INIT_st:

		// default
		sat_machine.state = SATELLITE_INIT_st;
		// reset timeout
		if(sat_machine.timeout > 20){
			// next
			sat_machine.state = SATELLITE_COMMAND_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}
		break;


	case SATELLITE_COMMAND_st:

		// default NONE
		sat_machine.state = SATELLITE_COMMAND_st;


		// REGISTRATION command
		if(sat_machine.command & SAT_REGISTRATION_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_AT_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// GPS command
		if(sat_machine.command & SAT_GPS_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_GPS_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// SEND command
		if(sat_machine.command & SAT_SEND_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILESEND_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// ACK command
		if(sat_machine.command & SAT_ACK_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_LISTFROMMOBILE_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// UTC command
		if(sat_machine.command & SAT_UTC_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_UTC_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// METRICS command
		if(sat_machine.command & SAT_METRICS_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_RXMETRICS_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// METRICS command
		if(sat_machine.command & SAT_SATCONTROL_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_SATCONTROL_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// TOMOBILE command
		if(sat_machine.command & SAT_TOMOBILE_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_TOMOBILENEW_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// DELALL command
		if(sat_machine.command & SAT_DELALL_cmmnd){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILEDELALL_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		// reset COMMAND
		sat_machine.command = SAT_NONE_cmmnd;

		break;


	// Auto Detect baud rate
	case SATELLITE_CMD_AT_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_AT_st;

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"AT CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_AT();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_AT_st;
		}else{
			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;
		}
		break;


	// Wait Baud rate answer
	case SATELLITE_WAIT_AT_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_AT_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"AT OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_AT_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_AT_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Wait Baud rate answer
	case SATELLITE_NEXT_AT_st:

		// next
		sat_machine.state = SATELLITE_NEXT_AT_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_FACTORY_st;
			// next
			// sat_machine.state = SATELLITE_CMD_TOMOBILENEW_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Auto Detect baud rate
	case SATELLITE_CMD_FACTORY_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"FACTORY CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_Factory();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_FACTORY_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait Factory
	case SATELLITE_WAIT_FACTORY_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_FACTORY_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"FACTORY OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_FACTORY_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// go back
			sat_machine.state = SATELLITE_CMD_FACTORY_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_FACTORY_st:

		// next
		sat_machine.state = SATELLITE_NEXT_FACTORY_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_QUIET_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Auto Detect baud rate
	case SATELLITE_CMD_QUIET_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"QUIET CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_Quiet();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_QUIET_st;
		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait Factory
	case SATELLITE_WAIT_QUIET_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_QUIET_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"QUIET OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_QUIET_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// Go back
			sat_machine.state = SATELLITE_CMD_QUIET_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Wait Baud rate answer
	case SATELLITE_NEXT_QUIET_st:

		// next
		sat_machine.state = SATELLITE_NEXT_QUIET_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_ECHO_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;



	// Echo
	case SATELLITE_CMD_ECHO_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"ECHO CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_Echo();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_ECHO_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait Echo
	case SATELLITE_WAIT_ECHO_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_ECHO_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"ECHO OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_ECHO_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_ECHO_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_ECHO_st:

		// next
		sat_machine.state = SATELLITE_NEXT_ECHO_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_VERBOSE_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;



	// Verbose
	case SATELLITE_CMD_VERBOSE_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"VERBOSE CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_Verbose();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_VERBOSE_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait Echo
	case SATELLITE_WAIT_VERBOSE_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_VERBOSE_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"VERBOSE OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_VERBOSE_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_VERBOSE_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_VERBOSE_st:

		// next
		sat_machine.state = SATELLITE_NEXT_VERBOSE_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_MODEL_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Verbose
	case SATELLITE_CMD_MODEL_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"MODEL CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_Model();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_MODEL_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait Echo
	case SATELLITE_WAIT_MODEL_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_MODEL_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"MODEL OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractModel(mdm_t.model);

			sprintf(debug_buffer,"MODEL %s",mdm_t.model);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_MODEL_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_MODEL_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_MODEL_st:

		// next
		sat_machine.state = SATELLITE_NEXT_MODEL_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_SOFT_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Verbose
	case SATELLITE_CMD_SOFT_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"SOFT CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_SoftwareRevision();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_SOFT_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait Echo
	case SATELLITE_WAIT_SOFT_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_SOFT_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"SOFT OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractSoftwareRevision(mdm_t.soft_revision);

			sprintf(debug_buffer,"SOFTWARE %s",mdm_t.soft_revision);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);


			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_SOFT_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_SOFT_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_SOFT_st:

		// next
		sat_machine.state = SATELLITE_NEXT_SOFT_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_MOBILEID_st;
			//
			sat_machine.timeout = 0;
			sat_machine.cmd_retries=0;
			}

		break;


	// Mobile ID
	case SATELLITE_CMD_MOBILEID_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"MOBILE ID CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_SerialNumber();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_MOBILEID_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_MOBILEID_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_MOBILEID_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"MOBILE ID OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractSerialNumber(mdm_t.mobile_id);

			sprintf(debug_buffer,"MOBILE_ID %s",mdm_t.mobile_id);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_MOBILEID_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_MOBILEID_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_MOBILEID_st:

		// next
		sat_machine.state = SATELLITE_NEXT_MOBILEID_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_INDICATOR_STATUS_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Message Indicator Status
	case SATELLITE_CMD_INDICATOR_STATUS_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"INDICATOR STATUS CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_IndicatorStatus();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_INDICATOR_STATUS_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_INDICATOR_STATUS_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_INDICATOR_STATUS_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"STATUS OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractIndicatorStatus(strng);

			sprintf(debug_buffer,"STATUS %s",strng);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_INDICATOR_STATUS_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_INDICATOR_STATUS_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_INDICATOR_STATUS_st:

		// next
		sat_machine.state = SATELLITE_NEXT_INDICATOR_STATUS_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_LOWPOWER_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Message Indicator Status
	case SATELLITE_CMD_LOWPOWER_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"LOWPOWER CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_LowPower();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_LOWPOWER_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_LOWPOWER_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_LOWPOWER_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"LOWPOWER OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_LOWPOWER_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_LOWPOWER_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_LOWPOWER_st:

		// next
		sat_machine.state = SATELLITE_NEXT_LOWPOWER_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_REGUTC_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// UTC
	case SATELLITE_CMD_REGUTC_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"UTC CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_UTC();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_REGUTC_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait UTC
	case SATELLITE_WAIT_REGUTC_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_REGUTC_st;

		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"UTC OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractUTC(&mdm_t.time_stamp);

			sprintf(debug_buffer,"DATE: %d/%d/%d",(int)mdm_t.time_stamp.year,(int)mdm_t.time_stamp.month,(int)mdm_t.time_stamp.day);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf(debug_buffer,"TIME: %d:%d:%d",(int)mdm_t.time_stamp.hour,(int)mdm_t.time_stamp.min,(int)mdm_t.time_stamp.sec);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);


			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_REGUTC_st;
			}

		// ERROR
		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"UTC ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_REGUTC_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_REGUTC_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_REGUTC_st:

		// next
		sat_machine.state = SATELLITE_NEXT_REGUTC_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_REGISTRATION_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Registration
	case SATELLITE_CMD_REGISTRATION_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_REGISTRATION_st;

		if(sat_machine.cmd_retries < 3) {
			// print
			strcpy(debug_buffer,"REGISTRATION CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_Registration();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_REGISTRATION_st;
		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;
		}

		break;


	// Wait Registration answer
	case SATELLITE_WAIT_REGISTRATION_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_REGISTRATION_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"REGISTRATION OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractRegistration(strng);

			// print
			sprintf(debug_buffer,"REG: %s",strng);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			mdm_t.reg_status = atoi(strng);

			// print
			sprintf(debug_buffer,"STS: %d",(int)mdm_t.reg_status);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			/*
			if(modem_t.reg_status == 10){
				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_NEXT_REGISTRATION_st;
			}else{
				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_CMD_AT_st;
			}
			*/

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_REGISTRATION_st;

			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_REGISTRATION_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_REGISTRATION_st:

		// next
		sat_machine.state = SATELLITE_NEXT_REGISTRATION_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_COMMAND_st;
			//
			sat_machine.registration_flag = 1;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	///////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////

	// UTC
	case SATELLITE_CMD_UTC_st:

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"UTC CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_UTC();

			// Reset Modem UTC Time
			mdm_t.time_stamp.year  = 0;
			mdm_t.time_stamp.month = 0;
			mdm_t.time_stamp.day   = 0;
			mdm_t.time_stamp.hour  = 0;
			mdm_t.time_stamp.min   = 0;
			mdm_t.time_stamp.sec   = 0;

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_UTC_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait UTC
	case SATELLITE_WAIT_UTC_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_UTC_st;

		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"UTC OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractUTC(&mdm_t.time_stamp);

			sprintf(debug_buffer,"DATE: %d/%d/%d",(int)mdm_t.time_stamp.year,(int)mdm_t.time_stamp.month,(int)mdm_t.time_stamp.day);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf(debug_buffer,"TIME: %d:%d:%d",(int)mdm_t.time_stamp.hour,(int)mdm_t.time_stamp.min,(int)mdm_t.time_stamp.sec);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);


			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_UTC_st;
			}

		// ERROR
		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"UTC ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);


			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_UTC_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_UTC_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_UTC_st:

		// next
		sat_machine.state = SATELLITE_NEXT_UTC_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_COMMAND_st;
			//
			sat_machine.utc_flag = 1;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	///////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////


	// Rx Metrics of Last Minute
	case SATELLITE_CMD_RXMETRICS_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_RXMETRICS_st;

		if(sat_machine.cmd_retries < 3){
			// print
			strcpy(debug_buffer,"RX METRICS CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// Last Hour
			satio_RxMetricsLastHour();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_RXMETRICS_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}
		break;


	// Wait Baud rate answer
	case SATELLITE_WAIT_RXMETRICS_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_RXMETRICS_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"RX METRICS OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractRxMetricsLastMinute(strng, strng2);

			// print
			sprintf(debug_buffer,"CN: %s SAMPLES: %s",strng,strng2);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			tmp  = atoi(strng);
			tmp2 = atoi(strng2);

			// Quality dB * 100
			mdm_t.rxpower = (tmp / tmp2) / 10;
			// print
			sprintf(debug_buffer,"%d / %d = [dB] %d",(int)tmp,(int)tmp2,(int)mdm_t.rxpower);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_RXMETRICS_st;

			}

		// ERROR
		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"UTC ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_RXMETRICS_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_RXMETRICS_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next RX Metrics
	case SATELLITE_NEXT_RXMETRICS_st:

		// next
		sat_machine.state = SATELLITE_NEXT_RXMETRICS_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_COMMAND_st;
			//
			sat_machine.metrics_flag = 1;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	///////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////


	// Sat Control is the same as Registration
	case SATELLITE_CMD_SATCONTROL_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_SATCONTROL_st;

		if(sat_machine.cmd_retries < 3) {
			// print
			strcpy(debug_buffer,"SAT CONTROL CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_Registration();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_SATCONTROL_st;
		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;
		}

		break;


	// Wait Registration answer
	case SATELLITE_WAIT_SATCONTROL_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_SATCONTROL_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"SAT CONTROL OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ExtractRegistration(strng);

			// print
			sprintf(debug_buffer,"REG: %s",strng);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			mdm_t.reg_status = atoi(strng);

			// print
			sprintf(debug_buffer,"STS: %d",(int)mdm_t.reg_status);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			/*
			if(modem_t.reg_status == 10){
				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_NEXT_REGISTRATION_st;
			}else{
				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_CMD_AT_st;
			}
			*/

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_SATCONTROL_st;

			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_SATCONTROL_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_SATCONTROL_st:

		// next
		sat_machine.state = SATELLITE_NEXT_SATCONTROL_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_COMMAND_st;
			//
			sat_machine.satcontrol_flag = 1;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	///////////////////////////////////////////////////////////
	///////////////////////////////////////////////////////////



	// GPS
	case SATELLITE_CMD_GPS_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_GPS_st;

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"GPS CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_GPS();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_GPS_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_GPS_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_GPS_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"GPS OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// Latitude and Longitude Pointers
			satio_ExtractGPS(&mdm_t.time_stamp,&mdm_t.latitude,&mdm_t.longitude);

			gps_ConvertToDecimal(&mdm_t.latitude);
			gps_ConvertToDecimal(&mdm_t.longitude);

			// print LATITUDE
			/*
			sprintf(debug_buffer,"LAT: %d ",(int)lati_p->degrees);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf_Float(debug_buffer, lati_p->minutes, 4);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf(debug_buffer," %c",lati_p->hemisphere);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);
			*/

			sprintf(debug_buffer,"LAT: %d", (int)mdm_t.latitude.dd);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			/*
			// print LONGITUDE
			sprintf(debug_buffer,"LONG: %d ",(int)longi_p->degrees);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf_Float(debug_buffer, longi_p->minutes, 4);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf(debug_buffer," %c",longi_p->hemisphere);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);
			*/

			sprintf(debug_buffer,"LONG: %d", (int)mdm_t.longitude.dd);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf(debug_buffer,"DATE: %d/%d/%d",(int)mdm_t.time_stamp.year,(int)mdm_t.time_stamp.month,(int)mdm_t.time_stamp.day);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sprintf(debug_buffer,"TIME: %d:%d:%d",(int)mdm_t.time_stamp.hour,(int)mdm_t.time_stamp.min,(int)mdm_t.time_stamp.sec);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);



			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			// next
			sat_machine.state = SATELLITE_NEXT_GPS_st;

			}

		// Wait for success
		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"GPS ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			// next
			sat_machine.state = SATELLITE_COMMAND_st;

			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_GPS_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_GPS_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Wait Baud rate answer
	case SATELLITE_NEXT_GPS_st:

		// next
		sat_machine.state = SATELLITE_NEXT_GPS_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			// GO BACK TO COMMAND STATE
			///////////////////////////////////////////////////////
			sat_machine.state = SATELLITE_COMMAND_st;
			// GPS Flag
			sat_machine.gps_flag = 1;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	///////////////////////////////////////////////////////
	///////////////////////////////////////////////////////


	// Message SEND
	case SATELLITE_CMD_FROMMOBILESEND_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_FROMMOBILESEND_st;

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"FROMMOBILESEND CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// satellite_BuildMessage1();
			// satellite_BuildMessage2();
			// satellite_PayloadToBase64();

			// mdm_t.message_number++;
			// satmssg_FromMobileSend(mdm_t.message_number);
			satmssg_FromMobileSend();

			// Default value
			mdm_t.return_status = 0;

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_FROMMOBILESEND_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_FROMMOBILESEND_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_FROMMOBILESEND_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"FROMMOBILESEND OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// Success value
			mdm_t.return_status = 1;

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			// next
			sat_machine.state = SATELLITE_NEXT_FROMMOBILESEND_st;

			}

		// Wait for success
		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"FROMMOBILESEND ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// Failure value
			mdm_t.return_status = -1;

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			// next
			sat_machine.state = SATELLITE_NEXT_FROMMOBILESEND_st;

			}

		// reset timeout
		if(sat_machine.timeout > 300){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILESEND_st;
			//
			sat_machine.timeout = 0;
			}
		break;

	// Wait Baud rate answer
	case SATELLITE_NEXT_FROMMOBILESEND_st:

		// next
		sat_machine.state = SATELLITE_NEXT_FROMMOBILESEND_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_COMMAND_st;
			//
			sat_machine.send_flag = 1;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	///////////////////////////////////////////////////////
	///////////////////////////////////////////////////////


	// from Mobile LIST before send
	case SATELLITE_CMD_LISTFROMMOBILE_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_LISTFROMMOBILE_st;

		if(sat_machine.cmd_retries < 3){

			ptr = dosage_GetMssgName();

			// print
			sprintf(debug_buffer,"FROMMOBILELISTBYNAME CMD %s",ptr);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_FromMobileListByName(ptr);

			// Default value
			mdm_t.return_status = 0;

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_LISTFROMMOBILE_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_LISTFROMMOBILE_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_LISTFROMMOBILE_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"LIST OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);
			// Extract
			ret = satio_ExtractFromMobileListWithName(strng2,strng);

			// Default value
			mdm_t.return_status = 0;

			// Device is registered in satellite network
			if(ret<0){

				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;

				mdm_t.return_status = -1;
				// Set message state
				mdm_SetMssgState(-1);

				// machine state timeout
				/////////////////////////////////////////////////////////
				// sat_machine.state   = SATELLITE_DELAY_FROMMOBILEPREV_st;
				// machine state timeout

				// print
				strcpy(debug_buffer,"LIST ERROR");
				// Concatenate string
				console_SatelliteDebug(debug_buffer);
				// machine state timeout
				sat_machine.state   = SATELLITE_NEXT_LISTFROMMOBILE_st;
				}

			// No Messages to List
			if(ret==0){
				// print
				strcpy(debug_buffer,"NO MSSG");
				// Concatenate string
				console_SatelliteDebug(debug_buffer);

				// NO Messages
				mdm_t.return_status = 0;
				// Set message state
				mdm_SetMssgState(0);

				//
				sat_machine.ack_flag = 1;
				//
				sat_machine.timeout = 0;
				//
				sat_machine.cmd_retries = 0;
				//
				sat_machine.state   = SATELLITE_COMMAND_st;
				}


			if(ret>0){
				// print
				sprintf(debug_buffer,"MSSG_NAME: %s",strng2);
				// Concatenate string
				console_SatelliteDebug(debug_buffer);
				// print
				sprintf(debug_buffer,"MSSG_STS: %s",strng);
				// Concatenate string
				console_SatelliteDebug(debug_buffer);

				tmp = atoi(strng);
				// print
				sprintf(debug_buffer,"STATE: %d",(int)tmp);
				// Concatenate string
				console_SatelliteDebug(debug_buffer);

				// Messages status - 4 = Ready To send
				// Messages status - 5 = Sending
				// Messages status - 6 = Completed
				// Messages status - 7 = Failed
				mdm_t.return_status = tmp;
				// Set message state
				mdm_SetMssgState(tmp);

				if((tmp == 6)||(tmp == 7)){
					sat_machine.cmd_retries = 0;
					sat_machine.timeout = 0;
					// machine state timeout
					sat_machine.state   = SATELLITE_NEXT_LISTFROMMOBILE_st;

					}else{

					sat_machine.cmd_retries = 0;
					sat_machine.timeout = 0;
					// machine state timeout
					/////////////////////////////////////////////////////////
					// sat_machine.state   = SATELLITE_DELAY_FROMMOBILEPREV_st;
					// machine state timeout
					//
					sat_machine.ack_flag = 1;
					sat_machine.state   = SATELLITE_COMMAND_st;
					// sat_machine.state   = SATELLITE_NEXT_LISTFROMMOBILE_st;
					}
				}
			}

		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			strcpy(debug_buffer,"LIST ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;

			mdm_t.return_status = -1;
			// Set message state
			mdm_SetMssgState(-1);

			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_LISTFROMMOBILE_st;
			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_LISTFROMMOBILE_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_LISTFROMMOBILE_st:

		// next
		sat_machine.state = SATELLITE_NEXT_LISTFROMMOBILE_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILEDELETE_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// Message Delete
	case SATELLITE_CMD_FROMMOBILEDELETE_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_FROMMOBILEDELETE_st;

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"FROMMOBILEDELETE CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// satio_FromMobileDeleteAll();
			satio_FromMobileDeleteByName(strng2);

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_FROMMOBILEDELETE_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_FROMMOBILEDELETE_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_FROMMOBILEDELETE_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print

			strcpy(debug_buffer,"FROMMOBILEDELETE OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			// next
			sat_machine.state = SATELLITE_NEXT_FROMMOBILEDELETE_st;

			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILEDELETE_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_FROMMOBILEDELETE_st:

		// next
		sat_machine.state = SATELLITE_NEXT_FROMMOBILEDELETE_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){

			// next
			sat_machine.state = SATELLITE_COMMAND_st;

			sat_machine.ack_flag = 1;

			// next
			// Check List Again
			// sat_machine.state = SATELLITE_CMD_LISTFROMMOBILE_st;

			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////

	// Message Delete
	case SATELLITE_CMD_FROMMOBILEDELALL_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_FROMMOBILEDELALL_st;

		if(sat_machine.cmd_retries < 3){

			// print
			strcpy(debug_buffer,"FROMMOBILEDELALL CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_FromMobileDeleteAll();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_FROMMOBILEDELALL_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;

	// Wait
	case SATELLITE_WAIT_FROMMOBILEDELALL_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_FROMMOBILEDELALL_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print

			strcpy(debug_buffer,"FROMMOBILEDELALL OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			// next
			sat_machine.state = SATELLITE_NEXT_FROMMOBILEDELALL_st;

			}

		// reset timeout
		if(sat_machine.timeout > _WAIT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILEDELALL_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_FROMMOBILEDELALL_st:

		// next
		sat_machine.state = SATELLITE_NEXT_FROMMOBILEDELALL_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){

			// next
			sat_machine.state = SATELLITE_COMMAND_st;

			sat_machine.delall_flag = 1;

			// next
			// Check List Again
			// sat_machine.state = SATELLITE_CMD_LISTFROMMOBILE_st;

			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////


	// from Mobile LIST
	case SATELLITE_CMD_FROMMOBILELIST_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_FROMMOBILELIST_st;

		if(sat_machine.cmd_retries < 3){

			// print
			sprintf(debug_buffer,"\r\n FROMMOBILELIST CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_FromMobileListAll();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_FROMMOBILELIST_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_CMD_INDICATOR_STATUS_st;

		}

		break;


	// Wait
	case SATELLITE_WAIT_FROMMOBILELIST_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_FROMMOBILELIST_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"FROMMOBILELIST OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// Extract
			satio_ExtractFromMobileList(strng);

			// print
			sprintf(debug_buffer,"MSSG_STS: %s",strng);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			tmp = atoi(strng);

			// print
			sprintf(debug_buffer,"STATES: %d",(int)tmp);
			// Concatenate string
			console_SatelliteDebug(debug_buffer);


			// Message has been Sent
			if(tmp == 6){

				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_NEXT_FROMMOBILELIST_st;

				}else{

				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_DELAY_FROMMOBILELIST_st;
				}


			}

		// reset timeout
		if(sat_machine.timeout > 300){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILELIST_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Delay
	case SATELLITE_DELAY_FROMMOBILELIST_st:

		// next
		sat_machine.state = SATELLITE_DELAY_FROMMOBILELIST_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_FROMMOBILELIST_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_FROMMOBILELIST_st:

		// next
		sat_machine.state = SATELLITE_NEXT_FROMMOBILELIST_st;

		// reset timeout
		if(sat_machine.timeout > 100){
			// next
			///////////////////////////////////////////////////////
			// sat_machine.state = SATELLITE_CMD_INDICATOR_STATUS_st;
			//
			// To Mobile NEW Message
			sat_machine.state = SATELLITE_CMD_TOMOBILENEW_st;
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////


	// To Mobile NEW Message
	case SATELLITE_CMD_TOMOBILENEW_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_TOMOBILENEW_st;

		if(sat_machine.cmd_retries < 3){

			// print
			sprintf(debug_buffer,"TOMOBILENEW CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ToMobileNew();

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_TOMOBILENEW_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;

	// Wait
	case SATELLITE_WAIT_TOMOBILENEW_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_TOMOBILENEW_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"TOMOBILENEW OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// Extract
			ret = satio_ExtractToMobileNew(mdm_t.msg_name);

			if(ret > 0){
				// print
				sprintf(debug_buffer,"NEW MSSG: %s",mdm_t.msg_name);
				// Concatenate string
				console_SatelliteDebug(debug_buffer);

				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_NEXT_TOMOBILENEW_st;

				}else{

				// print
				sprintf(debug_buffer,"NO MESSAGES");
				// Concatenate string
				console_SatelliteDebug(debug_buffer);
				//
				sat_machine.tomobile_flag = 1;
				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_COMMAND_st;
				}

			}

		// reset timeout
		if(sat_machine.timeout > 300){
			// next
			sat_machine.state = SATELLITE_CMD_TOMOBILENEW_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_TOMOBILENEW_st:

		// next
		sat_machine.state = SATELLITE_NEXT_TOMOBILENEW_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_CMD_TOMOBILEGET_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	// To Mobile Get Message
	case SATELLITE_CMD_TOMOBILEGET_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_TOMOBILEGET_st;

		if(sat_machine.cmd_retries < 3){

			// print
			sprintf(debug_buffer,"TOMOBILEGET CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ToMobileGet(mdm_t.msg_name);

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_TOMOBILEGET_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_COMMAND_st;

		}

		break;

	// Wait
	case SATELLITE_WAIT_TOMOBILEGET_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_TOMOBILEGET_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"TOMOBILEGET OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			// Extract
			tmp = satio_ExtractToMobileGet(strng2,strng);

			if(tmp>0){
				// print
				sprintf(debug_buffer,"MSSG_SIN: %s",strng2);
				// Concatenate string
				console_SatelliteDebug(debug_buffer);
				//tmp = atoi(strng2);
				// print
				sprintf(debug_buffer,"MSSG: %s ",strng);
				// Concatenate string
				console_SatelliteDebug(debug_buffer);

				tmp = satmssg_AsciiHexToHex(strng, mdm_t.tomobile);

				// print
				sprintf(debug_buffer,"LEN: %d ",(int)tmp);
				// Concatenate string
				console_SatelliteDebug(debug_buffer);

				for(i=0;i<tmp;i++){
					printf("%d,",mdm_t.tomobile[i]);
					}

				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_NEXT_TOMOBILEGET_st;

				}else{

				sat_machine.cmd_retries = 0;
				sat_machine.timeout = 0;
				// machine state timeout
				sat_machine.state   = SATELLITE_COMMAND_st;
				}
			}

		// ERROR
		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"\r\n TOMOBILEGET ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_COMMAND_st;
			}

		// reset timeout
		if(sat_machine.timeout > 300){
			// next
			sat_machine.state = SATELLITE_CMD_TOMOBILEGET_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_TOMOBILEGET_st:

		// next
		sat_machine.state = SATELLITE_NEXT_TOMOBILEGET_st;

		// reset timeout
		if(sat_machine.timeout > _SHORT_AT_TIMEOUT_){
			// next
			sat_machine.state = SATELLITE_COMMAND_st;
			//
			sat_machine.tomobile_flag = 1;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	////////////////////////////////////////////////////////////
	////////////////////////////////////////////////////////////


	// To Mobile Retrieve Message
	case SATELLITE_CMD_TOMOBILERET_st:

		// default state
		sat_machine.state   = SATELLITE_CMD_TOMOBILERET_st;

		if(sat_machine.cmd_retries < 3){

			// print
			sprintf(debug_buffer,"\r\n TOMOBILERET CMD");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			satio_ToMobileRetrieve(mdm_t.msg_name);

			sat_machine.timeout = 0;
			sat_machine.cmd_retries++;
			sat_machine.state = SATELLITE_WAIT_TOMOBILERET_st;

		}else{

			sat_machine.timeout = 0;
			sat_machine.cmd_retries = 0;
			sat_machine.state = SATELLITE_CMD_INDICATOR_STATUS_st;

		}

		break;

	// Wait
	case SATELLITE_WAIT_TOMOBILERET_st:

		// default state
		sat_machine.state   = SATELLITE_WAIT_TOMOBILERET_st;
		// Wait for success
		success = satio_CheckForAnswer("OK");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"\r\n TOMOBILERET OK");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_TOMOBILERET_st;
			}

		// ERROR
		success = satio_CheckForAnswer("ERROR");
		if(success == TRUE){
			// print
			sprintf(debug_buffer,"\r\n TOMOBILERET ERROR");
			// Concatenate string
			console_SatelliteDebug(debug_buffer);

			sat_machine.cmd_retries = 0;
			sat_machine.timeout = 0;
			// machine state timeout
			sat_machine.state   = SATELLITE_NEXT_TOMOBILERET_st;
			}

		// reset timeout
		if(sat_machine.timeout > 300){
			// next
			sat_machine.state = SATELLITE_CMD_TOMOBILERET_st;
			//
			sat_machine.timeout = 0;
			}

		break;

	// Next
	case SATELLITE_NEXT_TOMOBILERET_st:

		// next
		sat_machine.state = SATELLITE_NEXT_TOMOBILERET_st;

		// reset timeout
		if(sat_machine.timeout > 100){
			// next
			sat_machine.state = SATELLITE_CMD_TOMOBILENEW_st;
			//
			sat_machine.timeout = 0;
			//
			sat_machine.cmd_retries = 0;
			}

		break;


	default:

		satellite_ResetFlag(SAT_ALL_flags);

		sat_machine.state = SATELLITE_INIT_st;
		// reset timeout
		sat_machine.timeout = 0;
		sat_machine.cmd_retries = 0;
		break;

	}


}

