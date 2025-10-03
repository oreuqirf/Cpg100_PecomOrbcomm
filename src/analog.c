/**
  ******************************************************************************
  * @file    analog.c
  * @author  FRiq
  * @version Rev1.0
  * @date    2013/07/10
  * @brief   Analog Inputs Engineering Units
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_pinmap.h"
#include "hw_config.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>


/* Private typedef -----------------------------------------------------------*/

typedef struct {
   uint32_t   raw;
   uint32_t   mean_value;
   uint32_t   rawmin;
   uint32_t   rawmax;
   uint32_t   buffer[128];
   uint32_t   channeltype;
   uint32_t   magnitude;
   char       engunit[8];
   uint32_t   index;
   float      eumin;
   float      eumax;
   float      eu_value;
   float      setpointHI;
   float      setpointLO;
   float      deadband;
   int32_t    adj_value;
   }AI_TypeDef;


typedef struct {
	uint32_t   rawmin;
	uint32_t   rawmax;
	float      eumin;
	float      eumax;
}AI_cfg_TypeDef;



/* Private define ------------------------------------------------------------*/

//#define  _ANALOG_PRINT_
#undef   _ANALOG_PRINT_

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

AI_TypeDef analog_t[9];
AI_cfg_TypeDef analog_cfg_t[9];

/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

void
analog_InsertionSort(uint32_t * numbers, uint32_t array_size)
{
uint32_t i, j;
uint32_t index;

	/*
	// copy
	for (i=0;i<array_size;i++)
		{
		numbers[i] = *buffer++;
		}
	*/
	// sort
	for (i=0;i<array_size;i++)
		{
		index = numbers[i];
		j = i;
		while ((j > 0) && (numbers[j-1] > index)) {
			numbers[j] = numbers[j-1];
			j = j - 1;
			}
		numbers[j] = index;
		}
}


uint32_t
analog_InterQuartileMean(uint32_t * array, uint32_t numOfSamples)
{
uint32_t sum=0;
uint32_t  index, maxindex;

    // discard  the lowest and the highest data samples
	maxindex = 3 * numOfSamples / 4;
    for (index = (numOfSamples / 4); index < maxindex; index++){
            sum += array[index];
    }
	// return the mean value of the remaining samples value
    return ( sum / (numOfSamples / 2) );
}


AI_TypeDef *
analog_GetPointer(uint32_t channel)
{
	// no more than 9 channels
	channel &= 15;
	return(&analog_t[channel]);
}


void
analog_AnalogInputsRawUpdate(void)
{
uint32_t i;

	for(i=0;i<5;i++){
		// Analog Input Channel 0
		analog_t[i].raw = hw_adc_RawUpdate(i);
		analog_t[i].buffer[analog_t[i].index] = analog_t[i].raw;
		analog_t[i].index++;
		analog_t[i].index &= 127;
		}
	/*
	// Battery
	analog_t[3].raw = hw_adc_RawUpdate(1);
	analog_t[3].buffer[analog_t[3].index] = analog_t[3].raw;
	analog_t[3].index++;
	analog_t[3].index &= 31;
	*/
}


uint32_t
analog_InterquatileMeanValue(uint32_t ch)
{
uint32_t meanvalue;

	// no more than 9 channels
	ch &= 15;
	// sort received data in
	analog_InsertionSort(analog_t[ch].buffer, 128);
	// Calculate the InterQuartile mean
	meanvalue = analog_InterQuartileMean(analog_t[ch].buffer, 128);
	// store mean value
	analog_t[ch].mean_value = meanvalue;
	// return average value
	return(meanvalue);
}


float
analog_EngineeringUnits(uint32_t ch)
{
float flt;
int32_t tmp;

	// no more than 9 channels
	ch &= 15;
	// ADC Channel to Engineer Unit
	flt  = (analog_t[ch].eumax - analog_t[ch].eumin);
	tmp  = analog_t[ch].rawmax - analog_t[ch].rawmin;
	flt /= (float)tmp;
	tmp  = analog_t[ch].mean_value - analog_t[ch].rawmin;
	flt *= (float)tmp;
	flt += analog_t[ch].eumin;
	analog_t[ch].eu_value = flt;

	return(flt);
}


