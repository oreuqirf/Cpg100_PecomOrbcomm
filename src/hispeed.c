/**
  ******************************************************************************
  * @file    hispeed.c
  * @author  FRiq
  * @version Rev1.0
  * @date    2018/01/22
  * @brief   High Speed Counters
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
   	float Kt;
   	float Kv;
   	float flow;
   	float volume;
    float setpointHI;
    float setpointLO;
    float deadband;
   	}hispeed_TypeDef;

/* Private define ------------------------------------------------------------*/

//#define  _HISPEED_PRINT_
#undef   _HISPEED_PRINT_

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

hispeed_TypeDef hispeed_t[4];

/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

void
hispeed_FlowVolumeUpdate(void)
{
uint32_t i;

	for(i=0;i<4;i++){
		// Flow
		hispeed_t[i].flow   = (float)hw_extint_GetFrequency(i);
		hispeed_t[i].flow  /= 10;
		hispeed_t[i].flow  /= hispeed_t[i].Kv;
		hispeed_t[i].flow  *= hispeed_t[i].Kt;
		// Volume
		hispeed_t[i].volume  = (float)hw_extint_GetAccum(i);
		hispeed_t[i].volume /= hispeed_t[i].Kv;
		}
}


float
hispeed_GetFlow(uint32_t channel)
{
	channel &= 3;
	return(hispeed_t[channel].flow);
}

float
hispeed_GetVolume(uint32_t channel)
{
	channel &= 3;
	return(hispeed_t[channel].volume);
}

hispeed_TypeDef *
hispeed_GetPointer(uint32_t channel)
{
	channel &= 3;
	return(&hispeed_t[channel]);
}

