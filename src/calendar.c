/******************************************************************************
* File Name          : calendar.c
* Author             : FRiq
* Version            : V0.0.1
* Date               : 23/05/2013
* Description        : Calendar Real Time Clock Routines
********************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
#define _CALENDAR_DEBUG_

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
calendar_date_time_TypeDef date_t;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/



void
calendar_GetDateAndTime(calendar_date_time_TypeDef * rtcptr)
{
	hw_rtc_GetDateAndTime(rtcptr);
}



void
calendar_SetDateAndTime(calendar_date_time_TypeDef * rtcptr)
{
	hw_rtc_SetDateAndTime(rtcptr);
}



/**
  * @brief  Configure Date RTC
  * @param  Ascii with date YYYY/MM/DD
  * @retval None
  */
void
calendar_WriteDateAndTime(unsigned char * ptr)
{
uint32_t i;

        //year
		date_t.year=0;
		i=0;
        while((*ptr!='/')&&(i<4)){
        	date_t.year *= 10;
        	date_t.year += (*ptr)-'0';
            ptr++;
            i++;
            }
        // character forward
        ptr++;
        //month
        date_t.month=0;
		i=0;
        while((*ptr!='/')&&(i<2)){
        	date_t.month *= 10;
        	date_t.month += (*ptr)-'0';
            ptr++;
            i++;
            }
        // character forward
        ptr++;
        //day
        date_t.day=0;
        i=0;
        while((*ptr!='-')&&(i<2)){
        	date_t.day *= 10;
        	date_t.day += (*ptr)-'0';
            ptr++;
            i++;
            }

        // character forward
        ptr++;

        //hour
        date_t.hour=0;
		i=0;
        while((*ptr!=':')&&(i<2)){
        	date_t.hour *= 10;
        	date_t.hour += (*ptr)-'0';
            ptr++;
            i++;
            }
        // character forward
        ptr++;
        //minute
        date_t.min=0;
		i=0;
        while((*ptr!=':')&&(i<2)){
        	date_t.min *= 10;
        	date_t.min += (*ptr)-'0';
            ptr++;
            i++;
            }
        // character forward
        ptr++;
        //second
        date_t.sec=0;
        i=0;
        while((*ptr!=' ')&&(*ptr!=',')&&(*ptr!=';')&&(*ptr!='\0')&&(i<2)){
        	date_t.sec *= 10;
        	date_t.sec += (*ptr)-'0';
            ptr++;
            i++;
            }

        // set new date
        calendar_SetDateAndTime(&date_t);
}

