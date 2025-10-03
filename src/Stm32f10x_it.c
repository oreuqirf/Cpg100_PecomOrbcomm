/**
  ******************************************************************************
  * @file    stm32l1xx_it.c
  * @author  FRiq
  * @version V1.0
  * @date    2012/07/26
  * @brief   Main Interrupt Service Routines.
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"

#include "diskio.h"


/* Private typedef -----------------------------------------------------------*/

typedef struct {
	uint32_t hundredth;
	uint32_t old_hundredth;
	uint32_t delta_h;
	uint32_t timeout;
}comm_TypeDef;


/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

extern com_buffer_TypeDef Rx1,Tx2,Tx4;
extern timeout_com_buffer_TypeDef Rx2,Rx3,Rx4;
extern bigger_com_buffer_TypeDef Tx1,Tx3;
extern timer_TypeDef hundredth;
extern timer_TypeDef tenth;

extern  int32_t ExtIntCounter[4];
extern uint32_t ExtIntFlag[4];

comm_TypeDef comm4;


/* Private function prototypes -----------------------------------------------*/

void disk_timerproc(void);

/* Private functions ---------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M3 Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles NMI exception.
  * @param  None
  * @retval None
  */
void NMI_Handler(void)
{
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
void SVC_Handler(void)
{
}

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
void PendSV_Handler(void)
{
}

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
}

/******************************************************************************/
/*            STM32L1xx Peripherals Interrupt Handlers                        */
/******************************************************************************/

/**
  * @brief  This function handles USART1 global interrupt request.
  * @param  None
  * @retval None
  */
void
USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
	{
		// Read one byte from the receive data register
		Rx1.buffer[Rx1.wrptr] = (unsigned char)USART_ReceiveData(USART1);
		// post increment
		Rx1.wrptr++;
		// No mas de 256 bytes
		Rx1.wrptr &= (uint32_t)255;
	}

	if(USART_GetITStatus(USART1, USART_IT_TC) != RESET)
	{
		if(Tx1.wrptr == Tx1.rdptr)
		{
			Tx1.emptly = TRUE;
			// Disable the Transmit interrupt
			USART_ITConfig(USART1, USART_IT_TC, DISABLE);
		}else{
			// Write one byte to the transmit data register
			USART_SendData(USART1,(uint16_t)Tx1.buffer[Tx1.rdptr]);
			// post increment
			Tx1.rdptr++;
			// No more than 1024 bytes
			Tx1.rdptr &= (uint32_t)2047;
			//Tx1.rdptr &= (uint32_t)255;
			// Fin de la transmision
		}
	}
}


/**
  * @brief  This function handles USART2 global interrupt request.
  * @param  None
  * @retval None
  */
void
USART2_IRQHandler(void)
{
// uint8_t uart_b;

	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)
	{
		// Read one byte from the receive data register
		// uart_b  = (unsigned char)USART_ReceiveData(USART2);
		// uart_b &= 127;
		// Rx2.buffer[Rx2.wrptr] = uart_b;
		Rx2.buffer[Rx2.wrptr] = (unsigned char)USART_ReceiveData(USART2);

		// post increment
		Rx2.wrptr++;
		// No mas de 256 bytes
		Rx2.wrptr &= (uint32_t)255;
	}

	if(USART_GetITStatus(USART2, USART_IT_TC) != RESET)
	{
		if(Tx2.wrptr == Tx2.rdptr)
		{
			// Disable the Transmit interrupt
			USART_ITConfig(USART2, USART_IT_TC, DISABLE);
			// Emptly flag
			Tx2.emptly = TRUE;
		}else{
			// Write one byte to the transmit data register
			// uart_b  = Tx2.buffer[Tx2.rdptr];
			// uart_b |= 128;
			// USART_SendData(USART2,(uint16_t)uart_b);
			USART_SendData(USART2,(uint16_t)Tx2.buffer[Tx2.rdptr]);
			// post increment
			Tx2.rdptr++;
			// No mas de 2048 bytes
			//Tx2.rdptr &= (uint32_t)2047;
			Tx2.rdptr &= (uint32_t)255;
			// Fin de la transmision
		}
	}
}


