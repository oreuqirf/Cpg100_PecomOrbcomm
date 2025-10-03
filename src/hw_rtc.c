/******************************************************************************
* File Name          : hw_rtc.c
* Author             : FRiq
* Version            : V0.0.1
* Date               : 23/05/2013
* Description        : RTC Routines.
*******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

/* Private typedef -----------------------------------------------------------*/

typedef struct
{
  uint32_t year;
  uint32_t month;
  uint32_t day;
  uint32_t weekday;
  uint32_t hour;
  uint32_t min;
  uint32_t sec;
}calendar_date_time_TypeDef;


/* Private define ------------------------------------------------------------*/
#define _RTC_DEBUG_

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
calendar_date_time_TypeDef dB_time;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/


/*******************************************************************************
* Function Name  : RTC_Configuration
* Description    : Configures the RTC.
* Input          : None
* Output         : None
* Return         : None
********************************************************************************/
/**
  * @brief  Configures RTC
  * @param  None
  * @retval None
  */
void
hw_rtc_RTC_Init(void)
{
	// CK_RTC clock selection
	RCC_APB1PeriphClockCmd( RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE );
	// Allow access to BKP Domain
	PWR_BackupAccessCmd( ENABLE );
	// Enable the LSE OSC
	RCC_LSEConfig( RCC_LSE_ON );
	// Disable the LSI OSC
	RCC_LSICmd( DISABLE );
	// Select the RTC Clock Source
	RCC_RTCCLKConfig( RCC_RTCCLKSource_LSE );
	// Enable the RTC Clock
	RCC_RTCCLKCmd( ENABLE );
	// Wait for RTC registers synchronization
	RTC_WaitForSynchro();
	// Wait until last write operation on RTC registers has finished
	RTC_WaitForLastTask();
	// Enable the RTC Second interrupt
	RTC_ITConfig( RTC_IT_SEC, DISABLE );
	// Wait until last write operation on RTC registers has finished
	RTC_WaitForLastTask();
	// Set RTC prescaler: set RTC period to 1sec
	// RTC period = RTCCLK/RTC_PR = (32.768 KHz)/(32767+1)
	RTC_SetPrescaler( 32767 );
	// Wait until last write operation on RTC registers has finished
	RTC_WaitForLastTask();
}



/*******************************************************************************
* Function Name  : Time_Adjust
* Description    : Adjusts time.
* Input          : None
* Output         : None
* Return         : None
********************************************************************************/
void
hw_rtc_TimeAdjust(void)
{
	/* Wait until last write operation on RTC registers has finished */
	RTC_WaitForLastTask();
	/* Change the current time */
	/* Return the value to store in RTC counter register */
	//return((Tmp_HH*3600 + Tmp_MM*60 + Tmp_SS));
	RTC_SetCounter(0x00015170);
	/* Wait until last write operation on RTC registers has finished */
	RTC_WaitForLastTask();
}





