/********************************************************************************
* File Name          : main.c
* Author             : FRiq
* Version            : V2.0.1
* Date               : 2014/08/13
* Description        : Main program body
*********************************************************************************
* THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
* WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE TIME.
* AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY DIRECT,
* INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE
* CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE CODING
* INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
*********************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

// #include "system_stm32l1xx.h"

#include "calendar.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

#include "configuration.h"

// #include "dbasetable.h"
#include "analog.h"
#include "hispeed.h"

#include "consola.h"

#include "level.h"
#include "satellite.h"
#include "dosage.h"



/* Private typedef -----------------------------------------------------------*/

typedef struct{
	uint32_t l;
	uint16_t s[2];
	uint8_t  c[4];
	}myunion_TypeDef;

typedef struct{
	uint32_t    hundredth;
	uint32_t    old_hundredth;
	uint32_t    delta_hundredth;
	uint32_t    rtc_counter;
	uint32_t    tenth;
	uint32_t    old_tenth;
	uint32_t    tenth_counter;
	uint32_t    loop;
	uint32_t    tst_counter;
	uint32_t    seconds;
	uint32_t	oldseconds;
	calendar_date_time_TypeDef _time;
	}main_st;

/* Private define ------------------------------------------------------------*/
#define  _MAIN_PRINT_

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

main_st main_t;

/* External function prototypes ----------------------------------------------*/


/* Private function prototypes -----------------------------------------------*/

void main_WelcomeMessage(void);
void main_Delay(uint32_t delay);
void main_ConfigurationWatchDog(void);



/* Private functions ---------------------------------------------------------*/


/**
  * @brief  Main program.
  * @param  None
  * @retval None
  */
