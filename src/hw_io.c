/**
  ******************************************************************************
  * @file    simcom_io.c
  * @author  FRiq
  * @version R2.0
  * @date    27/12/2010
  * @brief   SIMCOM I/O
  *          Short Message Service Functions
  *          GPRS Functions
  ******************************************************************************
  * <h2><center>&copy; COPYRIGHT ISINGSA </center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/
#define  _HWIO_PRINT_

/* Private macro -------------------------------------------------------------*/

/* Private const -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

/*
void
hw_io_AllPinsInputs(void)
{
GPIO_InitTypeDef GPIO_InitStructure;

	// Reset ALL port pins
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_All;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	// GPIO_Pin_5
	GPIO_InitStructure.GPIO_Pin = 0xFFDF;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	// GPIO_Pin_0 & GPIO_Pin_1
	GPIO_InitStructure.GPIO_Pin = 0xFFFC;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	// GPIO PORT E
	GPIO_InitStructure.GPIO_Pin = 0x60FF;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOE, &GPIO_InitStructure);

}
*/

void
hw_io_AllPinsInputs(void)
{
GPIO_InitTypeDef GPIO_InitStructure;

	// GPIO PORT A GPIO_Pin_0
	// GPIO PORT A GPIO_Pin_4
	GPIO_InitStructure.GPIO_Pin  = 0xFFEE;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	// GPIO PORT B GPIO_Pin_2
	GPIO_InitStructure.GPIO_Pin  = 0xFFFC;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin  = 0x1FFF;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOC, &GPIO_InitStructure);

	// GPIO PORT D GPIO_Pin_0
	GPIO_InitStructure.GPIO_Pin  = 0xFFFE;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOD, &GPIO_InitStructure);

	// GPIO PORT E GPIO_Pin_2 GPIO_Pin_0
	GPIO_InitStructure.GPIO_Pin = 0xFFFA;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOE, &GPIO_InitStructure);

}


// -----------------------------------------------------------------------------------------------

/**
  * @brief CPU Power supply Enable/Disable
  * @param  None
  * @retval None
  */
void
hw_io_CpuPowerPinConfiguration(void)
{
GPIO_InitTypeDef GPIO_InitStructure;

	// Clock Configuration
	RCC_APB2PeriphClockCmd(CPUPOWER_GPIO_CLK, ENABLE);

	// GPIO configuration
	GPIO_InitStructure.GPIO_Pin   = CPUPOWER_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
	GPIO_Init(CPUPOWER_GPIO_PORT, &GPIO_InitStructure);

	// Default Value
	GPIO_WriteBit(CPUPOWER_GPIO_PORT, CPUPOWER_PIN, Bit_SET);
}

void
hw_io_CpuPowerPinAction(BitAction GValue)
{
	// Action
	GPIO_WriteBit(CPUPOWER_GPIO_PORT, CPUPOWER_PIN, (BitAction)GValue);
}


/**
  * @brief CPU Power supply Enable/Disable
  * @param  None
  * @retval None
  */
void
hw_io_ModemPowerPinConfiguration(void)
{
GPIO_InitTypeDef GPIO_InitStructure;

	// Clock Configuration
	RCC_APB2PeriphClockCmd(MODEMPOWER_GPIO_CLK, ENABLE);

	// GPIO configuration
	GPIO_InitStructure.GPIO_Pin   = MODEMPOWER_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
	GPIO_Init(MODEMPOWER_GPIO_PORT, &GPIO_InitStructure);

	// Default Value
	GPIO_WriteBit(MODEMPOWER_GPIO_PORT, MODEMPOWER_PIN, Bit_SET);
}

void
hw_io_ModemPowerPinAction(BitAction GValue)
{
	// Action
	GPIO_WriteBit(MODEMPOWER_GPIO_PORT, MODEMPOWER_PIN, (BitAction)GValue);
}

/**
  * @brief  SENSOR Power supply Enable/Disable
  * @param  None
  * @retval None
  */
void
hw_io_SensorPowerPinConfiguration(void)
{
GPIO_InitTypeDef GPIO_InitStructure;

	// Clock Configuration
	RCC_APB2PeriphClockCmd(SENSORPOWER_GPIO_CLK, ENABLE);

	// GPIO configuration
	GPIO_InitStructure.GPIO_Pin   = SENSORPOWER_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
	GPIO_Init(SENSORPOWER_GPIO_PORT, &GPIO_InitStructure);

	// Default Value
	GPIO_WriteBit(SENSORPOWER_GPIO_PORT, SENSORPOWER_PIN, Bit_SET);
}

