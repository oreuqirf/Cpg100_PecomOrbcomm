/**
  *************************************************************************************
  * @file    hw_config.h
  * @author  FRiq
  * @version Rev2.0
  * @date    2018/02/15
  * @brief   This file contains definitions for Leds, and COM ports hardware resources.
  *************************************************************************************
  */
  
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _HW_CONFIG_H
 #define _HW_CONFIG_H

#ifdef __cplusplus
 extern "C" {
#endif

#if !defined (USE_RIEGO_REMOTO_REV1)
 #define USE_RIEGO_REMOTO_REV1
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

typedef enum 
{
  LED1 = 0,
  LED2 = 1,
}LED_TypeDef;

typedef enum 
{
  COM1 = 0,
  COM2 = 1,
  COM3 = 2,
  COM4 = 3
}COM_TypeDef;  

#define COM1 0
#define COM2 1
#define COM3 2
#define COM4 3

typedef struct {
	unsigned char buffer[256];
	uint32_t wrptr;
	uint32_t rdptr;
	boolean  emptly;
	boolean  timeout;
}com_buffer_TypeDef;

typedef struct {
	unsigned char buffer[256];
	uint32_t hundredth[256];
	uint32_t old_hundredth[256];
	uint32_t wrptr;
	uint32_t rdptr;
	boolean  emptly;
	boolean  timeout;
}timeout_com_buffer_TypeDef;

typedef struct {
	unsigned char buffer[2048];
	uint32_t wrptr;
	uint32_t rdptr;
	boolean  emptly;
}bigger_com_buffer_TypeDef;

typedef struct{
	uint32_t counter;
	boolean  flag;
}timer_TypeDef;




/** @defgroup Led Exported_Functions
  *
  */
/*
void hw_led_LEDInit(LED_TypeDef Led);
void hw_led_LEDOn(LED_TypeDef Led);
void hw_led_LEDOff(LED_TypeDef Led);
void hw_led_LEDToggle(LED_TypeDef Led);
*/

/** @defgroup ExtInt Exported_Functions
  *
  */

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

void    hw_extint_EXTI0_Config(void);
void    hw_extint_EXTI1_Config(void);
void    hw_extint_EXTI9_5_Config(void);
void    hw_extint_EXTI4_Config(void);

void    hw_extint_AccumUpdate(void);
void    hw_extint_FrequencyUpdate(void);
void    hw_extint_FlowVolumeUpdate(void);
int32_t hw_extint_GetFrequency(uint32_t channel);
int32_t hw_extint_GetAccum(uint32_t channel);
float   hw_extint_GetFlow(uint32_t channel);
float   hw_extint_GetVolume(uint32_t channel);
accum_TypeDef * hw_extint_GetPointer(uint32_t channel);
void    hw_extint_AccumPreset(uint32_t channel, int32_t value);
void    hw_extint_PrintValues(void);

/** @defgroup RIEGO REMOTO REV1.0 COM Exported_Functions
  *
  */
void hw_usart_COMInit(COM_TypeDef _COM, USART_InitTypeDef* USART_InitStruct);
void hw_usart_COM1Init(USART_InitTypeDef* USART_InitStruct);
void hw_usart_COM2Init(uint32_t baudrate);
void hw_usart_COM3Init(uint32_t baudrate);
void hw_usart_COM4Init(void);

void hw_usart_USART1Disable(void);
void hw_usart_USART2Disable(void);
void hw_usart_USART3Disable(void);
void hw_usart_USART4Disable(void);

void hw_usart_WriteBytetoCOM(COM_TypeDef _COM, uint8_t * txbyte);
void hw_usart_WriteBytetoCOM1(uint8_t txbyte);
void hw_usart_WriteBytetoCOM2(COM_TypeDef _COM, uint8_t * txbyte);
boolean hw_usart_ReadBytefromCOM(COM_TypeDef _COM, uint8_t * rxbyte);
boolean hw_usart_ReadBytefromCOM1(COM_TypeDef _COM, uint8_t * rxbyte);
boolean hw_usart_ReadBytefromCOM2(COM_TypeDef _COM, uint8_t * rxbyte);
boolean hw_usart_IsCOMTxBufferBusy(COM_TypeDef _COM);
boolean hw_usart_IsCOMRxBufferBusy(COM_TypeDef _COM);
void hw_usart_StartCom1Now(void);
void hw_usart_StartCOM2Now(void);
void hw_usart_StartCOM3Now(void);
void hw_usart_StartCOM4Now(void);

void hw_usart_StartComNow(COM_TypeDef _COM);
void hw_usart_WaitForCom(COM_TypeDef _COM);
void hw_usart_WaitForCom1(void);
void hw_usart_WaitForCom2(COM_TypeDef _COM);
//void hw_usart_COM1forFUN(void);
//void hw_usart_COM2forFUN(void);

void    hw_usart_WriteByteToUART1(uint8_t var);
boolean hw_usart_IsTx1BufferBusy(void);
boolean hw_usart_IsTx1BufferEmptly(void);
boolean hw_usart_ReadByteFromUART1(COM_TypeDef _COM, uint8_t * rxbyte);

void Uart1_ptt_config(void);
void PTT_Uart1_Machine(void);


////////////////////////////////////////////////////////////////////////


void    hw_usart_WriteByteToUART2(uint8_t var);
uint8_t hw_usart_ReadByteFromUART2(void);
boolean hw_usart_IsTx2BufferBusy(void);
boolean hw_usart_IsTx2BufferEmptly(void);
boolean hw_usart_IsRx2BufferBusy(void);

void Uart2_ptt_config(void);
void PTT_Uart2_Machine(void);

uint8_t hw_usart_ReadHundredthFromUART2(uint32_t * hundredth, uint32_t * old_hundredth);

///////////////////////////////////////////////////////////////////////

void    hw_usart_WriteByteToUART3(uint8_t var);
uint8_t hw_usart_ReadByteFromUART3(void);

boolean hw_usart_IsTx3BufferBusy(void);
boolean hw_usart_IsTx3BufferEmptly(void);
boolean hw_usart_IsRx3BufferBusy(void);

void Uart3_ptt_config(void);
void PTT_Uart3_Machine(void);

uint8_t hw_usart_ReadHundredthFromUART3(uint32_t * hundredth, uint32_t * old_hundredth);

///////////////////////////////////////////////////////////////////

void    hw_usart_WriteByteToUART4(uint8_t var);
uint8_t hw_usart_ReadByteFromUART4(void);

boolean hw_usart_IsTx4BufferBusy(void);
boolean hw_usart_IsTx4BufferEmptly(void);
boolean hw_usart_IsRx4BufferBusy(void);
boolean hw_usart_IsRx4Timeout(void);

#define UART4_DRIVER_OUTPUT_ENABLED   Bit_SET
#define UART4_RECEIVER_OUTPUT_ENABLED Bit_RESET
void hw_usart_UART4Mode(BitAction UartMode);

void Uart4_ptt_config(void);
void PTT_Uart4_Machine(void);

uint8_t hw_usart_ReadHundredthFromUART4(uint32_t * hundredth, uint32_t * old_hundredth);

///////////////////////////////////////////////////////////////////


/** @defgroup RIEGO REMOTO REV1.0 RTC Exported_Functions
  *
  */
typedef struct
{
  uint32_t year;
  uint32_t month;
  uint32_t day;
  uint32_t weekday;
  uint32_t hour;
  uint32_t min;
  uint32_t sec;
}calendar_date_time_TypeDef;

void hw_rtc_RTC_Init(void);
void hw_rtc_UpdateDateAndTime(void);
void hw_rtc_SetDateAndTime(calendar_date_time_TypeDef * tm);
void hw_rtc_GetDateAndTime(calendar_date_time_TypeDef * rtc_tm);
uint32_t hw_rtc_ReturnPOSIXTime(void);


/** @defgroup RIEGO REMOTO REV1.0 TIM Exported_Functions
  *
  */

void hw_tim_BaseTimeInit(void);
void hw_tim_BaseTimeDisable(void);

uint32_t hw_tim_GetLSIFrequency(void);
uint32_t hw_tim_GetThousandthCounter(void);
uint32_t hw_tim_GetHundredthCounter(void);
uint32_t hw_tim_GetTenthCounter(void);
uint32_t hw_tim_GetSecondsCounter(void);
    void hw_tim_IncSecondsCounter(void);


/** @defgroup RIEGO REMOTO REV1.0 EEPROM Exported_Functions
  *
  */
boolean hw_eeprom_WriteUint32(uint32_t Address, uint32_t ProgramWord);
boolean hw_eeprom_ReadUint32(uint32_t Address, uint32_t * ReadWord);


/** @defgroup RIEGO REMOTO REV1.0 EEPROM Exported_Functions
  *
  */
void hw_io_AllPinsInputs(void);

// cpu power
#define CPUPOWER_DISABLE Bit_SET
#define CPUPOWER_ENABLE  Bit_RESET
void hw_io_CpuPowerPinConfiguration(void);
void hw_io_CpuPowerPinAction(BitAction GValue);

// modem power
#define MODEMPOWER_DISABLE Bit_RESET
#define MODEMPOWER_ENABLE  Bit_SET
void hw_io_ModemPowerPinConfiguration(void);
void hw_io_ModemPowerPinAction(BitAction GValue);

// sensor power
#define SENSORPOWER_DISABLE Bit_RESET
#define SENSORPOWER_ENABLE  Bit_SET
void hw_io_SensorPowerPinConfiguration(void);
void hw_io_SensorPowerPinAction(BitAction GValue);


#define SIMCARD_1_ENABLE Bit_SET
#define SIMCARD_0_ENABLE Bit_RESET
void hw_io_SimCardChipSelectPinConfiguration(void);
void hw_io_SimCardChipSelectPinAction(BitAction SIMCARD_CS);

void hw_io_WatchDogConfig(void);
void hw_io_WatchDogUpdate(void);


/** @defgroup RIEGO REMOTO REV1.0 Low Power Modes Exported_Functions
  *
  */
void hw_lpmode_AllPeripheralsPowerDown(void);
void hw_lpmode_ReconfigureRTCAlarm(uint32_t alarm_seconds);
void hw_lpmode_StopMode(void);

/** @defgroup RIEGO REMOTO REV1.0 Water Level Exported_Functions
 *
 */
    void hw_adc_ADCWithDmaConfig(void);
    void hw_adc_PowerDown(void);
uint32_t hw_adc_RawUpdate(uint32_t channel);

/*
 * DAC
 */
void hw_dac_Configuration(void);
void hw_dac_ChannelUpdate(uint32_t ch,uint32_t value);


/** @defgroup Digital Inputs Digital Outputs
 *
 */

void hw_do_Config(void);
void hw_do_SetDO(uint8_t channel,uint8_t value);
uint8_t hw_do_GetDO(uint8_t channel);
uint8_t hw_do_GetDOs(void);
void hw_do_Update(void);
void hw_do_Write(uint8_t valor);

void hw_di_Config(void);
uint16_t hw_di_GetDIs(void);
 uint8_t hw_di_GetDI(uint8_t channel);
void hw_di_SetLogicDIs(uint8_t);
void hw_di_Update(void);
void hw_di_PrintValues(void);
void hw_di_SetLogicDI(uint8_t channel,uint8_t value);


/* SPI FLASH --------------------------------------------------------------- */

void hw_spi_Init(void);
void hw_spi_DeInit(void);

void hw_spi_BulkErase(void);
void hw_spi_SectorErase(uint32_t SectorAddr);
void hw_spi_PageErase(uint32_t PageAddr);
void hw_spi_ReadBuffer(uint8_t* pBuffer, uint32_t ReadAddr, uint32_t NumByteToRead);
void hw_spi_WriteBuffer(uint32_t WriteAddr, uint8_t* pBuffer, uint16_t NumByteToWrite);

/*----------------------------------------------------------------------------*/

void main_Delay(uint32_t delay);


#ifdef __cplusplus
 }
#endif

#endif // _HW_CONFIG_H

/********************* END OF FILE *****************************/
