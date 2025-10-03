/*
 * control.c
 *
 *  Created on: Aug 4, 2017
 *      Author: friq
 */


/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_pinmap.h"
#include "hw_config.h"
#include "analog.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>


/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

void
control_Machine(void)
{
AI_TypeDef * control_ai;
uint32_t di;

	// analog input pointer
	control_ai = analog_GetPointer(0);
	// digital input
	di = hw_di_GetDI(0);
	// setpoint HI
	if((control_ai->eu_value > control_ai->setpointHI)||(di==1)){
		hw_do_SetDO(0,0);
		}
	// setpoint LO
	if((control_ai->eu_value < control_ai->setpointLO)&&(di==0)){
		hw_do_SetDO(0,1);
		}

}
