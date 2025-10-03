/******************** (C) COPYRIGHT 2012 Isingsa *******************************
* File Name          : configuration.c
* Author             : FRiq
* Version            : Rev 1.0
* Date               : 04/12/2012
* Description        : Configuration Functions
*******************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "non_volatil.h"
// #include "dbase.h"
#include "i2c_ee.h"
// #include "crc.h"

#include "dosage.h"
#include "analog.h"
#include "level.h"


/* Private typedef -----------------------------------------------------------*/

union  reg_u
	{
	uint32_t l;
	uint16_t s[2];
	char     c[4];
	float    f;
	};

typedef struct {
	union reg_u reg[64];
	}config_TypeDef;

/* Private define ------------------------------------------------------------*/

#define _CONFIGURATION_PRINT_

#define _INDEX_CONFIG_EEPROM_ADDRESS_  0
#define _RTU_CONFIG_EEPROM_ADDRESS_    4
#define _GPRS_CONFIG_EEPROM_ADDRESS_ 104

#define _ANALOG_CONFIG_EEPROM_ADDRESS_ 1024
#define _LEVEL_CONFIG_EEPROM_ADDRESS_  1300
#define _LEVEL_ZERO_EEPROM_ADDRESS_    1320
#define _LEVEL_PD_EEPROM_ADDRESS_      1322
#define _NEXT_EEPROM_ADDRESS_          1370

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

config_TypeDef config_t;

/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/

config_TypeDef *
config_GetStruct(void)
{
	return(&config_t);
}


void
config_ReplaceSpaceBarWithEndOfString(char * ptr)
{
uint32_t k;
char ch;

	//Check for 32 bytes
	for(k=0;k<32;k++){
		ch = *ptr;
		// Replace
		if(ch == 0x20){
			// Place end of string
			*ptr=0;
			}
		ptr++;
		}
}


// Write To Internal EEprom Memory
void
config_SaveGprsConfiguration(void)
{
// gprs_cfg_typeDef  * gprs_p;

	// EEprom Initialization
	// nonvolatil_EEInit();
	// Pointer to Gprs Configuration Structure
	// gprs_p = gprs_GetGprsCfgPtr();
	// Save to Configuration to EE Memory
	// nonvolatil_WriteBufferToEE((uint8_t*)gprs_p,32,160);

}


void
config_RestoreGprsConfiguration(void)
{
// gprs_cfg_typeDef  * gprs_p;

	// EEprom Initialization
	// nonvolatil_EEInit();
	// Pointer to Gprs Structure
	// gprs_p = gprs_GetGprsCfgPtr();
	// Save to Configuration to EE Memory
	// nonvolatil_ReadBufferFromEE((uint8_t*)gprs_p,32,160);

}



