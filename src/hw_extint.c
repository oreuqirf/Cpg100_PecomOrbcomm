/******************** (C) COPYRIGHT 2008 STMicroelectronics ********************
* File Name          : ExtInt.c
* Author             : FRiq
* Version            : V.1
* Date               : 29/12/2008
* Description        : Ext Int Functions 
********************************************************************************
* THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
* WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE TIME.
* AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY DIRECT,
* INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE
* CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE CODING
* INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
*******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* Private typedef -----------------------------------------------------------*/
typedef union {
	uint32_t l;
	uint16_t s[2];
	uint8_t  c[4];
}accum_union_TypeDef;

typedef struct {
	int32_t accum;
	int32_t oldaccum;
	int32_t timer;
	int32_t frec;
	float Kt;
	float Kv;
	float flow;
	float volume;
    float setpointHI;
    float setpointLO;
    float deadband;
	}accum_TypeDef;

typedef struct {
	uint32_t thousand;
	uint32_t old_thousand;
	uint32_t delta_t;
	}freq_timer_TypeDef;

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

 int32_t ExtIntCounter[4];
uint32_t ExtIntFlag[4];

freq_timer_TypeDef freq;
accum_TypeDef  ExtInt[4];

/* Private function prototypes -----------------------------------------------*/

uint32_t hw_tim_GetThousandthCounter(void);

/* Private function ----------------------------------------------------------*/

/*******************************************************************************
* Function Name  : EXTINT_Configuration
* Description    : Configuracion Entradas de Pulsos Interrupciones Externas
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/


/**
  * @brief  Configure PB0 in interrupt mode
  * @param  None
  * @retval None
  */
void
hw_extint_EXTI0_Config(void)
{
EXTI_InitTypeDef   EXTI_InitStructure;
GPIO_InitTypeDef   GPIO_InitStructure;
NVIC_InitTypeDef   NVIC_InitStructure;

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
  // Enable GPIOB clock
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

  // Configure EXTI Line 0 as input floating
  GPIO_InitStructure.GPIO_Pin = GPIO_ExtInt0Pin;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIO_EXTINT, &GPIO_InitStructure);

  // Connect EXTI Line to EXTI GPIO Pin
  GPIO_EXTILineConfig(GPIO_PORT_SOURCE_EXTINT, GPIO_PIN0_SOURCE_EXTINT);

  // Configure EXTI0 line
  EXTI_InitStructure.EXTI_Line = EXTI_Line0;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;  
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);

  // Enable and set EXTI0 Interrupt to the lowest priority
  NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
}


/**
  * @brief  Configure PB1 in interrupt mode
  * @param  None
  * @retval None
  */
void
hw_extint_EXTI1_Config(void)
{
EXTI_InitTypeDef   EXTI_InitStructure;
GPIO_InitTypeDef   GPIO_InitStructure;
NVIC_InitTypeDef   NVIC_InitStructure;

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
  // Enable GPIOB clock
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

  // Configure EXTI Line 1 as input floating
  GPIO_InitStructure.GPIO_Pin = GPIO_ExtInt1Pin;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIO_EXTINT, &GPIO_InitStructure);

  //  Connect EXTI Line to EXTI GPIO Pin
  GPIO_EXTILineConfig(GPIO_PORT_SOURCE_EXTINT, GPIO_PIN1_SOURCE_EXTINT);

  // Configure EXTI1 line
  EXTI_InitStructure.EXTI_Line = EXTI_Line1;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);

  // Enable and set EXTI1 Interrupt to the lowest priority
  NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
}


/**
  * @brief  Configure PC5 in interrupt mode
  * @param  None
  * @retval None
  */
void
hw_extint_EXTI4_Config(void)
{
EXTI_InitTypeDef   EXTI_InitStructure;
GPIO_InitTypeDef   GPIO_InitStructure;
NVIC_InitTypeDef   NVIC_InitStructure;

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
  // Enable GPIOG clock
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

  // Configure EXTI Line 4 as input floating
  GPIO_InitStructure.GPIO_Pin = GPIO_ExtInt4Pin;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIO_EXTINT_C, &GPIO_InitStructure);

  // Connect EXTI Line to EXTI GPIO Pin
  GPIO_EXTILineConfig(GPIO_PORT_SOURCE_EXTINT_C, GPIO_PIN4_SOURCE_EXTINT);

  // Configure EXTI5 line
  EXTI_InitStructure.EXTI_Line = EXTI_Line4;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);

  // Enable and set EXTI9_5 Interrupt to the lowest priority
  NVIC_InitStructure.NVIC_IRQChannel = EXTI4_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

  NVIC_Init(&NVIC_InitStructure);
}


