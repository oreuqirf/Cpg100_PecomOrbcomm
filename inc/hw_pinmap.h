/**
  ******************************************************************************
  * @file    hw_pinmap.h
  * @author  FRiq
  * @version Rev1.0
  * @date    2012/07/20
  * @brief   This file contains hardware definitions for all hardware resources.
  ******************************************************************************
  */



// LEDS

#define LEDn                             2

#define LED1_PIN                         GPIO_Pin_2
#define LED1_GPIO_PORT                   GPIOC
#define LED1_GPIO_CLK                    RCC_AHBPeriph_GPIOC

#define LED2_PIN                         GPIO_Pin_1
#define LED2_GPIO_PORT                   GPIOC
#define LED2_GPIO_CLK                    RCC_AHBPeriph_GPIOC

// COMMs

#define COMn                        3

// COM port1, connected to USART1

#define COM1_USART                  USART1
#define COM1_CLK                    RCC_APB2Periph_USART1

#define COM1_TX_PIN                 GPIO_Pin_9
#define COM1_TX_GPIO_PORT           GPIOA
#define COM1_TX_GPIO_CLK            RCC_APB2Periph_GPIOA
#define COM1_TX_SOURCE              GPIO_PinSource9
#define COM1_TX_AF                  GPIO_AF_USART1

#define COM1_RX_PIN                 GPIO_Pin_10
#define COM1_RX_GPIO_PORT           GPIOA
#define COM1_RX_GPIO_CLK            RCC_APB2Periph_GPIOA
#define COM1_RX_SOURCE              GPIO_PinSource10
#define COM1_RX_AF                  GPIO_AF_USART1
/*
#define COM1_CTS_PIN                GPIO_Pin_11
#define COM1_CTS_GPIO_PORT          GPIOA
#define COM1_CTS_GPIO_CLK           RCC_APB2Periph_GPIOA
#define COM1_CTS_SOURCE             GPIO_PinSource11
#define COM1_CTS_AF                 GPIO_AF_USART1

#define COM1_RTS_PIN                GPIO_Pin_12
#define COM1_RTS_GPIO_PORT          GPIOA
#define COM1_RTS_GPIO_CLK           RCC_APB2Periph_GPIOA
#define COM1_RTS_SOURCE             GPIO_PinSource12
#define COM1_RTS_AF                 GPIO_AF_USART1
*/
#define COM1_IRQn                   USART1_IRQn

// COM port2, connected to USART2

#define COM2_USART                  USART2
#define COM2_CLK                    RCC_APB1Periph_USART2

#define COM2_TX_PIN                 GPIO_Pin_2
#define COM2_TX_GPIO_PORT           GPIOA
#define COM2_TX_GPIO_CLK            RCC_APB2Periph_GPIOA
#define COM2_TX_SOURCE              GPIO_PinSource2
#define COM2_TX_AF                  GPIO_AF_USART2

#define COM2_RX_PIN                 GPIO_Pin_3
#define COM2_RX_GPIO_PORT           GPIOA
#define COM2_RX_GPIO_CLK            RCC_APB2Periph_GPIOA
#define COM2_RX_SOURCE              GPIO_PinSource3
#define COM2_RX_AF                  GPIO_AF_USART2

#define COM2_IRQn                   USART2_IRQn

// COM port3, connected to USART3

#define COM3_USART                  USART3
#define COM3_CLK                    RCC_APB1Periph_USART3

#define COM3_TX_PIN                 GPIO_Pin_10
#define COM3_TX_GPIO_PORT           GPIOB
#define COM3_TX_GPIO_CLK            RCC_APB2Periph_GPIOB
#define COM3_TX_SOURCE              GPIO_PinSource10
#define COM3_TX_AF                  GPIO_AF_USART3

#define COM3_RX_PIN                 GPIO_Pin_11
#define COM3_RX_GPIO_PORT           GPIOB
#define COM3_RX_GPIO_CLK            RCC_APB2Periph_GPIOB
#define COM3_RX_SOURCE              GPIO_PinSource11
#define COM3_RX_AF                  GPIO_AF_USART3

#define COM3_IRQn                   USART3_IRQn


#define GPIO_USART1                  GPIOA
#define GPIO_RTS1Pin                 GPIO_Pin_8
#define GPIO_Tx1Pin                  GPIO_Pin_9
#define GPIO_Rx1Pin                  GPIO_Pin_10

