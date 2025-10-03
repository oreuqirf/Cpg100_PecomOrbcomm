/**
  ******************************************************************************
  * @file    hw_adc.c
  * @author  FRiq
  * @version Rev1.0
  * @date    2012/08/16
  * @brief   ADC Configuration functions
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h>

/* Private typedef -----------------------------------------------------------*/


/* Private define ------------------------------------------------------------*/

#undef _ADC_PRINT_
// #define _ADC_PRINT_

/* Private macro -------------------------------------------------------------*/

/* Private constants----------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

__IO uint16_t   ADC_ConvertedValue[8];

/* Private functions prototypes ----------------------------------------------*/


/* Private functions ---------------------------------------------------------*/

#define ADC1_DR_ADDRESS    ((u32)0x4001244C)

/**
  * @brief  Configure the ADC1 channel18 using DMA channel1.
  * @param  None
  * @retval None
  */

/**
  * @brief  Configure the ADC1 channel18 using DMA channel1.
  * @param  None
  * @retval None
  */
void
hw_adc_ADCWithDmaConfig(void)
{
DMA_InitTypeDef  DMA_InitStructure;
ADC_InitTypeDef  ADC_InitStructure;
GPIO_InitTypeDef GPIO_InitStructure;


	/*------------------------ Alternate Function Clock ------------------------*/

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);

	/*------------------------ DMA1 configuration ------------------------------*/

	// AHB Peripheral Enable DMA1 clock
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);

	// DMA1 channel1 configuration
	DMA_DeInit(DMA1_Channel1);
	DMA_InitStructure.DMA_PeripheralBaseAddr = ADC1_DR_ADDRESS;
	DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)&ADC_ConvertedValue;
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
	DMA_InitStructure.DMA_BufferSize = 5;
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
	DMA_InitStructure.DMA_Priority = DMA_Priority_High;
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
	DMA_Init(DMA1_Channel1, &DMA_InitStructure);

	// Enable DMA1 channel1
	DMA_Cmd(DMA1_Channel1, ENABLE);

	/*----------------- ADC1 Pin Configuration ----------------------------------*/

	// Enable GPIOC clock
	RCC_APB2PeriphClockCmd(ANALOG_INPUT_0_GPIO_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(ANALOG_INPUT_4_GPIO_CLK, ENABLE);

	// Configure PC.0 (ADC Channel10) in analog mode
	GPIO_InitStructure.GPIO_Pin = ANALOG_INPUT_0_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(ANALOG_INPUT_0_GPIO_PORT, &GPIO_InitStructure);
	// Configure PC.1 (ADC Channel11) in analog mode
	GPIO_InitStructure.GPIO_Pin = ANALOG_INPUT_1_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(ANALOG_INPUT_0_GPIO_PORT, &GPIO_InitStructure);
	// Configure PC.2 (ADC Channel12) in analog mode
	GPIO_InitStructure.GPIO_Pin = ANALOG_INPUT_2_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(ANALOG_INPUT_0_GPIO_PORT, &GPIO_InitStructure);
	// Configure PC.3 (ADC Channel13) in analog mode
	GPIO_InitStructure.GPIO_Pin = ANALOG_INPUT_3_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(ANALOG_INPUT_0_GPIO_PORT, &GPIO_InitStructure);
	// Configure PA.7 (ADC Channel7) in analog mode
	GPIO_InitStructure.GPIO_Pin = ANALOG_INPUT_4_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(ANALOG_INPUT_4_GPIO_PORT, &GPIO_InitStructure);

	/*----------------- ADC1 Clock Configuration ---------------------------------*/

	// Enable ADC1 clock
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

	/*----------------- ADC1 Peripheral Configuration ----_-----------------------*/

	// Don't care about earlier configuration
	ADC_DeInit(ADC1);
	// ADC1 configuration ------------------------------------------------------
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_NbrOfChannel = 5;
	ADC_Init(ADC1, &ADC_InitStructure);

	// ADC1 regular channels configuration
	ADC_RegularChannelConfig(ADC1, ANALOG_INPUT_0_ADC_CHANNEL, 1, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ANALOG_INPUT_1_ADC_CHANNEL, 2, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ANALOG_INPUT_2_ADC_CHANNEL, 3, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ANALOG_INPUT_3_ADC_CHANNEL, 4, ADC_SampleTime_239Cycles5);
	ADC_RegularChannelConfig(ADC1, ANALOG_INPUT_4_ADC_CHANNEL, 5, ADC_SampleTime_239Cycles5);

	// Enable ADC1 DMA
	ADC_DMACmd(ADC1, ENABLE);
	// Enable ADC1
	ADC_Cmd(ADC1, ENABLE);

	// Enable ADC1 reset calibration register
	ADC_ResetCalibration(ADC1);
	// Check the end of ADC1 reset calibration register
	while(ADC_GetResetCalibrationStatus(ADC1));
	// Start ADC1 calibration
	ADC_StartCalibration(ADC1);
	// Check the end of ADC1 calibration
	while(ADC_GetCalibrationStatus(ADC1));

	// Start ADC1 Software Conversion
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);

}


//----------------------------------------------------------------------------------------

/**
  * @brief  Disable ADC Measurements to save mA .
  * @param  None
  * @retval None
  */
void
hw_adc_PowerDown(void)
{
NVIC_InitTypeDef NVIC_InitStructure;

	// Enable DMA1 channel1
	DMA_Cmd(DMA1_Channel1, DISABLE);
	// Disable ADC1
	ADC_Cmd(ADC1, DISABLE);

	// End Of Conversion Interrupt Disable
	ADC_ITConfig(ADC1, ADC_IT_EOC, DISABLE);

	// Disable ADC1 Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = ADC1_2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// Enable ADC clock & SYSCFG
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, DISABLE);

}


//----------------------------------------------------------------------------------------

uint32_t
hw_adc_RawUpdate(uint32_t channel)
{
	channel &= (uint32_t)7;
	return((uint32_t)ADC_ConvertedValue[channel]);
}