int32_t
analog_AdjustValue(uint32_t ch)
{
int32_t adj;
int32_t tmp;

	// no more than 9 channels
	ch &= 15;
	// ADC Channel to Adjusted value
	adj  = 3200;
	tmp  = analog_t[ch].mean_value - analog_t[ch].rawmin;
	adj *= tmp;
	tmp  = analog_t[ch].rawmax - analog_t[ch].rawmin;
	adj /= tmp;
	adj += 800;
	analog_t[ch].adj_value = adj;

	return(adj);
}


float
analog_GetEUValue(uint32_t ch)
{
	// no more than 9 channels
	ch &= 15;
	// Engineering Unit Value
	return(analog_t[ch].eu_value);
}

int32_t
analog_GetEUValueFixedPoint(uint32_t ch)
{
int32_t tmpi;

	// no more than 9 channels
	ch &= 15;
	// Engineering Unit Value
	tmpi = (int32_t)analog_t[ch].eu_value;
	return(tmpi);
}


uint32_t
analog_GetMeanValue(uint32_t ch)
{
	// no more than 9 channels
	ch &= 15;
	// Engineering Unit Value
	return(analog_t[ch].mean_value);
}

int32_t
analog_GetAdjValue(uint32_t ch)
{
	// no more than 9 channels
	ch &= 15;
	// Engineering Unit Value
	return(analog_t[ch].adj_value);
}

void
analog_PrintValues(void)
{
uint32_t i;

	printf("\r\nAI-Raw-Rawmin-RawMax-Adj");
	for(i=0;i<6;i++){
		printf("\r\n%d-%d-%d-%d-%d",(int)i,(int)analog_t[i].mean_value,(int)analog_t[i].rawmin,(int)analog_t[i].rawmax,(int)analog_t[i].adj_value);
		}
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void
analog_SaveCfgValues(void)
{
uint32_t i;

	for(i=0;i<5;i++){
		analog_cfg_t[i].rawmin = analog_t[i].rawmin;
		analog_cfg_t[i].rawmax = analog_t[i].rawmax;
		analog_cfg_t[i].eumin  = analog_t[i].eumin;
		analog_cfg_t[i].eumax  = analog_t[i].eumax;
		}

}

void
analog_RestoreCfgValues(void)
{
uint32_t i;

	for(i=0;i<5;i++){
		analog_t[i].rawmin = analog_cfg_t[i].rawmin;
		analog_t[i].rawmax = analog_cfg_t[i].rawmax;
		analog_t[i].eumin  = analog_cfg_t[i].eumin;
		analog_t[i].eumax  = analog_cfg_t[i].eumax;
		}

}

AI_cfg_TypeDef *
analog_GetCfgPointer(uint32_t channel)
{
	// no more than 9 channels
	channel &= 15;
	return(&analog_cfg_t[channel]);
}

void
analog_ManufacturerCfgValues(void)
{
int32_t i;

	// Configuration 4 Analog Input Channels
	for(i=0;i<4;i++){
		analog_cfg_t[i].rawmin = 800;
		analog_cfg_t[i].rawmax = 4000;
		analog_cfg_t[i].eumin  = 4.00;
		analog_cfg_t[i].eumax  = 20.00;
		}

	// Get pointer to Analog Inputs
	analog_cfg_t[4].rawmin  = 0;
	analog_cfg_t[4].rawmax  = 3900;
	analog_cfg_t[4].eumin   = 1.234;
	analog_cfg_t[4].eumax   = 32.500;

	for(i=0;i<5;i++){
		analog_t[i].rawmin = analog_cfg_t[i].rawmin;
		analog_t[i].rawmax = analog_cfg_t[i].rawmax;
		analog_t[i].eumin  = analog_cfg_t[i].eumin;
		analog_t[i].eumax  = analog_cfg_t[i].eumax;
		analog_t[i].setpointLO = 5.00;
		analog_t[i].setpointHI = 19.00;
		analog_t[i].deadband   = 0.10;
		}

}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
