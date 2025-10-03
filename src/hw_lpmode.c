/**
  ******************************************************************************
  * @file    hw_lpmode.c
  * @author  FRiq
  * @version Rev1.0
  * @date    2012/07/26
  * @brief   Low Power Configuration Modes
  ******************************************************************************
*/

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"

/* Define  -------------------------------------------------------------------*/

/* Private function ----------------------------------------------------------*/



/**
  * @brief  This function configures the system to enter Stop mode with RTC
  *         clocked by LSE  for current consumption measurement purpose.
  *         STOP Mode with RTC clocked by LSE
  *         =================================
  *           - RTC Clocked by LSE external Clock (32.768KHz)
  *           - Regulator in LP mode
  *           - LSI, HSI and HSE OFF
  *           - No IWDG
  *           - Current Consumption ~1.6uA
  *           - Automatic Wakeup using RTC clocked by LSE (4s)
  * @param  None
  * @retval None
  */
void
hw_lpmode_AllPeripheralsPowerDown(void)
{
// GPIO_InitTypeDef  GPIO_InitStructure;

	hw_io_CpuPowerPinAction(CPUPOWER_DISABLE);
	// hw_io_ModemPowerPinAction(MODEMPOWER_DISABLE);
	hw_io_SensorPowerPinAction(SENSORPOWER_DISABLE);

	// General Timer Off
	hw_tim_BaseTimeDisable();

	// Disable USART1
	hw_usart_USART1Disable();
	// Disable USART2
	hw_usart_USART2Disable();
	// Disable USART3
	hw_usart_USART3Disable();
	// Disable USART4
	hw_usart_USART4Disable();

	// Disable ADC1
	hw_adc_PowerDown();
	// SPI Disable
	hw_SpiPowerDown();
	// I2C Disable
	i2cee_PeripheralDisable();

	// All pins Floating Inputs
	hw_io_AllPinsInputs();

	/* Configure all GPIO as analog to reduce current consumption on non used IOs */
	/* Enable GPIOs clock */
	// RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC |
	//					RCC_APB2Periph_GPIOD , DISABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD , DISABLE);

}


/**
  * @brief  This function configures the system to enter Stop mode with RTC
  *         clocked by LSE  for current consumption measurement purpose.
  *         STOP Mode with RTC clocked by LSE
  *         =================================
  *           - RTC Clocked by LSE external Clock (32.768KHz)
  *           - Regulator in LP mode
  *           - LSI, HSI and HSE OFF
  *           - No IWDG
  *           - Current Consumption ~1.6uA
  *           - Automatic Wakeup using RTC clocked by LSE (4s)
  * @param  None
  * @retval None
  */
void
hw_lpmode_StopMode(void)
{
	// Request to enter STOP mode with regulator in low power mode
	//PWR_EnterSTOPMode(PWR_Regulator_LowPower, PWR_STOPEntry_WFE);
	PWR_EnterSTOPMode(PWR_Regulator_LowPower, PWR_STOPEntry_WFI);
}


void
hw_lpmode_ReconfigureRTCAlarm(uint32_t alarm_seconds)
{
uint32_t i;
NVIC_InitTypeDef  NVIC_InitStructure;
EXTI_InitTypeDef  EXTI_InitStructure;


	// CK_RTC clock selection
	RCC_APB1PeriphClockCmd( RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE );
	// Allow access to BKP Domain
	PWR_BackupAccessCmd( ENABLE );

	// BackUp Register 1
	i = BKP_ReadBackupRegister(BKP_DR1);
	// RTC
	if(i!=0xA5A5){
		 // RTC Initialization
		 hw_rtc_RTC_Init();
		 // Reset BackUp Register 0
		 BKP_WriteBackupRegister(BKP_DR1,0xA5A5);

		 // EXTI configuration
		 EXTI_ClearITPendingBit(EXTI_Line17);
		 EXTI_InitStructure.EXTI_Line = EXTI_Line17;
		 EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
		 EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
		 EXTI_InitStructure.EXTI_LineCmd = ENABLE;
		 EXTI_Init(&EXTI_InitStructure);
		 // Enable the RTC WakeUp Interrupt
		 NVIC_InitStructure.NVIC_IRQChannel = RTCAlarm_IRQn;
		 NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
		 NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
		 NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		 NVIC_Init(&NVIC_InitStructure);

		// Wait till RTC Second event occurs
		RTC_ClearFlag(RTC_FLAG_SEC);
		while(RTC_GetFlagStatus(RTC_FLAG_SEC) == RESET);
		// Wait until last write operation on RTC registers has finished
		RTC_WaitForLastTask();

		}

	// Alarm in XX seconds
	RTC_SetAlarm(alarm_seconds);
	// RTC_SetAlarm(RTC_GetCounter()+9);
	// RTC_SetAlarm(RTC_GetCounter()+3);
	// Wait for RTC registers synchronization
	//RTC_WaitForSynchro();
	// Wait until last write operation on RTC registers has finished
	RTC_WaitForLastTask();

	// Enable the RTC Second interrupt
	RTC_ITConfig( RTC_IT_ALR, ENABLE );
	// Wait for RTC registers synchronization
	//RTC_WaitForSynchro();
	// Wait until last write operation on RTC registers has finished
	RTC_WaitForLastTask();

}

void
hw_lpmode_ConfigureRTCAlarm(uint32_t alarm_seconds)
{
NVIC_InitTypeDef  NVIC_InitStructure;
EXTI_InitTypeDef  EXTI_InitStructure;


		// CK_RTC clock selection
		RCC_APB1PeriphClockCmd( RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE );
		// Allow access to BKP Domain
		PWR_BackupAccessCmd( ENABLE );

		// EXTI configuration
		EXTI_ClearITPendingBit(EXTI_Line17);
		EXTI_InitStructure.EXTI_Line = EXTI_Line17;
		EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
		EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
		EXTI_InitStructure.EXTI_LineCmd = ENABLE;
		EXTI_Init(&EXTI_InitStructure);
		// Enable the RTC WakeUp Interrupt
		NVIC_InitStructure.NVIC_IRQChannel = RTCAlarm_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);

		// Wait till RTC Second event occurs
		RTC_ClearFlag(RTC_FLAG_SEC);
		while(RTC_GetFlagStatus(RTC_FLAG_SEC) == RESET);

		// Alarm in XX seconds
		RTC_SetAlarm(alarm_seconds);
		// Wait until last write operation on RTC registers has finished
		RTC_WaitForLastTask();

		// Enable the RTC Alarm Interrupt
		RTC_ITConfig( RTC_IT_ALR, ENABLE );
		// Wait until last write operation on RTC registers has finished
		RTC_WaitForLastTask();

}


