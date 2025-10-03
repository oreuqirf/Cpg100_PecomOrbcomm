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
#include <ctype.h>

#include "calendar.h"
#include "level.h"
#include "analog.h"

/* Private define ------------------------------------------------------------*/

#define LVL_FRAME_TIMEOUT	1000 // 10 Seconds

#define _LEVEL_UART_ USART4

#define LEVEL_WRITE_UART(x)         hw_usart_WriteByteToUART4((uint8_t)x)
#define LEVEL_UART_IT_ENABLE()      hw_usart_StartCOM4Now()
#define LEVEL_UART_RX_BUSY()        hw_usart_IsRx4BufferBusy()
#define LEVEL_READ_UART()           hw_usart_ReadByteFromUART4()


/* Private macro -------------------------------------------------------------*/

/* Private enumeration -------------------------------------------------------*/

typedef enum {
   LVL_INIT_st,
   LVL_START_ACQUISITION_st,
   LVL_ACQUIRE_st,
   LVL_STOP_ACQUISITION_st,
   LVL_AVERAGE_st,
   }lvl_Enum;

/* Private typedef -----------------------------------------------------------*/

typedef struct {
   	uint8_t  ch;
   	uint8_t  byte_counter;
   	uint8_t  strng[16];
   	uint32_t sample[16];
   	uint32_t acquisition;
   	uint32_t sample_cntr;
   	uint32_t average;
   	}level_frame_typeDef;

typedef struct {
	lvl_Enum state;
	uint32_t hundredth;
	uint32_t old_hundredth;
	uint32_t delta_h;
	uint32_t timeout;
	}level_machine_typeDef;

/* Private variables ---------------------------------------------------------*/

level_typeDef level_t;
level_frame_typeDef lvl_frame;
level_machine_typeDef lvl_machine;

level_pd_typeDef level_pd;
temp_pd_typeDef temp_pd;
temp_pd_typeDef temp_sensor;

// ambient

/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/



level_pd_typeDef *
level_pd_GetLevelPtr(void)
{
	return(&level_pd);
}

int16_t
level_GetDPLevel(void)
{
	return(level_pd.eu);
}

void
level_pd_EU(void)
{
float flt3;
float flt2;
float flt1;
int32_t tmp;

	// Differential Pressure Level
	level_pd.raw = analog_GetMeanValue(0);

	// ADC Channel to Engineer Unit
	flt2  = (float)(level_pd.eumax - level_pd.eumin);
	flt2 /= 1000;
	flt1  = (float)(level_pd.rawmax - level_pd.rawmin);
	flt2 /= flt1;
	flt3  = (float)(level_pd.raw - level_pd.rawmin);
	flt3 *= flt2;
	flt3 += (float)level_pd.eumin;

	level_pd.eu = (int32_t)flt3;


	// Fluid Temperature
	temp_pd.raw  = analog_GetMeanValue(1);

	tmp  = temp_pd.raw * 5;
	tmp /= 4;
	tmp -= 2730;

	temp_pd.eu = tmp;

	// Sensor Temperature
	temp_sensor.raw  = analog_GetMeanValue(2);

	tmp  = temp_sensor.raw * 5;
	tmp /= 4;
	tmp -= 2730;

	temp_sensor.eu = tmp;


}

void
level_pd_ManufacturerConfiguration(void)
{
	level_pd.eumax  =  995000;
	level_pd.eumin  =       0;
	level_pd.rawmax =    4085;
	level_pd.rawmin =     959;
}


temp_pd_typeDef *
temp_pd_GetTempPtr(void)
{
	return(&temp_pd);
}


int16_t
temp_pd_GetTemp(void)
{
	return(temp_pd.eu);
}


temp_pd_typeDef *
temp_sensor_GetTempPtr(void)
{
	return(&temp_sensor);
}


int16_t
temp_sensor_GetTemp(void)
{
	return(temp_sensor.eu);
}





//////////////////////////////////////////////////////////////////////////////////////////////////


level_typeDef *
level_GetLevelPtr(void)
{
	return(&level_t);
}

int16_t
level_GetLevel(void)
{
int16_t tmp;

	tmp = level_t.level_zero - level_t.level;
	return(tmp);
}


int16_t
level_GetLevelZero(void)
{
	return(level_t.level_zero);
}

int16_t *
level_GetLevelZeroPointer(void)
{
	return(&level_t.level_zero);
}

void
level_SetLevelZero(int16_t zero)
{
	level_t.level_zero = zero;
}


int16_t
level_GetTemperature(void)
{
int16_t tmp;

	tmp  = level_t.temperature;
	tmp /= 10;
	return(tmp);
}

void
level_GetTimeStamp(calendar_date_time_TypeDef * time_p)
{
	time_p->year  = level_t.time_stamp.year;
	time_p->month = level_t.time_stamp.month;
	time_p->day   = level_t.time_stamp.day;
	time_p->hour  = level_t.time_stamp.hour;
	time_p->min   = level_t.time_stamp.min;
	time_p->sec   = level_t.time_stamp.sec;
}

int16_t
level_GetAverage(void)
{
	return(lvl_frame.average);
}

void
level_ResetAverageCntr(void)
{
	lvl_frame.sample_cntr = 0;
}


