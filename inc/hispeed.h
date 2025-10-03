/**
  ******************************************************************************
  * @file    hispeed.h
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

/* Private function prototypes -----------------------------------------------*/

void hispeed_FlowVolumeUpdate(void);

float hispeed_GetFlow(uint32_t channel);

float hispeed_GetVolume(uint32_t channel);

hispeed_TypeDef * hispeed_GetPointer(uint32_t channel);

