/******************** (C) COPYRIGHT 2008 STMicroelectronics ********************
* File Name          : Dac.c
* Author             : FRiq
* Version            : V0.0.1
* Date               : 14/11/2008
* Description        : Dac Configuration 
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


/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Init Structure definition -------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/*******************************************************************************
* Function Name  : main
* Description    : Main program.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void
hw_dac_Configuration(void)
{
DAC_InitTypeDef   DAC_InitStructure;
GPIO_InitTypeDef  GPIO_InitStructure;


	//Configure DAC channe1 output pin
	GPIO_InitStructure.GPIO_Pin =  GPIO_DAC1Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIO_DAC, &GPIO_InitStructure);

	// GPIOA Peripheral clock enable
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	// DAC Peripheral clock enable
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC, ENABLE);

	// DAC channel1 Configuration
	DAC_InitStructure.DAC_Trigger = DAC_Trigger_Software;
	//DAC_InitStructure.DAC_WaveGeneration = DAC_WaveGeneration_Noise;
	DAC_InitStructure.DAC_WaveGeneration = DAC_WaveGeneration_None;
	DAC_InitStructure.DAC_LFSRUnmask_TriangleAmplitude = DAC_LFSRUnmask_Bits8_0;
	DAC_InitStructure.DAC_OutputBuffer = DAC_OutputBuffer_Enable;
	DAC_Init(DAC_Channel_1, &DAC_InitStructure);
	// DAC_Init(DAC_Channel_2, &DAC_InitStructure);

	// Enable DAC Channel1
	DAC_Cmd(DAC_Channel_1, ENABLE);
	// Enable DAC Channel2
	// DAC_Cmd(DAC_Channel_2, ENABLE);

	// Set DAC Channel1 DHR12L register
	DAC_SetChannel1Data(DAC_Align_12b_L, 0x7FF0);
	// Set DAC Channel1 DHR12L register
	// DAC_SetChannel2Data(DAC_Align_12b_L, 0x7FF0);

	// Start DAC Channel1 conversion by software
	DAC_SoftwareTriggerCmd(DAC_Channel_1, ENABLE);
	// Start DAC Channel2 conversion by software
	// DAC_SoftwareTriggerCmd(DAC_Channel_2, ENABLE);
  
}


/****************************************************************************
* NAME: AO_Update 
*----------------------------------------------------------------------------
* PARAMS: struct ao_St * , unsigned char channel  
*----------------------------------------------------------------------------
* PURPOSE: Load Analog Output Struct
*****************************************************************************/

void
hw_dac_ChannelUpdate(uint32_t ch,uint32_t value)
{
	/*
	if(ch){
		 // Set DAC Channel1 DHR12L register
		 DAC_SetChannel2Data(DAC_Align_12b_R, value);
		 // Start DAC Channel1 conversion by software
		 DAC_SoftwareTriggerCmd(DAC_Channel_2, ENABLE);
		}else{
		 // Set DAC Channel1 DHR12L register
		 DAC_SetChannel1Data(DAC_Align_12b_R, value);
		 // Start DAC Channel1 conversion by software
		 DAC_SoftwareTriggerCmd(DAC_Channel_1, ENABLE);
		}
		*/

	 // Set DAC Channel1 DHR12L register
	 DAC_SetChannel1Data(DAC_Align_12b_R, value);
	 // Start DAC Channel1 conversion by software
	 DAC_SoftwareTriggerCmd(DAC_Channel_1, ENABLE);

}