/*
// Write To Internal EEprom Memory
void
config_SaveModbusConfiguration(void)
{
uint32_t i;
uint16_t crc;
uint16_t dB;
uint8_t  sv_buffer[256];
uint8_t  * ptr;


	// EEprom Initialization
	nonvolatil_EEInit();

    // Lectura de la tabla de Modbus
    // de los primeros 100 registros
    ptr = sv_buffer;
    for(i=0;i<100;i++){
        dB = GetdBaseInt(ZONA_V,i);
        *ptr++ = (uint8_t)((dB & 0xFF00) >> 8);
        *ptr++ = (uint8_t) dB;
        }
    // se calcula CRC de los datos a salvar
    crc = CRCf(sv_buffer,200);

    // Se guarda crc en el buffer
    sv_buffer[200] = (uint8_t)((crc & 0xFF00) >> 8);
    sv_buffer[201] = (uint8_t) crc;

    //WriteToEE
    i2cee_BufferWrite(sv_buffer,200,202);


    // Lectura de la tabla de Modbus
    // de los segundos 100 registros
    ptr = sv_buffer;
    for(i=100;i<200;i++){
        dB = GetdBaseInt(ZONA_V,i);
        *ptr++ = (uint8_t)((dB & 0xFF00) >> 8);
        *ptr++ = (uint8_t) dB;
        }
    // se calcula CRC de los datos a salvar
    crc = CRCf(sv_buffer,200);

    // Se guarda crc en el buffer
    sv_buffer[200] = (uint8_t)((crc & 0xFF00) >> 8);
    sv_buffer[201] = (uint8_t) crc;

    //WriteToEE
    i2cee_BufferWrite(sv_buffer,402,202);


    // Lectura de la tabla de Modbus
    // de los terceros 100 registros
    ptr = sv_buffer;
    for(i=200;i<300;i++){
        dB = GetdBaseInt(ZONA_V,i);
        *ptr++ = (uint8_t)((dB & 0xFF00) >> 8);
        *ptr++ = (uint8_t) dB;
        }
    // se calcula CRC de los datos a salvar
    crc = CRCf(sv_buffer,200);

    // Se guarda crc en el buffer
    sv_buffer[200] = (uint8_t)((crc & 0xFF00) >> 8);
    sv_buffer[201] = (uint8_t) crc;

    //WriteToEE
    i2cee_BufferWrite(sv_buffer,604,202);


    // Lectura de la tabla de Modbus
    // de los cuartos 100 registros
    ptr = sv_buffer;
    for(i=300;i<400;i++){
        dB = GetdBaseInt(ZONA_V,i);
        *ptr++ = (uint8_t)((dB & 0xFF00) >> 8);
        *ptr++ = (uint8_t) dB;
        }
    // se calcula CRC de los datos a salvar
    crc = CRCf(sv_buffer,200);

    // Se guarda crc en el buffer
    sv_buffer[200] = (uint8_t)((crc & 0xFF00) >> 8);
    sv_buffer[201] = (uint8_t) crc;

    //WriteToEE
    i2cee_BufferWrite(sv_buffer,806,202);


    // Lectura de la tabla de Modbus
    // de los quintos 100 registros
    ptr = sv_buffer;
    for(i=400;i<500;i++){
        dB = GetdBaseInt(ZONA_V,i);
        *ptr++ = (uint8_t)((dB & 0xFF00) >> 8);
        *ptr++ = (uint8_t) dB;
        }
    // se calcula CRC de los datos a salvar
    crc = CRCf(sv_buffer,200);

    // Se guarda crc en el buffer
    sv_buffer[200] = (uint8_t)((crc & 0xFF00) >> 8);
    sv_buffer[201] = (uint8_t) crc;

    //WriteToEE
    i2cee_BufferWrite(sv_buffer,1008,202);


}

*/



/*******************************************************************************
* Function Name  : From_SPIFlash_to_dB
* Description    : Deja la configuracion en la Base de Datos
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/

/*

void
config_FromMemoryTodB(uint8_t * ptr, uint32_t address)
{
uint32_t i;
uint16_t value;

	for(i=address;i<(address+100);i++){
		value   = (u16) *ptr++;
		value  &= 0x00FF;
		value <<= 8;
		value  &= 0xFF00;
		value  |= (u16) *ptr++;
		SetdBaseInt(ZONA_V,i,value);
    	}

}

*/

/*******************************************************************************
* Function Name  : Get_Nonvolatil_Config
* Description    : Restaura la configuracion en memoria no-volatil
* Input          : None
* Output         : None
* Return         : u8 el banco desde cual se leyo
*******************************************************************************/