/**
  * @brief  This function handles USART3 global interrupt request.
  * @param  None
  * @retval None
  */
void
USART3_IRQHandler(void)
{
	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
	{
		// Read one byte from the receive data register
		Rx3.buffer[Rx3.wrptr] = (unsigned char)USART_ReceiveData(USART3);
		// post increment
		Rx3.wrptr++;
		// No mas de 256 bytes
		Rx3.wrptr &= (uint32_t)255;
	}

	if(USART_GetITStatus(USART3, USART_IT_TC) != RESET)
	{
		if(Tx3.wrptr == Tx3.rdptr)
		{
			Tx3.emptly = TRUE;
			// Disable the Transmit interrupt
			USART_ITConfig(USART3, USART_IT_TC, DISABLE);
		}else{
			// Write one byte to the transmit data register
			USART_SendData(USART3,(uint16_t)Tx3.buffer[Tx3.rdptr]);
			// post increment
			Tx3.rdptr++;
			// No mas de 2048 bytes
			Tx3.rdptr &= (uint32_t)2047;
			// Tx3.rdptr &= (uint32_t)255;
			// Fin de la transmision
		}
	}
}

/**
  * @brief  This function handles USART3 global interrupt request.
  * @param  None
  * @retval None
  */

void
UART4_IRQHandler(void)
{
	if(USART_GetITStatus(UART4, USART_IT_RXNE) != RESET)
	{
		// Hundredth counter
		comm4.hundredth = hw_tim_GetHundredthCounter();
		// new hundredth
		comm4.delta_h   = (0x80000000 + comm4.hundredth) - comm4.old_hundredth;
		// and logic
		comm4.delta_h  &= 0x7FFFFFFF;
		// update old counter
		comm4.old_hundredth = comm4.hundredth;
		// increment
		comm4.timeout += comm4.delta_h;

		// Reset comm port timeout
		if(comm4.timeout > 5){
			Rx4.wrptr = 0;
			Rx4.rdptr = 0;
			Rx4.timeout = TRUE;
			}

		// New comm byte
		comm4.timeout = 0;

		// Read one byte from the receive data register
		Rx4.buffer[Rx4.wrptr] = (unsigned char)USART_ReceiveData(UART4);
		// post increment
		Rx4.wrptr++;
		// No mas de 256 bytes
		Rx4.wrptr &= (uint32_t)255;
	}

	if(USART_GetITStatus(UART4, USART_IT_TC) != RESET)
	{
		if(Tx4.wrptr == Tx4.rdptr)
		{
			Tx4.emptly = TRUE;
			// Disable the Transmit interrupt
			USART_ITConfig(UART4, USART_IT_TC, DISABLE);
		}else{
			// Write one byte to the transmit data register
			USART_SendData(UART4,(uint16_t)Tx4.buffer[Tx4.rdptr]);
			// post increment
			Tx4.rdptr++;
			// No mas de 2048 bytes
			// Tx4.rdptr &= (uint32_t)2047;
			Tx4.rdptr &= (uint32_t)255;
			// Fin de la transmision
		}
	}
}



/**
  * @brief  This function handles TIM4 global interrupt request.
  * @param  None
  * @retval None
  */
void
TIM4_IRQHandler(void)
{
uint16_t capture;

	if (TIM_GetITStatus(TIM4, TIM_IT_CC1) != RESET)
	{

		// disk timer
		disk_timerproc();

		// hundredth second counter
		hundredth.counter++;
		// write flag
		hundredth.flag = TRUE;
		// to avoid overflow
		hundredth.counter &= 0x7FFFFFFF;

		// Reload
		capture = TIM_GetCapture1(TIM4);
		TIM_SetCompare1(TIM4, capture + 1000);
		TIM_ClearITPendingBit(TIM4, TIM_IT_CC1);
	}

	if (TIM_GetITStatus(TIM4, TIM_IT_CC2) != RESET)
	{
		// tenth second counter
		tenth.counter++;
		// write flag
		tenth.flag = TRUE;
		// lo avoid overflow
		tenth.counter &= 0x7FFFFFFF;

		// Reload
		capture = TIM_GetCapture2(TIM4);
		TIM_SetCompare2(TIM4, capture + 10000);
		TIM_ClearITPendingBit(TIM4, TIM_IT_CC2);
	}

}