#define GPIO_USART2                  GPIOD
#define GPIO_Rx2Pin                  GPIO_Pin_6
#define GPIO_Tx2Pin                  GPIO_Pin_5
#define GPIO_RTS2Pin                 GPIO_Pin_4
#define GPIO_CTS2Pin                 GPIO_Pin_3

#define GPIO_USART3                  GPIOB
#define GPIO_USART3_E                GPIOE
#define GPIO_Tx3Pin                  GPIO_Pin_10
#define GPIO_Rx3Pin                  GPIO_Pin_11
#define GPIO_RTS3Pin                 GPIO_Pin_15 //PE.15

#define GPIO_UART4                   GPIOC
#define GPIO_Tx4Pin                  GPIO_Pin_10
#define GPIO_Rx4Pin                  GPIO_Pin_11
#define GPIO_RTS4Pin                 GPIO_Pin_12



// Pulse Inputs - External Interrupts

#define COM1_CTS_PIN                GPIO_Pin_11
#define COM1_CTS_GPIO_PORT          GPIOA
#define COM1_CTS_GPIO_CLK           RCC_APB2Periph_GPIOA
#define COM1_CTS_SOURCE             GPIO_PinSource11
#define COM1_CTS_AF                 GPIO_AF_USART1


/** @addtogroup LOW_LEVEL_I2C_EE
  * @{
  */
/**
  * @brief  I2C EEPROM Interface pins
  */

#define sEE_I2C                          I2C1
#define sEE_I2C_CLK                      RCC_APB1Periph_I2C1
#define sEE_I2C_SCL_PIN                  GPIO_Pin_6                  /* PB.06 */
#define sEE_I2C_SCL_GPIO_PORT            GPIOB                       /* GPIOB */
#define sEE_I2C_SCL_GPIO_CLK             RCC_APB2Periph_GPIOB
#define sEE_I2C_SCL_SOURCE               GPIO_PinSource6
#define sEE_I2C_SCL_AF                   GPIO_AF_I2C1
#define sEE_I2C_SDA_PIN                  GPIO_Pin_7                  /* PB.07 */
#define sEE_I2C_SDA_GPIO_PORT            GPIOB                       /* GPIOB */
#define sEE_I2C_SDA_GPIO_CLK             RCC_APB2Periph_GPIOB
#define sEE_I2C_SDA_SOURCE               GPIO_PinSource7
#define sEE_I2C_SDA_AF                   GPIO_AF_I2C1
#define sEE_I2C_WP_PIN                   GPIO_Pin_5                  /* PB.05 */
#define sEE_I2C_WP_GPIO_PORT             GPIOB                       /* GPIOB */
#define sEE_I2C_WP_GPIO_CLK              RCC_APB2Periph_GPIOB
#define sEE_M24C64_32

#define sEE_I2C_DMA                      DMA1
#define sEE_I2C_DMA_CHANNEL_TX           DMA1_Channel6
#define sEE_I2C_DMA_CHANNEL_RX           DMA1_Channel7
#define sEE_I2C_DMA_FLAG_TX_TC           DMA1_IT_TC6
#define sEE_I2C_DMA_FLAG_TX_GL           DMA1_IT_GL6
#define sEE_I2C_DMA_FLAG_RX_TC           DMA1_IT_TC7
#define sEE_I2C_DMA_FLAG_RX_GL           DMA1_IT_GL7
#define sEE_I2C_DMA_CLK                  RCC_AHBPeriph_DMA1
#define sEE_I2C_DR_Address               ((uint32_t)0x40005410)
#define sEE_USE_DMA

#define sEE_I2C_DMA_TX_IRQn              DMA1_Channel6_IRQn
#define sEE_I2C_DMA_RX_IRQn              DMA1_Channel7_IRQn
#define sEE_I2C_DMA_TX_IRQHandler        DMA1_Channel6_IRQHandler
#define sEE_I2C_DMA_RX_IRQHandler        DMA1_Channel7_IRQHandler
#define sEE_I2C_DMA_PREPRIO              0
#define sEE_I2C_DMA_SUBPRIO              0

#define sEE_DIRECTION_TX                 0
#define sEE_DIRECTION_RX                 1