int32_t
level_Average(uint32_t value)
{
int32_t i;
int32_t tmp;

	if(lvl_frame.sample_cntr < 16){

		// input
		lvl_frame.sample[lvl_frame.sample_cntr] = value;
		// increment sample counter
		lvl_frame.sample_cntr++;

		}else{
			// scroll before input
			for(i=0;i<15;i++){
				lvl_frame.sample[i] = lvl_frame.sample[i+1];
				}
			lvl_frame.sample[15] = value;

		}

	// average
	tmp = 0;
	for(i=0;i<lvl_frame.sample_cntr;i++){
		tmp += lvl_frame.sample[i];
		}
	tmp /= lvl_frame.sample_cntr;
	//
	lvl_frame.average = tmp;
	return(tmp);
}


int32_t
lvl_Decode(uint8_t * source, uint16_t * lvl, int16_t * temp )
{
uint32_t len;
uint32_t rbytes;
uint8_t buffer[8];
uint8_t * target;

	// string length
	len = strlen((char*)source);
	// read bytes
	rbytes = 0;

	// error
	if(len<4){
		return(-1);
		}

	// start of frame
	while((rbytes<len)&(*source != ':')){
		source++;
		rbytes++;
		}
	// error
	if(rbytes>=len){
		return(-1);
		}
	// skip ':' character
	source++;
	rbytes++;
	// pointer
	target = buffer;
	// level
	while((rbytes<len)&(*source !=';')){
		if(isdigit(*source)){
			*target++ = *source;
			}
		source++;
		rbytes++;
		}
	// end of string
	*target = '\0';
	// error
	if(rbytes>=len){
		return(-1);
		}

	// level
	*lvl = atoi((char*)buffer);

	// skip ';' character
	source++;
	rbytes++;

	// pointer
	target = buffer;
	// temperature
	while((rbytes<len)&(*source !='\0')){
		if(isdigit(*source)){
			*target++ = *source;
			}
		source++;
		rbytes++;
		}
	// end of string
	*target = '\0';
	// error
	if(rbytes>len){
		return(-1);
		}
	// temperature
	*temp = atoi((char*)buffer);

	return(1);

}

void
level_MachineInit(void)
{
	// Reset Average
	level_ResetAverageCntr();
	// default
	lvl_machine.state = LVL_INIT_st;
}

/*
 * Level Machine
 */

void
level_Machine(void)
{
int32_t ret;
int32_t value;

	// reset delta time
	lvl_machine.delta_h = 0;
	// Hundred Counter
	lvl_machine.hundredth = hw_tim_GetHundredthCounter();
	// new hundredth
	if(lvl_machine.hundredth > lvl_machine.old_hundredth){
		lvl_machine.delta_h = lvl_machine.hundredth - lvl_machine.old_hundredth;
		}
	// new hundredth
	if(lvl_machine.old_hundredth > lvl_machine.hundredth){
		lvl_machine.delta_h = (0x80000000 + lvl_machine.hundredth) - lvl_machine.old_hundredth;
		}
	// update old counter
	lvl_machine.old_hundredth   = lvl_machine.hundredth;
	// increment end of transmission timeout
	lvl_machine.timeout += lvl_machine.delta_h;


	switch(lvl_machine.state){


	case LVL_INIT_st:

		// string initialization
		lvl_frame.strng[0] = '\0';
		// reset timeout
		lvl_machine.timeout = 0;
		// next
		lvl_machine.state = LVL_START_ACQUISITION_st;
		break;


	case LVL_START_ACQUISITION_st:

		// default
		lvl_machine.state = LVL_START_ACQUISITION_st;

		// Any character waiting on serial port
		if(LEVEL_UART_RX_BUSY()){
			// Read byte
			lvl_frame.ch = LEVEL_READ_UART();

			if(lvl_frame.ch == ':'){
				// reset string
				lvl_frame.strng[0] = ':';
				// reset byte counter
				lvl_frame.byte_counter = 1;
				// reset timeout
				lvl_machine.timeout = 0;
				// next
				lvl_machine.state = LVL_ACQUIRE_st;
				}
			}

		if(lvl_machine.timeout > LVL_FRAME_TIMEOUT){
			lvl_machine.state = LVL_START_ACQUISITION_st;
			// reset timeout
			lvl_machine.timeout = 0;
			}


		break;

	case LVL_ACQUIRE_st:

		// default
		lvl_machine.state = LVL_ACQUIRE_st;

		// Any character waiting on serial port
		if(LEVEL_UART_RX_BUSY()){
			// Read byte
			lvl_frame.ch = LEVEL_READ_UART();

			if((lvl_frame.ch == 0x0D)||(lvl_frame.ch == 0x0A)){
				lvl_frame.strng[lvl_frame.byte_counter] = '\0';
				// default
				lvl_machine.state = LVL_AVERAGE_st;
				}else{
				// store character
				lvl_frame.strng[lvl_frame.byte_counter] = lvl_frame.ch;
				// increment
				lvl_frame.byte_counter++;
				}
			}

		if(lvl_machine.timeout > LVL_FRAME_TIMEOUT){
			lvl_machine.state = LVL_START_ACQUISITION_st;
			// reset timeout
			lvl_machine.timeout = 0;
			// level status
			// level_t.status   = 0;
			}
		break;


	case LVL_AVERAGE_st:


		ret = lvl_Decode(lvl_frame.strng, &level_t.level, &level_t.temperature);

		if(ret > 0){
			// update RTC
			hw_rtc_UpdateDateAndTime();
			// Time stamp
			calendar_GetDateAndTime(&level_t.time_stamp);

			// value = zero - level
			value = level_t.level_zero - level_t.level;
			// Average Input
			level_Average(value);
			// level_Average(level_t.level);
			}

		lvl_machine.state = LVL_START_ACQUISITION_st;
		break;

	default:
		// Reset Average
		level_ResetAverageCntr();
		lvl_machine.state = LVL_INIT_st;
		break;

	}


}