/**
  * @brief  This function handles External line 0 interrupt request.
  * @param  None
  * @retval None
  */
void EXTI0_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line0) != RESET)
		{
		// Inc Counter
		ExtIntCounter[0]++;
		// Reset Read/Write Flag
		ExtIntFlag[0]=TRUE;
		// Clear the EXTI line 0 pending bit
		EXTI_ClearITPendingBit(EXTI_Line0);
		}
}


/**
  * @brief  This function handles External line 0 interrupt request.
  * @param  None
  * @retval None
  */
void EXTI1_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line1) != RESET)
		{
		// Inc Counter
		ExtIntCounter[1]++;
		// Reset Read/Write Flag
		ExtIntFlag[1]=TRUE;
		// Clear the EXTI line 1 pending bit
		EXTI_ClearITPendingBit(EXTI_Line1);
		}
}


/**
  * @brief  This function handles External line 4 interrupt request.
  * @param  None
  * @retval None
  */
void EXTI4_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line4) != RESET)
		{
		// Inc Counter
		ExtIntCounter[3]++;
		// Reset Read/Write Flag
		ExtIntFlag[3]=TRUE;
		// Clear the EXTI line 4 pending bit
		EXTI_ClearITPendingBit(EXTI_Line4);
		}
}


/**
  * @brief  This function handles External lines 9 to 5 interrupt request.
  * @param  None
  * @retval None
  */
void EXTI9_5_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line5) != RESET)
		{
	    // Inc Counter
	    ExtIntCounter[2]++;
	    // Reset Read/Write Flag
	    ExtIntFlag[2]=TRUE;
		// Clear the EXTI line 1 pending bit
		EXTI_ClearITPendingBit(EXTI_Line5);
		}
}




/****************************************************************************
  * @brief  This function handles RTC Alarm interrupt request.
  * @param  None
  * @retval None
  */
uint32_t actual_alarm_seconds;

void
RTCAlarm_IRQHandler(void)
{


	if(RTC_GetITStatus(RTC_IT_ALR) != RESET)
	{

		// Set RTC WakeUp Flag
		dosage_SetRTCWakeUpFlag();

		// Read RTC seconds counter
		actual_alarm_seconds = RTC_GetCounter();

		void dosage_SetPreviousSeconds(uint32_t secs);
		dosage_SetPreviousSeconds(actual_alarm_seconds);

		// next wake up seconds
		// actual_alarm_seconds += 10;
		// reconfigure RTC Wake Up Alarm
		// hw_lpmode_ReconfigureRTCAlarm(actual_alarm_seconds);

		// Clear EXTI line17 pending bit
		EXTI_ClearITPendingBit(EXTI_Line17);
		// Check if the Wake-Up flag is set
		if(PWR_GetFlagStatus(PWR_FLAG_WU) != RESET)
			{
			// Clear Wake Up flag
			PWR_ClearFlag(PWR_FLAG_WU);
			}
		// Wait until last write operation on RTC registers has finished
		RTC_WaitForLastTask();

		// Clear RTC Alarm interrupt pending bit
		RTC_ClearITPendingBit(RTC_IT_ALR);
		// Wait until last write operation on RTC registers has finished
		RTC_WaitForLastTask();

	}

	if(RTC_GetITStatus(RTC_IT_OW) != RESET)
		{
		// Clear RTC Alarm interrupt pending bit
		RTC_ClearITPendingBit(RTC_IT_OW);
		// Wait until last write operation on RTC registers has finished
		RTC_WaitForLastTask();
		}

	if(RTC_GetITStatus(RTC_IT_SEC) != RESET)
		{
		// Clear RTC Alarm interrupt pending bit
		RTC_ClearITPendingBit(RTC_IT_SEC);
		// Wait until last write operation on RTC registers has finished
		RTC_WaitForLastTask();
		}

}








/*********************** END OF FILE ******************************************/