/* Time constant for the delay caclulation allowing to have a millisecond
   incrementing counter. This value should be equal to (System Clock / 1000).
   ie. if system clock = 32MHz then sEE_TIME_CONST should be 32. */
#define sEE_TIME_CONST          32

/**
  * @}
  */

// MODULE CPU POWER SUPPLY
#define CPUPOWER_GPIO_PORT 				GPIOE
#define CPUPOWER_PIN     				GPIO_Pin_2
#define CPUPOWER_GPIO_CLK 				RCC_APB2Periph_GPIOE

// SENSOR POWER SUPPLY
#define SENSORPOWER_GPIO_PORT 			GPIOD
#define SENSORPOWER_PIN    				GPIO_Pin_0
#define SENSORPOWER_GPIO_CLK 			RCC_APB2Periph_GPIOD

// MODEM POWER SUPPLY
#define MODEMPOWER_GPIO_PORT 			GPIOA
#define MODEMPOWER_PIN     				GPIO_Pin_4
#define MODEMPOWER_GPIO_CLK				RCC_APB2Periph_GPIOA


// WATCHDOG PIN
#define WATCHDOG_GPIO_PORT   			GPIOE
#define WATCHDOG_PIN      				GPIO_Pin_0
#define WATCHDOG_GPIO_CLK    			RCC_APB2Periph_GPIOE


// DIGITAL OUTPUTS
#define DIGITAL_OUTPUT_0_GPIO_PORT		GPIOD
#define DIGITAL_OUTPUT_0_PIN      		GPIO_Pin_15
#define DIGITAL_OUTPUT_0_GPIO_CLK 		RCC_APB2Periph_GPIOD

#define DIGITAL_OUTPUT_1_GPIO_PORT		GPIOD
#define DIGITAL_OUTPUT_1_PIN      		GPIO_Pin_14
#define DIGITAL_OUTPUT_1_GPIO_CLK 		RCC_APB2Periph_GPIOD

#define DIGITAL_OUTPUT_2_GPIO_PORT		GPIOD
#define DIGITAL_OUTPUT_2_PIN      		GPIO_Pin_13
#define DIGITAL_OUTPUT_2_GPIO_CLK 		RCC_APB2Periph_GPIOD

#define DIGITAL_OUTPUT_3_GPIO_PORT		GPIOD
#define DIGITAL_OUTPUT_3_PIN      		GPIO_Pin_12
#define DIGITAL_OUTPUT_3_GPIO_CLK 		RCC_APB2Periph_GPIOD


// EXTERNAL INTERRUPT AS DIGITAL INPUTS

#define DIGITAL_INPUT_0_GPIO_PORT		GPIOB
#define DIGITAL_INPUT_0_PIN      		GPIO_Pin_0
#define DIGITAL_INPUT_0_GPIO_CLK 		RCC_APB2Periph_GPIOB

#define DIGITAL_INPUT_1_GPIO_PORT		GPIOB
#define DIGITAL_INPUT_1_PIN      		GPIO_Pin_1
#define DIGITAL_INPUT_1_GPIO_CLK 		RCC_APB2Periph_GPIOB

#define DIGITAL_INPUT_2_GPIO_PORT		GPIOC
#define DIGITAL_INPUT_2_PIN      		GPIO_Pin_5
#define DIGITAL_INPUT_2_GPIO_CLK 		RCC_APB2Periph_GPIOC

#define DIGITAL_INPUT_3_GPIO_PORT		GPIOC
#define DIGITAL_INPUT_3_PIN      		GPIO_Pin_4
#define DIGITAL_INPUT_3_GPIO_CLK 		RCC_APB2Periph_GPIOC


// 4-20mA Analog Inputs Pins Definitions
#define  ANALOG_INPUT_0_PIN       		GPIO_Pin_0
#define  ANALOG_INPUT_0_GPIO_CLK  		RCC_APB2Periph_GPIOC
#define  ANALOG_INPUT_0_GPIO_PORT  		GPIOC
#define  ANALOG_INPUT_0_ADC_CHANNEL  	ADC_Channel_10

#define  ANALOG_INPUT_1_PIN       		GPIO_Pin_1
#define  ANALOG_INPUT_1_GPIO_CLK  		RCC_APB2Periph_GPIOC
#define  ANALOG_INPUT_1_GPIO_PORT  		GPIOC
#define  ANALOG_INPUT_1_ADC_CHANNEL  	ADC_Channel_11