int
main(void)
{
USART_InitTypeDef USART_InitStructure;
uint32_t i;
myunion_TypeDef tmpu;

		//!< At this stage the microController clock setting is already configured,
		//   this is done through SystemInit() function which is called from startup
		//   file (startup_stm32l1xx_xx.s) before to branch to application main.
		//   To reconfigure the default setting of SystemInit() function, refer to
		//   system_stm32l1xx.c file


		hw_io_WatchDogConfig();
		// Internal WatchDog
		hw_io_WatchDogUpdate();

		// NVIC Configuration
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

		// Debug
		hw_lpmode_AllPeripheralsPowerDown();
		// All Pins Inputs
		// hw_io_AllPinsInputs();

		// Enable Power Supply
		hw_io_CpuPowerPinConfiguration();
		hw_io_CpuPowerPinAction(CPUPOWER_ENABLE);
		// Disable Modem Power Supply
		hw_io_ModemPowerPinConfiguration();
		hw_io_ModemPowerPinAction(MODEMPOWER_ENABLE);
		// Disable Sensors Power Supply
		hw_io_SensorPowerPinConfiguration();
		hw_io_SensorPowerPinAction(SENSORPOWER_DISABLE);


		// USART1 configured as follow:
		//    - BaudRate = 9600 baud
		//    - Word Length = 8 Bits
		//    - One Stop Bit
		//    - No parity
		//    - Hardware flow control disabled (RTS and CTS signals)
		//    - Receive and transmit enabled

		USART_InitStructure.USART_BaudRate = 9600;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		USART_InitStructure.USART_Parity = USART_Parity_No;
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

		// COM1 Initialization
		hw_usart_COM1Init(&USART_InitStructure);

		// COM2 Initialization
		hw_usart_COM2Init(9600);

		// COM3 Initialization
		hw_usart_COM3Init(9600);

		// COM4 Initialization 9600 bps
		hw_usart_COM4Init();

		hw_io_WatchDogConfig();
		#ifdef  _MAIN_PRINT_
		 printf("\n\rWATCHDOG TIMER ENABLED");
		#endif

		// Welcome Message over COM1
		main_WelcomeMessage();


		// CK_RTC clock selection
		RCC_APB1PeriphClockCmd( RCC_APB1Periph_PWR | RCC_APB1Periph_BKP, ENABLE );
		// Allow access to BKP Domain
		PWR_BackupAccessCmd( ENABLE );

		if (BKP_ReadBackupRegister(BKP_DR1) != 0xA5A5)
		  {
		  // Backup data register value is not correct or not yet programmed (when
		  // the first time the program is executed)
		  #ifdef  _MAIN_PRINT_
		   printf("\n\rBACKUP DATA NOT CORRECT ");
		  #endif

		  BKP_WriteBackupRegister(BKP_DR1, 0xA5A5);
		  }else{
		  #ifdef  _MAIN_PRINT_
		   printf("\n\rBACKUP DATA CORRECT A5A5");
		  #endif
		  }

		// RESET FLAGS

		// Check if the Power On Reset flag is set
		if (RCC_GetFlagStatus(RCC_FLAG_PORRST) != RESET)
		  {
		  //  printf("\r\n\n Power On Reset occurred....");
		  BKP_WriteBackupRegister(BKP_DR2,0);
		  #ifdef  _MAIN_PRINT_
		   printf("\n\rPOWER ON RESET ");
		  #endif
		  }

		/* Check if the system has resumed from IWDG reset */
		if (RCC_GetFlagStatus(RCC_FLAG_IWDGRST) != RESET)
		 {
		  //  printf("\r\n\n Power On Reset occurred....");
		  tmpu.s[0] = BKP_ReadBackupRegister(BKP_DR2);
		  tmpu.s[0]++;
		  BKP_WriteBackupRegister(BKP_DR2,tmpu.s[0]);
		  #ifdef  _MAIN_PRINT_
		   printf("\n\rI WATCHDOG RESET %d",(int)tmpu.s[0]);
		  #endif
		 }

		// Check if the Pin Reset flag is set
		if (RCC_GetFlagStatus(RCC_FLAG_PINRST) != RESET)
		 {
		  tmpu.s[0] = BKP_ReadBackupRegister(BKP_DR2);
		  tmpu.s[0]++;
		  BKP_WriteBackupRegister(BKP_DR2,tmpu.s[0]);
		  //  printf("\r\n\n External Reset occurred....");
		  #ifdef  _MAIN_PRINT_
		   printf("\n\rEXTERNAL RESET %d ",tmpu.s[0]);
		  #endif
		 }

		//Clear reset flags
		RCC_ClearFlag();


		// General Purpose Timers On
		hw_tim_BaseTimeInit();
		#ifdef  _MAIN_PRINT_
		 printf("\n\rGENERAL PURPOSE TIMERS ENABLED");
		#endif


		// RTC Acquisition
		hw_rtc_UpdateDateAndTime();
		calendar_GetDateAndTime(&main_t._time);
		#ifdef  _MAIN_PRINT_
		 printf("\r\nRTC %02d:%02d:%02d ",(int)main_t._time.hour,(int)main_t._time.min,(int)main_t._time.sec);
		#endif
		// RTC second
		main_t.oldseconds = main_t._time.sec;

		main_Delay(200);

		// RTC Acquisition
		hw_rtc_UpdateDateAndTime();
		calendar_GetDateAndTime(&main_t._time);
		#ifdef  _MAIN_PRINT_
		 printf("\r\nRTC %02d:%02d:%02d ",(int)main_t._time.hour,(int)main_t._time.min,(int)main_t._time.sec);
		#endif
		// RTC second
		main_t.seconds = main_t._time.sec;

		// RTC
		if(main_t.seconds == main_t.oldseconds){
			 // RTC Initialization
			 hw_rtc_RTC_Init();
			 #ifdef  _MAIN_PRINT_
			  printf("\n\rRTC INITIALIZATION");
			 #endif
			 // Reset BackUp Register 0
			 BKP_WriteBackupRegister(BKP_DR1,0xA5A5);
			}



		// Restore Pulse Accumulator 0
		tmpu.s[0] = BKP_ReadBackupRegister(BKP_DR3);
		tmpu.s[1] = BKP_ReadBackupRegister(BKP_DR4);
		#ifdef  _MAIN_PRINT_
		 printf("\n\r_%d,%d,",(int)tmpu.s[1],(int)tmpu.s[0]);
		#endif
		i = tmpu.s[1]*256+tmpu.s[0];
//		hw_extint_AccumPreset(0,(int32_t)tmpu.l);
//		i = tmpu.l;
		hw_extint_AccumPreset(0,i);

		// Restore Pulse Accumulator 1
		tmpu.s[0] = BKP_ReadBackupRegister(BKP_DR5);
		tmpu.s[1] = BKP_ReadBackupRegister(BKP_DR6);
		#ifdef  _MAIN_PRINT_
		 printf("_%d,%d,",(int)tmpu.s[1],(int)tmpu.s[0]);
		#endif
		//hw_extint_AccumPreset(1,(int32_t)tmpu.l);
		i = tmpu.s[1]*256+tmpu.s[0];
		hw_extint_AccumPreset(1,i);

		// Restore Pulse Accumulator 2
		tmpu.s[0] = BKP_ReadBackupRegister(BKP_DR7);
		tmpu.s[1] = BKP_ReadBackupRegister(BKP_DR8);
		#ifdef  _MAIN_PRINT_
		 printf("_%d,%d,",(int)tmpu.s[1],(int)tmpu.s[0]);
		#endif
		//hw_extint_AccumPreset(2,(int32_t)tmpu.l);
		i = tmpu.s[1]*256+tmpu.s[0];
		hw_extint_AccumPreset(2,i);

		// Restore Pulse Accumulator 3
		tmpu.s[0] = BKP_ReadBackupRegister(BKP_DR9);
		tmpu.s[1] = BKP_ReadBackupRegister(BKP_DR10);
		#ifdef  _MAIN_PRINT_
		 printf("_%d,%d,",(int)tmpu.s[1],(int)tmpu.s[0]);
		#endif
		//hw_extint_AccumPreset(2,(int32_t)tmpu.l);
		i = tmpu.s[1]*256+tmpu.s[0];
		hw_extint_AccumPreset(3,i);

		#ifdef  _MAIN_PRINT_
		 printf("\n\rRESTORE PULSE ACCUMULATORS");
		#endif

		// Enable Pulse Input Interrupt is always ON
		hw_extint_EXTI0_Config();
		hw_extint_EXTI1_Config();
		hw_extint_EXTI4_Config();
		hw_extint_EXTI9_5_Config();
		#ifdef  _MAIN_PRINT_
		 printf("\n\rPULSE INPUTS ENABLED");
		#endif

		// Enable Analog Inputs
		hw_adc_ADCWithDmaConfig();
		#ifdef  _MAIN_PRINT_
		 printf("\n\rANALOG INPUTS ENABLED");
		#endif

		//hw_dac_Configuration();
		//#ifdef  _MAIN_PRINT_
		// printf("\n\rANALOG OUTPUTS ENABLED");
		//#endif

		// Digital Inputs
		hw_di_Config();
		#ifdef  _MAIN_PRINT_
		 printf("\n\rDIGITAL INPUTS ENABLED");
		#endif

		// Digital Outputs
		hw_do_Config();
		#ifdef  _MAIN_PRINT_
		 printf("\n\rDIGITAL OUTPUTS ENABLED");
		#endif


		// ModBus Slave Over UART2
		// mdbsslv_ModbusOverUART2Init();

		// ModBus Slave Over USART3
		// mdbsslv_ModbusOverUART3Init();

		// ModBus Slave Over UART4
		// mdbsslv_ModbusOverUART4Init();

		#ifdef  _MAIN_PRINT_
		 printf("\n\rMODBUS ENABLED");
		#endif

		// consola init
		// ascii_CommandDecoderInit();
		console_MenuMachineInit();
		#ifdef  _MAIN_PRINT_ // initialized
		 printf("\n\rCONSOLE INITIALIZED");
		#endif

		// Internal WatchDog
		hw_io_WatchDogUpdate();

		// Check WatchDog Counter to test configuration
		tmpu.s[0] = BKP_ReadBackupRegister(BKP_DR2);
		#ifdef  _MAIN_PRINT_
		 printf("\n\rCONFIGURATION WATCHDOG - %d",tmpu.s[0]);
		#endif

		// i reset counter
		if(tmpu.s[0]>5){
			// Manufacturer
			// dbasetable_SetManufacturerConfig();
			// dbasetable_Upload();
			// config_SaveModbusConfiguration();
			// Manufacturer Set
			// gprs_LoadManufacturerConfiguration();
			// Save Configuration
			// config_SaveGprsConfiguration();
			// Configuration Control Bytes
			config_SaveConfigurationControlBytes();
			#ifdef  _MAIN_PRINT_
			 printf("\n\rMANUFACTURER CONFIG RESTORED");
			#endif
		 }


		// Configuration Control Bytes
		// First Time or Hardware Error it should be FALSE
		if(config_RestoreConfigurationControlBytes()==FALSE){
			#ifdef  _MAIN_PRINT_
			 printf("\n\rEEPROM MEMORY - FIRST TIME ACCESS");
			#endif

			// Dosage Manufacturer
			dosage_ManufacturerConfiguration();
			// Level Manufacturer
		    level_pd_ManufacturerConfiguration();
		    // analog inputs Manufacturer
		    analog_ManufacturerCfgValues();

		    // Save
		    config_SaveDosageConfiguration();
		    config_SaveLevel();
		    config_SaveAnalogConfig();

			// Configuration Control Bytes
			config_SaveConfigurationControlBytes();
			}else{
			#ifdef  _MAIN_PRINT_
			 printf("\n\rEEPROM MEMORY - CONFIGURATION ALREADY SAVED");
			#endif
			}

		/*
		// Is SD Memory Card ON
		if(IsSDCardPresent()==TRUE){
			#ifdef  _MAIN_PRINT_
			 printf("\n\rSD MEMORY PRESENT - RESTORE NEW GPRS CONFIGURATION");
			#endif
			// Restore Configuration from SD Memory
			sdcfg_RestoreConfig();
			#ifdef  _MAIN_PRINT_
			 printf("SAVE CONFIG");
			#endif
			// Save Configuration to EE Memory
			config_SaveGprsConfiguration();
			}else{
			#ifdef  _MAIN_PRINT_
			 printf("\n\rSD MEMORY NOT PRESENT");
			#endif
			}
		*/

		#ifdef  _MAIN_PRINT_
		 printf("\n\rEEPROM MEMORY CONFIGURATION");
		#endif

		 analog_ManufacturerCfgValues();

		// Restore GPRS Configuration
		// config_RestoreGprsConfiguration();
		// gprs_ShowConfiguration();
		// Restore ModBus Configuration
		// config_RestoreModbusConfiguration();
		// dbasetable_Download();

		// dbasetable_ShowConfig();

		hw_io_WatchDogConfig();
		#ifdef  _MAIN_PRINT_
		 printf("\n\rWATCHDOG TIMER ENABLED");
		#endif


		// Infinite loop
		while(1){
/*
			// Ha ocurrido un nueva milesima de segundo
			main_t.tenth = hw_tim_GetTenthCounter();
			if(main_t.tenth != main_t.old_tenth){
				main_t.old_tenth = main_t.tenth;
				main_t.tenth_counter++;
			  	}
			if(main_t.tenth_counter > 10){
				main_t.tenth_counter = 0;
				hw_tim_IncSecondsCounter();
				}

			// Loop
			main_t.loop++;
			if(main_t.loop>500){
				// Internal WatchDog
				hw_io_WatchDogUpdate();
				main_t.loop=0;
				}

			// update RTC
			hw_rtc_UpdateDateAndTime();

			// Digital Inputs Update
			hw_di_Update();

			// Pulse Inputs
			hw_extint_AccumUpdate();
			hw_extint_FrequencyUpdate();

			// High Speed Counters
			hispeed_FlowVolumeUpdate();

			// Analog Inputs Update
			analog_AnalogInputsRawUpdate();

			// Analog
			for (i=0;i<5;i++){
				// Pressure Mean Value
				analog_InterquatileMeanValue(i);
				// Engineering Units
				analog_EngineeringUnits(i);
				// Adjusted Value
				analog_AdjustValue(i);
				}

	        // console
			// analog_ManufacturerCfgValues();
			console_MenuMachine();
*/
/*
			// ModBus RTU slave over UART2
			// mdbsslv_ModbusOverUART2();
			// ModBus RTU slave over UART3
			// mdbsslv_ModbusOverUART3();
			// ModBus RTU slave over UART4
			// mdbsslv_ModbusOverUART4();

			// LTE Machine
			// lte_Machine();

			// Level
			// level_Machine();

			// GPS
			// gps_NmeaEngine();

*/
			void dosage_Machine(void);
			dosage_Machine();
/*
			satellite_Machine();

			// Digital Outputs Update
			hw_do_Update();

			// Configuration WatchDog
			main_ConfigurationWatchDog();
*/
			}

}


