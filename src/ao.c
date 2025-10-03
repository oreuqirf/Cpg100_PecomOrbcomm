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
	uint32_t Raw;
	uint32_t Adj;
	uint32_t AdjwDamp;
	uint32_t Damping;
	uint32_t Rawmin;
	uint32_t RawMax;
	float    Eumin;
	float    Eumax;
	float    Eu_value;
	char     Engunit[5];
   }AO_TypeDef;

/* Private define ------------------------------------------------------------*/

//#define  _AO_PRINT_
#undef   _AO_PRINT_

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

AO_TypeDef ao_dB[2];

/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/


/****************************************************************************
* NAME: AO_Scale
*----------------------------------------------------------------------------
* PARAMS: unsigned char channel
*----------------------------------------------------------------------------
* PURPOSE: Escalado de las Salidas Analogicas
*****************************************************************************/
/*
void AO_Scale(u32 ch) {

float tmp;

   ch &= 1;

   tmp  = 0;
   tmp  = ((float)dbAO[ch].RawMax - (float)dbAO[ch].Rawmin);
	tmp /= (dbAO[ch].EuMax - dbAO[ch].Eumin);
	tmp *= (dbAO[ch].EU - dbAO[ch].Eumin);
	tmp += (float)dbAO[ch].Rawmin;
	dbAO[ch].Raw = (u16)tmp;
	}
*/

/****************************************************************************
* NAME: AO_Adjust
*----------------------------------------------------------------------------
* PARAMS: unsigned char channel
*----------------------------------------------------------------------------
* PURPOSE: Calibracion de las Salidas Analogicas
*****************************************************************************/
void
ao_Adjust(u32 ch)
{
float tmp;

    ch &= 1;

    tmp  = ((float)ao_dB[ch].RawMax - (float)ao_dB[ch].Rawmin);
	tmp /= 3200;
	tmp *= ((float)ao_dB[ch].Adj - 800);
	tmp +=  (float)ao_dB[ch].Rawmin;
	ao_dB[ch].Raw = (u16)tmp;
	}

/****************************************************************************
* NAME: AO_GetRaw
*----------------------------------------------------------------------------
* PARAMS: unsigned char channel
*----------------------------------------------------------------------------
* PURPOSE: Return Analog Output in raw
*****************************************************************************/
uint32_t
ao_GetRaw(u32 channel)
{
   channel &= 1;
   return(ao_dB[channel].Raw);
}


/****************************************************************************
* NAME: AO_GetAdj
*----------------------------------------------------------------------------
* PARAMS: unsigned char channel
*----------------------------------------------------------------------------
* PURPOSE: Return Analog Output in Eng Units
*****************************************************************************/
uint32_t
ao_GetAdj(uint32_t ch)
{
	// Solo dos salidas analogicas
	ch &= 1;
	return(ao_dB[ch].Adj);
}

/****************************************************************************
* NAME: AO_SetAdj
*----------------------------------------------------------------------------
* PARAMS: unsigned char channel
*----------------------------------------------------------------------------
* PURPOSE: Configuration Analog Output in Eng Units
*****************************************************************************/
void
ao_SetAdj(uint32_t channel, uint32_t value)
{
   channel &= 1;
   ao_dB[channel].Adj = value;
}


/****************************************************************************
* NAME: AO_SetRaw
*----------------------------------------------------------------------------
* PARAMS: unsigned char channel
*----------------------------------------------------------------------------
* PURPOSE: Configuration Analog Output in Eng Units
*****************************************************************************/
void
ao_SetRaw(uint32_t channel, uint32_t value)
{
   channel &= 1;
   ao_dB[channel].Raw = value;
}


/****************************************************************************
* NAME: AO_Getst
*----------------------------------------------------------------------------
* PARAMS: struct ao_St * , unsigned char channel
*----------------------------------------------------------------------------
* PURPOSE: Return Analog Output Struct
*****************************************************************************/
AO_TypeDef *
ao_GetPointer(uint32_t channel)
{
	/* el primer canal es el canal por defecto */
	channel &= 1;
	return(&ao_dB[channel]);
}

void
ao_PrintValues(void)
{
uint32_t i;

	printf("\r\nAO-Raw-Rawmin-RawMax-Adj");
	for(i=0;i<2;i++){
		printf("\r\n%d-%d-%d-%d-%d",(int)i,(int)ao_dB[i].Raw,(int)ao_dB[i].Rawmin,(int)ao_dB[i].RawMax,(int)ao_dB[i].Adj);
		}
}



void
ao_EngUnitAdjust(u32 ch)
{
float tmp;

    ch &= 1;

    tmp  = ((float)ao_dB[ch].Eumax - (float)ao_dB[ch].Eumin);
	tmp /= 3200;
	tmp *= ((float)ao_dB[ch].Adj - 800);
	tmp +=  (float)ao_dB[ch].Eumin;
	ao_dB[ch].Eu_value = (u16)tmp;
	}



/************** End Of File ************************ *************************/