#define  ANALOG_INPUT_2_PIN       		GPIO_Pin_2
#define  ANALOG_INPUT_2_GPIO_CLK  		RCC_APB2Periph_GPIOC
#define  ANALOG_INPUT_2_GPIO_PORT  		GPIOC
#define  ANALOG_INPUT_2_ADC_CHANNEL  	ADC_Channel_12

#define  ANALOG_INPUT_3_PIN       		GPIO_Pin_3
#define  ANALOG_INPUT_3_GPIO_CLK  		RCC_APB2Periph_GPIOC
#define  ANALOG_INPUT_3_GPIO_PORT  		GPIOC
#define  ANALOG_INPUT_3_ADC_CHANNEL  	ADC_Channel_13

#define  ANALOG_INPUT_4_PIN       		GPIO_Pin_7
#define  ANALOG_INPUT_4_GPIO_CLK  		RCC_APB2Periph_GPIOA
#define  ANALOG_INPUT_4_GPIO_PORT  		GPIOA
#define  ANALOG_INPUT_4_ADC_CHANNEL  	ADC_Channel_7


#define GPIO_EXTINT                  GPIOB
#define GPIO_EXTINT_C                GPIOC
#define GPIO_ExtInt0Pin              GPIO_Pin_0
#define GPIO_ExtInt1Pin              GPIO_Pin_1
#define GPIO_ExtInt4Pin              GPIO_Pin_4
#define GPIO_ExtInt5Pin              GPIO_Pin_5

#define EXTI_LINE0_EXTINT            EXTI_Line0
#define EXTI_LINE1_EXTINT            EXTI_Line1
#define EXTI_LINE4_EXTINT            EXTI_Line4
#define EXTI_LINE5_EXTINT            EXTI_Line5

#define GPIO_PORT_SOURCE_EXTINT      GPIO_PortSourceGPIOB
#define GPIO_PORT_SOURCE_EXTINT_C    GPIO_PortSourceGPIOC
#define GPIO_PIN0_SOURCE_EXTINT      GPIO_PinSource0
#define GPIO_PIN1_SOURCE_EXTINT      GPIO_PinSource1
#define GPIO_PIN4_SOURCE_EXTINT      GPIO_PinSource4
#define GPIO_PIN5_SOURCE_EXTINT      GPIO_PinSource5

/* SPI FLASH *******************************************************/

#define GPIO_SPIFLASH                GPIOC
#define GPIO_CSPin                   GPIO_Pin_8
#define GPIO_WPPin                   GPIO_Pin_7
#define GPIO_HoldPin                 GPIO_Pin_6

#define GPIO_SECUREDIGITAL           GPIOB

#define GPIO_SECUREDIGITAL_CSPin    GPIO_Pin_12


#define SPI_FLASH_CS_LOW()    		GPIO_ResetBits(GPIOC, GPIO_Pin_8)
#define SPI_FLASH_CS_HIGH()   		GPIO_SetBits(GPIOC, GPIO_Pin_8)

#define SPI_FLASH_WP_LOW()    		GPIO_ResetBits(GPIOC, GPIO_Pin_7)
#define SPI_FLASH_WP_HIGH()   		GPIO_SetBits(GPIOC, GPIO_Pin_7)

#define SPI_FLASH_HOLD_LOW()    	GPIO_ResetBits(GPIOC, GPIO_Pin_6)
#define SPI_FLASH_HOLD_HIGH()   	GPIO_SetBits(GPIOC, GPIO_Pin_6)

#define SECUREDIGITAL_CS_HIGH()    	GPIO_SetBits(GPIOB, GPIO_Pin_12)


/********* DAC *******************************************************/

#define GPIO_DAC                     GPIOA
#define GPIO_DAC1Pin                 GPIO_Pin_4
#define GPIO_DAC2Pin                 GPIO_Pin_5

/********* SIMCARD ***************************************************/

#define SIMCARDCS_GPIO_PORT          GPIOB
#define SIMCARDCS_GPIO_CLK  		 RCC_APB2Periph_GPIOB
#define SIMCARDCS_PIN                GPIO_Pin_12