/*
boolean
config_RestoreModbusConfiguration(void)
{
uint16_t tmp_crc,crc;
uint8_t  rstr_buffer[256];


	// EEprom Initialization
	nonvolatil_EEInit();

	// Primeros 100 Registros
	//ReadFromEE
	i2cee_BufferRead(rstr_buffer, 200, 202);

	// Extraccion del CRC recibido
	tmp_crc   = (uint16_t) rstr_buffer[200];
	tmp_crc  &= 0x00FF;
	tmp_crc <<= 8;
	tmp_crc  &= 0xFF00;
	tmp_crc  |= (uint16_t) rstr_buffer[201];

	// se calcula CRC de los 200 bytes de datos leidos
	crc = CRCf(rstr_buffer,200);

	// si son iguales se toma configuracion desde Sector 0 Page 0
	if(tmp_crc == crc){
	   config_FromMemoryTodB(rstr_buffer,0);
	  }else{
	   // restore failure
	   return(FALSE);
	  }

	// Segundos 100 Regitros
	//ReadFromEE
	i2cee_BufferRead(rstr_buffer, 402, 202);

	// Extraccion del CRC recibido
	tmp_crc   = (uint16_t) rstr_buffer[200];
	tmp_crc  &= 0x00FF;
	tmp_crc <<= 8;
	tmp_crc  &= 0xFF00;
	tmp_crc  |= (uint16_t) rstr_buffer[201];

	// se calcula CRC de los 200 bytes de datos leidos
	crc = CRCf(rstr_buffer,200);

	// si son iguales se toma configuracion desde Sector 0 Page 0
	if(tmp_crc == crc){
	   config_FromMemoryTodB(rstr_buffer,100);
	  }else{
	   // restore failure
	   return(FALSE);
	  }

	// Terceros 100 Regitros
	//ReadFromEE
	i2cee_BufferRead(rstr_buffer, 604, 202);

	// Extraccion del CRC recibido
	tmp_crc   = (uint16_t) rstr_buffer[200];
	tmp_crc  &= 0x00FF;
	tmp_crc <<= 8;
	tmp_crc  &= 0xFF00;
	tmp_crc  |= (uint16_t) rstr_buffer[201];

	// se calcula CRC de los 200 bytes de datos leidos
	crc = CRCf(rstr_buffer,200);

	// si son iguales se toma configuracion desde Sector 0 Page 0
	if(tmp_crc == crc){
	   config_FromMemoryTodB(rstr_buffer,200);
	  }else{
	   // restore failure
	   return(FALSE);
	  }

	// Cuartos 100 Regitros
	//ReadFromEE
	i2cee_BufferRead(rstr_buffer, 806, 202);

	// Extraccion del CRC recibido
	tmp_crc   = (uint16_t) rstr_buffer[200];
	tmp_crc  &= 0x00FF;
	tmp_crc <<= 8;
	tmp_crc  &= 0xFF00;
	tmp_crc  |= (uint16_t) rstr_buffer[201];

	// se calcula CRC de los 200 bytes de datos leidos
	crc = CRCf(rstr_buffer,200);

	// si son iguales se toma configuracion desde Sector 0 Page 0
	if(tmp_crc == crc){
	   config_FromMemoryTodB(rstr_buffer,300);
	  }else{
	   // restore failure
	   return(FALSE);
	  }

	// Quintos 100 Regitros
	//ReadFromEE
	i2cee_BufferRead(rstr_buffer, 1008, 202);

	// Extraccion del CRC recibido
	tmp_crc   = (uint16_t) rstr_buffer[200];
	tmp_crc  &= 0x00FF;
	tmp_crc <<= 8;
	tmp_crc  &= 0xFF00;
	tmp_crc  |= (uint16_t) rstr_buffer[201];

	// se calcula CRC de los 200 bytes de datos leidos
	crc = CRCf(rstr_buffer,200);

	// si son iguales se toma configuracion desde Sector 0 Page 0
	if(tmp_crc == crc){
	   config_FromMemoryTodB(rstr_buffer,400);
	  }else{
	   // restore failure
	   return(FALSE);
	  }

   // restore success
   return(TRUE);

}
*/

boolean
config_RestoreConfigurationControlBytes(void)
{
uint32_t i;
uint8_t  control_bytes[32];
boolean  flag;

	nonvolatil_EEInit();

	// Read from I2C EEPROM
	// nonvolatil_ReadPageFromEE((uint8_t*)pointer_to_return_data,EE_address);
	nonvolatil_ReadBufferFromEE((uint8_t*)control_bytes,0,32);

	#ifdef _CONFIGURATION_PRINT_
	  printf("\n\rCONFIGURATION CONTROL BYTES\n\r");
	#endif

	flag = FALSE;
	for(i=0;i<32;i++){
		#ifdef _CONFIGURATION_PRINT_
		  printf("%02X ",control_bytes[i]);
		#endif
		if(control_bytes[i]==0xA5){
			flag = TRUE;
			}
		}
	// Any byte == 0xA5
	return(flag);

}