/*******************************************************************************
* Function Name  : RTC_DaysOfGivenYear
* Description    : Calcula los dias que posee el año de interes.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
uint32_t
hw_rtc_DaysOfGivenYear(uint32_t year)
{
   // multiplo de 400
   if((year%400)==0) return(366);
   // año secular
   if((year%100)==0) return(365);
   // año bisiesto
   if((year%4)==0)   return(366);
   // regular year
   else              return(365);
}


/*******************************************************************************
* Function Name  : RTC_DaysOfGivenYear
* Description    : Calcula los dias que posee el año de interes.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
uint32_t
hw_rtc_DaysOfGivenMonth(u32 month, u32 year)
{
uint8_t m[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
uint32_t y;

   y = hw_rtc_DaysOfGivenYear(year);

   if ((month==2)&&(y==366))
      return(29);
   else
      return(m[month]);

}




/***************************************************************************************
* Function Name  : RTC_UpdateDate
* Description    : Calcula la fecha calendario en funcion de los dias transcurridos y la
*                  la almacena en la variable dB_time.
* Input          : None
* Output         : None
* Return         : None
****************************************************************************************/
void
hw_rtc_UpdateDateAndTime(void)
{
uint32_t y,m,d;
uint32_t days;
uint32_t AccumDays;
uint32_t ElapsedDays;
uint32_t TimeVar;

	ElapsedDays = RTC_GetCounter();

	if(ElapsedDays > 86400){

		// Seconds to days
		ElapsedDays /= 86400;
		// plus one 1/1/1970
		ElapsedDays++;

		AccumDays = 0;
		days = 0;

		// actual year
		y = 1969;
		while(ElapsedDays>(AccumDays+days)){
			y++;
			AccumDays += days;
			days = hw_rtc_DaysOfGivenYear(y);
			}

		// actual month
		// without days of previous years
		ElapsedDays -= AccumDays;
		AccumDays = 0;
		days = 0;
		m = 0;
		while(ElapsedDays>(AccumDays+days)){
			m++;
			AccumDays += days;
			days = hw_rtc_DaysOfGivenMonth(m,y);
			}

		// actual day
		// without days of previous months
		ElapsedDays -= AccumDays;
		// Actual day
		d = ElapsedDays;

		// Store Date
		dB_time.year = y;
		dB_time.month = m;
		dB_time.day = d;
	}else{
		// Store first day
		dB_time.year  = 1970;
		dB_time.month = 1;
		dB_time.day   = 1;
	}

	TimeVar = RTC_GetCounter();

	// Seconds that belong to time
	TimeVar = TimeVar%86400;

	dB_time.hour = TimeVar/3600;
	dB_time.min  = (TimeVar % 3600) / 60;
	dB_time.sec  = (TimeVar % 3600) % 60;

}



/***************************************************************************************
* Function Name  : RTC_DateToCounter
* Description    : Calcula dias transcurridos en funcion de la fecha calendario.
* Input          : None
* Output         : None
* Return         : None
****************************************************************************************/
uint32_t
hw_rtc_DateToDaysCounter(calendar_date_time_TypeDef * dt)
{
uint32_t AccumDays;
uint32_t y,m,d;

	// Se revisa fecha ingresada
	y = dt->year;
	if(y<1970)y=1970;
	if(y>2100)y=2100;
	m = dt->month;
	if(m<1)m=1;
	if(m>12)m=12;
	d = dt->day;
	if(d<1)d=1;
	if(d>31)d=31;

	// Actual day
	d--;
	// Previous days of actual month
	AccumDays = d;
	// Actual month
	m--;
	// Previous days of previous months of actual year
	while(m>0){
	  AccumDays += hw_rtc_DaysOfGivenMonth(m,y);
	  m--;
	  }
	// Actual year
	y--;
	// Previous days of previous months of previous years
	while(y>1969){
	  AccumDays += hw_rtc_DaysOfGivenYear(y);
	  y--;
	  }
	return(AccumDays);
}



void
hw_rtc_SetDateAndTime(calendar_date_time_TypeDef * tm)
{
u32 TimeVar;


	if(tm->year > 2100){
		tm->year = 2100;
		}
	if(tm->year < 1970){
		tm->year = 1970;
		}

	// Elapsed Days from 1/1/1970
	TimeVar  = hw_rtc_DateToDaysCounter(tm);
	// Days to seconds
	TimeVar *= 86400;
	// Time to seconds
	TimeVar += tm->hour * 3600;
	TimeVar += tm->min * 60;
	TimeVar += tm->sec;

	// Wait until last write operation on RTC registers has finished
	RTC_WaitForLastTask();
	// Set
	RTC_SetCounter(TimeVar);

	// RTC_Configuration();
	hw_rtc_RTC_Init();

}



void
hw_rtc_GetDateAndTime(calendar_date_time_TypeDef * rtc_tm)
{
	if(dB_time.year>1999){
		rtc_tm->year  = (dB_time.year-2000);
		}
	if((dB_time.year<2000)&&(dB_time.year>1900)){
		rtc_tm->year  = (dB_time.year-1900);
		}
	rtc_tm->month = dB_time.month;
	rtc_tm->day   = dB_time.day;
	rtc_tm->hour  = dB_time.hour;
	rtc_tm->min   = dB_time.min;
	rtc_tm->sec   = dB_time.sec;
}


uint32_t
hw_rtc_ReturnPOSIXTime(void)
{
uint32_t posix_t;

	posix_t = RTC_GetCounter();
	return(posix_t);
}



/**********************************************************************************/