void
main_ConfigurationWatchDog(void)
{
uint32_t tmp;

	tmp = BKP_ReadBackupRegister(BKP_DR2);
	if(tmp!=0){
		BKP_WriteBackupRegister(BKP_DR2,0);
		}
}


/**
  * @brief  Mensaje De Bienvenida
  * @param  None
  * @retval None
  */
void 
main_WelcomeMessage(void)
{
 #ifdef  _MAIN_PRINT_
   printf("\n\n\rISIngSA(c) - 2024");
   printf("\n\rHard CPG100-4044X_r1");
   printf("\n\rFirm Pecom Satellite Rev6.9");
   printf("\n\r2024/06/10 - 13:19");
   //mon_PrintNow();
   //mon_WaitForPrinter();
 #endif
}


#ifdef  USE_FULL_ASSERT
/*******************************************************************************
* Function Name  : assert_failed
* Description    : Reports the name of the source file and the source line number
*                  where the assert_param error has occurred.
* Input          : - file: pointer to the source file name
*                  - line: assert_param error line source number
* Output         : None
* Return         : None
*******************************************************************************/
void assert_failed(u8* file, u32 line)
{ 
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif



#if __GNUC__
#else
__value_in_regs 
#endif
struct R0_R3 {unsigned heap_base, stack_base, heap_limit, stack_limit;} 
    __user_initial_stackheap(unsigned int R0, unsigned int SP, unsigned int R2, unsigned int SL)
{
    struct R0_R3 config;

    config.heap_base =  256;
    config.stack_base = 256;

/*
To place heap_base directly above the ZI area, use:
    extern unsigned int Image$$ZI$$Limit;
    config.heap_base = (unsigned int)&Image$$ZI$$Limit;
(or &Image$$region_name$$ZI$$Limit for scatterloaded images)

To specify the limits for the heap & stack, use e.g:
    config.heap_limit = SL;
    config.stack_limit = SL;
*/

    return config;
}


void
main_Delay(uint32_t delay)
{
	// Hundredth Counter
	main_t.hundredth = hw_tim_GetHundredthCounter();
	// update old counter
	main_t.old_hundredth   = main_t.hundredth;
	// reset RTC delay hundredth counter
	main_t.rtc_counter = 0;

	while(main_t.rtc_counter < delay){
		// reset delta time
		main_t.delta_hundredth = 0;
		// Hundred Counter
		main_t.hundredth = hw_tim_GetHundredthCounter();
		// new hundredth
		if(main_t.hundredth > main_t.old_hundredth){
			main_t.delta_hundredth = main_t.hundredth - main_t.old_hundredth;
			}
		// new hundredth
		if(main_t.old_hundredth > main_t.hundredth){
			main_t.delta_hundredth = (0x80000000 + main_t.hundredth) - main_t.old_hundredth;
			}
		// update old counter
		main_t.old_hundredth   = main_t.hundredth;
		// increment end of transmission timeout
		main_t.rtc_counter += main_t.delta_hundredth;
		}
}



/******************* (C) COPYRIGHT 2008 ISI SA ***** END OF FILE ****/