void
hw_io_SensorPowerPinAction(BitAction GValue)
{
	// Action
	GPIO_WriteBit(SENSORPOWER_GPIO_PORT, SENSORPOWER_PIN, (BitAction)GValue);
}





void
hw_io_SimCardChipSelectPinConfiguration(void)
{
GPIO_InitTypeDef GPIO_InitStructure;

	// Clock Configuration
	RCC_APB2PeriphClockCmd(SIMCARDCS_GPIO_CLK, ENABLE);

	// GPIO configuration
	GPIO_InitStructure.GPIO_Pin = SIMCARDCS_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(SIMCARDCS_GPIO_PORT, &GPIO_InitStructure);

	// Default Value
	GPIO_WriteBit(SIMCARDCS_GPIO_PORT, SIMCARDCS_PIN, Bit_RESET);
}

void
hw_io_SimCardChipSelectPinAction(BitAction SIMCARDSelect)
{
	// Action
	GPIO_WriteBit(SIMCARDCS_GPIO_PORT, SIMCARDCS_PIN, (BitAction)SIMCARDSelect);
}




/**
  * @brief  Configures Analog Power
  * @param  BitValue specifies if enable or disable
  * @retval None
  */
void
hw_io_WatchDogConfig(void)
{
GPIO_InitTypeDef  GPIO_InitStructure;

	// Enable the GPIO Clock
	RCC_APB2PeriphClockCmd(WATCHDOG_GPIO_CLK, ENABLE);

	// Configure the GPIO pin
	GPIO_InitStructure.GPIO_Pin = WATCHDOG_PIN;
	// GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(WATCHDOG_GPIO_PORT, &GPIO_InitStructure);

	// IWDG
	// timeout equal to 280 ms (the timeout may varies due to LSI frequency dispersion)
	// Enable write access to IWDG_PR and IWDG_RLR registers
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	// IWDG counter clock: 40KHz(LSI) / 128 =  KHz
	IWDG_SetPrescaler(IWDG_Prescaler_256);
	// Set counter reload value to 10000 = 8seg
	IWDG_SetReload(15000);
	// Reload IWDG counter
	IWDG_ReloadCounter();
	// Enable IWDG (the LSI oscillator will be enabled by hardware)
	IWDG_Enable();

	/*
	// IWDG timeout equal to 250 ms
	// (the timeout may varies due to LSI frequency dispersion)
	// Enable write access to IWDG_PR and IWDG_RLR registers
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	// IWDG counter clock: LSI/32
	IWDG_SetPrescaler(IWDG_Prescaler_32);
	// Set counter reload value to obtain 250ms IWDG TimeOut.
	// Counter Reload Value = 250ms/IWDG counter clock period
	//					  = 250ms / (LSI/32)
	//					  = 0.25s / (LsiFreq/32)
	//					  = LsiFreq/(32 * 4)
	//					  = LsiFreq/128
	//IWDG_SetReload(LsiFreq/128);
	// Reset after 4 seconds
	IWDG_SetReload(0xFFFF);
	// Reload IWDG counter
	IWDG_ReloadCounter();
	// Enable IWDG (the LSI oscillator will be enabled by hardware)
	IWDG_Enable();
	*/
}


void
hw_io_WatchDogUpdate(void)
{
	// WatchDog Update
	GPIO_WriteBit(WATCHDOG_GPIO_PORT, WATCHDOG_PIN, (BitAction)((1-GPIO_ReadOutputDataBit(WATCHDOG_GPIO_PORT, WATCHDOG_PIN))));
	// IWDG
	// timeout equal to 280 ms (the timeout may varies due to LSI frequency dispersion)
	// Enable write access to IWDG_PR and IWDG_RLR registers
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	// IWDG counter clock: 40KHz(LSI) / 128 =  KHz
	IWDG_SetPrescaler(IWDG_Prescaler_256);
	// Set counter reload value to 10000 = 8seg
	IWDG_SetReload(15000);
	// Reload IWDG counter
	IWDG_ReloadCounter();
}


