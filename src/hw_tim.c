/**
  ******************************************************************************
  * @file    hw_time.c
  * @author  FRiq
  * @version V1.0
  * @date    2012/07/27
  * @brief   TIM Configuration Functions
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_pinmap.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

typedef struct{
	uint32_t counter;
	boolean  flag;
}timer_TypeDef;

timer_TypeDef hundredth,tenth,seconds;

typedef struct{
	uint32_t period;
	uint32_t width;
	boolean  flag;
}pwm_TypeDef;

pwm_TypeDef pwm;

__IO uint32_t CaptureNumber = 0, PeriodValue = 0;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/*
	This example shows how to configure the
	TIM peripheral in Output Compare Timing mode with the corresponding Interrupt
	requests for channel1 in order to generate a time base.

	The TIMxCLK frequency is set to 100KHz, TIM2 prescaler is set to 79.
	SystemCoreClock is set to 16 MHz

	The TIMx CC1 register value is equal to 100,
	CC1 update rate = TIM2 counter clock / CCR1_Val = 1000 Hz,
	so the TIMx Channel 1 generates an interrupt each 1 ms
*/




/**
  * @brief  This function handles TIM4 Configuracion
  * @param  None
  * @retval None
  */
void
hw_tim_BaseTimeInit(void)
{
TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
NVIC_InitTypeDef        NVIC_InitStructure;
TIM_OCInitTypeDef       TIM_OCInitStructure;
uint16_t CCR1_Val = 1000;
uint16_t CCR2_Val = 10000;

	/* --------------------------- System Clocks Configuration ---------------------*/

	// TIM4 clock enable
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

	/* --------------------------NVIC Configuration -------------------------------*/

	// Enable the TIM3 global Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

	NVIC_Init(&NVIC_InitStructure);

	/* ------------------- TIM4 Configuration:Output Compare Timing Mode ---------*/

	/*
	   TIM4 counter clock at 10KHz
	   CC1 update rate = TIM4 counter clock / CCR1_Val = 100 Hz
	*/

	// Time base configuration
	TIM_TimeBaseStructure.TIM_Period = 65535;
	TIM_TimeBaseStructure.TIM_Prescaler = 0;
	TIM_TimeBaseStructure.TIM_ClockDivision = 0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;

	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure);

	// Prescaler configuration
	TIM_PrescalerConfig(TIM4, 359, TIM_PSCReloadMode_Immediate);

	CCR1_Val = 1000;

	// Output Compare Timing Mode configuration: Channel1
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_Timing;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = CCR1_Val;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

	TIM_OC1Init(TIM4, &TIM_OCInitStructure);
	TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Disable);

	// TIM IT enable
	TIM_ITConfig(TIM4, TIM_IT_CC1, ENABLE);

	CCR2_Val = 10000;

	// Output Compare Timing Mode configuration: Channel1
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_Timing;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse = CCR2_Val;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

	TIM_OC2Init(TIM4, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(TIM4, TIM_OCPreload_Disable);

	// TIM IT enable
	TIM_ITConfig(TIM4, TIM_IT_CC2, ENABLE);


	// TIM4 enable counter
	TIM_Cmd(TIM4, ENABLE);

}



/**
  * @brief  This function handles TIM4 Configuracion
  * @param  None
  * @retval None
  */
void
hw_tim_BaseTimeDisable(void)
{
NVIC_InitTypeDef        NVIC_InitStructure;



	// TIM IT enable
	TIM_ITConfig(TIM4, TIM_IT_CC1, DISABLE);

	// TIM4 enable counter
	TIM_Cmd(TIM4, DISABLE);

	/* --------------------------NVIC Configuration -------------------------------*/

	// Enable the TIM3 gloabal Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	/* --------------------------- System Clocks Configuration ---------------------*/

	// TIM4 clock enable
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, DISABLE);

}



/**
  * @brief  Contador libre que se incrementa cada milesima de segundo
  * @param  none
  * @retval uint32_t valor de la cuenta
  */
uint32_t
hw_tim_GetThousandthCounter(void)
{
uint32_t counter;

	do{
		// bandera para evitar falsa lectura
		hundredth.flag=FALSE;
		// contador de milesimas de segundos
		counter = hundredth.counter;
	}while(hundredth.flag==TRUE);
	// valor de retorno
	return(counter);
}


/**
  * @brief  Free running counter every one hundredth second
  * @param  none
  * @retval uint32_t actual counter value
  */
uint32_t
hw_tim_GetHundredthCounter(void)
{
uint32_t counter;

	do{
		// reset read-write flag
		hundredth.flag=FALSE;
		// counter value
		counter = hundredth.counter;
	}while(hundredth.flag==TRUE);
	// return value
	return(counter);
}


/**
  * @brief  Free running counter every one tenth second
  * @param  none
  * @retval uint32_t actual counter value
  */
uint32_t
hw_tim_GetTenthCounter(void)
{
uint32_t counter;

	do{
		// reset read-write flag
		tenth.flag=FALSE;
		// counter value
		counter = tenth.counter;
	}while(tenth.flag==TRUE);
	// return value
	return(counter);
}


uint32_t
hw_tim_GetSecondsCounter(void)
{
uint32_t counter;

	do{
		// reset read-write flag
		seconds.flag=FALSE;
		// counter value
		counter = seconds.counter;
	}while(seconds.flag==TRUE);
	// return value
	return(counter);
}

void
hw_tim_IncSecondsCounter(void)
{
//uint32_t counter;

	// reset read-write flag
	seconds.flag=TRUE;
	// counter value
	seconds.counter++;
}

/****************************** END OF FILE *****************************************/