// Write To Internal EEprom Memory
void
config_SaveConfigurationControlBytes(void)
{
uint32_t i;
uint8_t control_bytes[32];


	nonvolatil_EEInit();

	#ifdef _CONFIGURATION_PRINT_
	  printf("\n\rSAVE CONFIGURATION CONTROL BYTES\n\r");
	#endif
	for(i=0;i<32;i++){
		control_bytes[i]=0xA5;
		}

	// Save to SPI Flash Memory
	// nonvolatil_WritePageToEE((uint8_t*)pointer_to_read_from,EE_address,qtty);
	nonvolatil_WriteBufferToEE((uint8_t*)control_bytes,0,32);

}





// Write To Internal EEprom Memory
void
config_SaveDosageConfiguration(void)
{
dosage_config_typeDef * cfg_p;

	// EEprom Initialization
	nonvolatil_EEInit();
	// Pointer to Configuration Structure
	cfg_p = dosage_GetCfgPointer();
	// Save to Configuration to EE Memory
	nonvolatil_WriteBufferToEE((uint8_t*)cfg_p,_LEVEL_CONFIG_EEPROM_ADDRESS_,18);

}


void
config_RestoreDosageConfiguration(void)
{
dosage_config_typeDef * cfg_p;

	// EEprom Initialization
	nonvolatil_EEInit();
	// Pointer to Configuration Structure
	cfg_p = dosage_GetCfgPointer();
	// Save to Configuration to EE Memory
	nonvolatil_ReadBufferFromEE((uint8_t*)cfg_p,_LEVEL_CONFIG_EEPROM_ADDRESS_,18);

}



// Write To Internal EEprom Memory
void
config_SaveLevel(void)
{
int16_t zero;
level_pd_typeDef * lvl_pd_p;

	// EEprom Initialization
	nonvolatil_EEInit();
	// level zero
	zero = level_GetLevelZero();
	// Save to Configuration to EE Memory
	nonvolatil_WriteBufferToEE((uint8_t*)&zero,_LEVEL_ZERO_EEPROM_ADDRESS_,2);

	lvl_pd_p = level_pd_GetLevelPtr();
	// Save to Configuration to EE Memory
	nonvolatil_WriteBufferToEE((uint8_t*)lvl_pd_p,_LEVEL_PD_EEPROM_ADDRESS_,48);

}


void
config_RestoreLevel(void)
{
int16_t zero;
level_pd_typeDef * lvl_pd_p;

	// EEprom Initialization
	nonvolatil_EEInit();
	// Restore Configuration from EE Memory
	nonvolatil_ReadBufferFromEE((uint8_t*)&zero,_LEVEL_ZERO_EEPROM_ADDRESS_,2);
	// Restore offset
    level_SetLevelZero(zero);

	lvl_pd_p = level_pd_GetLevelPtr();
	// Restore Configuration from EE Memory
	nonvolatil_ReadBufferFromEE((uint8_t*)lvl_pd_p,_LEVEL_PD_EEPROM_ADDRESS_,48);

}




// Write To Internal EEprom Memory
void
config_SaveAnalogConfig(void)
{
AI_cfg_TypeDef * analog_cfg_p;


	// save values
	analog_SaveCfgValues();

	// EEprom Initialization
	nonvolatil_EEInit();
	// analog config pointer
	analog_cfg_p = analog_GetCfgPointer(0);
	// Save to Configuration to EE Memory
	nonvolatil_WriteBufferToEE((uint8_t*)analog_cfg_p,_ANALOG_CONFIG_EEPROM_ADDRESS_,80);

}


void
config_RestoreAnalogConfig(void)
{
AI_cfg_TypeDef * analog_cfg_p;

	// EEprom Initialization
	nonvolatil_EEInit();
	// analog config pointer
	analog_cfg_p = analog_GetCfgPointer(0);
	// Save to Configuration to EE Memory
	nonvolatil_ReadBufferFromEE((uint8_t*)analog_cfg_p,_ANALOG_CONFIG_EEPROM_ADDRESS_,80);

	// restore values
	analog_RestoreCfgValues();


}