/**
  * @brief  Configure PC5 in interrupt mode
  * @param  None
  * @retval None
  */
void
hw_extint_EXTI9_5_Config(void)
{
EXTI_InitTypeDef   EXTI_InitStructure;
GPIO_InitTypeDef   GPIO_InitStructure;
NVIC_InitTypeDef   NVIC_InitStructure;

  RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
  // Enable GPIOG clock
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);

  // Configure EXTI Line 5 as input floating
  GPIO_InitStructure.GPIO_Pin = GPIO_ExtInt5Pin;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIO_EXTINT_C, &GPIO_InitStructure);

  // Connect EXTI Line to EXTI GPIO Pin
  GPIO_EXTILineConfig(GPIO_PORT_SOURCE_EXTINT_C, GPIO_PIN5_SOURCE_EXTINT);

  // Configure EXTI5 line
  EXTI_InitStructure.EXTI_Line = EXTI_Line5;
  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
  EXTI_InitStructure.EXTI_LineCmd = ENABLE;
  EXTI_Init(&EXTI_InitStructure);

  // Enable and set EXTI9_5 Interrupt to the lowest priority
  NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x0F;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

  NVIC_Init(&NVIC_InitStructure);
}


/*******************************************************************************
* Function Name  : EXTINT_Update
* Description    : Actualizacion de Valores de las entradas de pulsos
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void
hw_extint_AccumUpdate(void)
{
accum_union_TypeDef tmp;

    do
    {
	ExtIntFlag[0]     = FALSE;
	ExtInt[0].accum   = ExtIntCounter[0];
	tmp.l =   ExtInt[0].accum;
	BKP_WriteBackupRegister(BKP_DR3,tmp.s[0]);
	BKP_WriteBackupRegister(BKP_DR4,tmp.s[1]);
	// ExtIntCounter[0] &= 0x7FFFFFFF;
	}
   while(ExtIntFlag[0]);

   do{
	ExtIntFlag[1]     = FALSE;
	ExtInt[1].accum   = ExtIntCounter[1];
	tmp.l =   ExtInt[1].accum;
	BKP_WriteBackupRegister(BKP_DR5,tmp.s[0]);
	BKP_WriteBackupRegister(BKP_DR6,tmp.s[1]);
	// ExtIntCounter[1] &= 0x7FFFFFFF;
   }
   while(ExtIntFlag[1]);
   
   do{
	ExtIntFlag[2]     = FALSE;
	ExtInt[2].accum   = ExtIntCounter[2];
	tmp.l =   ExtInt[2].accum;
	BKP_WriteBackupRegister(BKP_DR7,tmp.s[0]);
	BKP_WriteBackupRegister(BKP_DR8,tmp.s[1]);
	// ExtIntCounter[2] &= 0x7FFFFFFF;
   }
   while(ExtIntFlag[2]);
   
   do{
	ExtIntFlag[3]     = FALSE;
	ExtInt[3].accum   = ExtIntCounter[3];
	tmp.l =   ExtInt[2].accum;
	BKP_WriteBackupRegister(BKP_DR9,tmp.s[0]);
	BKP_WriteBackupRegister(BKP_DR10,tmp.s[1]);
	// ExtIntCounter[2] &= 0x7FFFFFFF;
   }
   while(ExtIntFlag[3]);

}

/*******************************************************************************
* Function Name  : Frecuency_Update
* Description    : Actualizacion de Valores de las entradas de pulsos
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void
hw_extint_FrequencyUpdate(void)
{
int32_t tmp;
float   tmpf;

	// free running thousand counter
	freq.thousand = hw_tim_GetThousandthCounter();
	// reset timer
	freq.delta_t = 0;
	// thousand >
	if(freq.thousand > freq.old_thousand){
		freq.delta_t = freq.thousand - freq.old_thousand;
		}
	// old_thousand >
	if(freq.old_thousand > freq.thousand){
		freq.delta_t = (0x80000000 + freq.thousand) - freq.old_thousand;
		}

	ExtInt[0].timer = freq.delta_t;

	// No ha transcurrido el tiempo
	if(ExtInt[0].timer<250) return;
	//if(ExtInt[0].timer<1000) return;

	// update thousand counters
	freq.old_thousand = freq.thousand;

	ExtInt[1].timer = ExtInt[0].timer;
	ExtInt[2].timer = ExtInt[0].timer;
	ExtInt[3].timer = ExtInt[0].timer;

	// CH0
	tmp = 0;
	if(ExtInt[0].accum > ExtInt[0].oldaccum){
		tmp = ExtInt[0].accum - ExtInt[0].oldaccum;
		}
	if(ExtInt[0].accum < ExtInt[0].oldaccum){
		tmp = (0x80000000 + ExtInt[0].accum) - ExtInt[0].oldaccum;
		}
	tmpf  = (float)tmp;
	tmpf *= 1000;
	tmpf  = (float)tmpf / (float)ExtInt[0].timer;
	ExtInt[0].frec = (uint32_t)tmpf;
	ExtInt[0].oldaccum = ExtInt[0].accum;

	// CH1
	tmp = 0;
	if(ExtInt[1].accum > ExtInt[1].oldaccum){
		tmp = ExtInt[1].accum - ExtInt[1].oldaccum;
		}
	if(ExtInt[1].accum < ExtInt[1].oldaccum){
		tmp = (0x80000000 + ExtInt[1].accum) - ExtInt[1].oldaccum;
		}
	tmpf  = (float)tmp;
	tmpf *= 1000;
	tmpf  = (float)tmpf / (float)ExtInt[1].timer;
	ExtInt[1].frec = (uint32_t)tmpf;
	ExtInt[1].oldaccum = ExtInt[1].accum;

	// CH2
	tmp = 0;
	if(ExtInt[2].accum > ExtInt[2].oldaccum){
		tmp = ExtInt[2].accum - ExtInt[2].oldaccum;
		}
	if(ExtInt[2].accum < ExtInt[2].oldaccum){
		tmp = (0x80000000 + ExtInt[2].accum) - ExtInt[2].oldaccum;
		}
	tmpf  = (float)tmp;
	tmpf *= 1000;
	tmpf  = (float)tmpf / (float)ExtInt[2].timer;
	ExtInt[2].frec = (uint32_t)tmpf;
	ExtInt[2].oldaccum = ExtInt[2].accum;

	// CH3
	tmp = 0;
	if(ExtInt[3].accum > ExtInt[3].oldaccum){
		tmp = ExtInt[3].accum - ExtInt[3].oldaccum;
		}
	if(ExtInt[3].accum < ExtInt[3].oldaccum){
		tmp = (0x80000000 + ExtInt[3].accum) - ExtInt[3].oldaccum;
		}
	tmpf  = (float)tmp;
	tmpf *= 1000;
	tmpf  = (float)tmpf / (float)ExtInt[3].timer;
	ExtInt[3].frec = (uint32_t)tmpf;
	ExtInt[3].oldaccum = ExtInt[3].accum;

}

void
hw_extint_FlowVolumeUpdate(void)
{
uint32_t i;

	for(i=0;i<4;i++){
		// Flow
		ExtInt[i].flow   = (float)ExtInt[i].frec;
		ExtInt[i].flow  /= 10;
		ExtInt[i].flow  /= ExtInt[i].Kv;
		ExtInt[i].flow  *= ExtInt[i].Kt;
		// Volume
		ExtInt[i].volume  = (float)ExtInt[i].accum;
		ExtInt[i].volume /= ExtInt[i].Kv;
		}
}


int32_t
hw_extint_GetFrequency(uint32_t channel)
{
   channel &= 3;
   return ((int32_t)ExtInt[channel].frec);
}

float
hw_extint_GetFlow(uint32_t channel)
{
	channel &= 3;
	return(ExtInt[channel].flow);
}

float
hw_extint_GetVolume(uint32_t channel)
{
	channel &= 3;
	return(ExtInt[channel].volume);
}

accum_TypeDef *
hw_extint_GetPointer(uint32_t channel)
{
	channel &= 3;
	return(&ExtInt[channel]);
}

int32_t
hw_extint_GetAccum(uint32_t channel)
{
   channel &= 3;
   return (ExtInt[channel].accum);
}

void
hw_extint_AccumPreset(uint32_t channel, int32_t value)
{
	channel &= 3;
	do{
	  ExtIntFlag[channel] = FALSE;
	  ExtInt[channel].accum = value;
	  ExtInt[channel].oldaccum = value;
	  ExtIntCounter[channel]= value;
	}
	while(ExtIntFlag[channel]);
}


void
hw_extint_PrintValues(void)
{
uint32_t i;

	printf("\r\nNr-Accum-Frec");
	for(i=0;i<4;i++){
		printf("\r\n%d-%d-%d",(int)i,(int)ExtInt[i].accum,(int)ExtInt[i].frec);
		}
}


/***************************************************************************/


