/******************** (C) COPYRIGHT 2008 STMicroelectronics ********************
* File Name          : Non_volatil.c
* Author             : FRiq
* Version            : V2.0
* Date               : 22/11/2009
* Description        : Funciones para el almacenamiento y lectura de la 
*                      configuracion de usuario en memoria no volatil.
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
#include "hw_config.h"
#include "i2c_ee.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/




/*******************************************************************************
* Function Name  : non_WriteNonVolatilSectorPage
* Description    : Escribe un sector de memoria no volatil
* Input          : src puntero char a datos de origen
* Input          : add direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_WriteBufferToEE(unsigned char * ptr, uint32_t address, uint32_t length)
{

	// I2C EEprom Initialization
	i2cee_Init();
	// hw_SpiConfiguration();

	main_Delay(10);

	// Buffer write
	i2cee_BufferWrite(ptr, address, length);
	// return
	return(TRUE);

}


/*******************************************************************************
* Function Name  : non_WriteNonVolatilSectorPage
* Description    : Escribe un sector de memoria no volatil
* Input          : src puntero char a datos de origen
* Input          : add direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_ReadBufferFromEE(unsigned char * ptr, uint32_t address, uint32_t length)
{

	// I2C EEprom Initialization
	i2cee_Init();
	// hw_SpiConfiguration();

	main_Delay(10);

	// Buffer read
	i2cee_BufferRead(ptr, address, length);
	// return
	return(TRUE);

}


void
nonvolatil_EEInit(void)
{
	// I2C EEprom Initialization
	i2cee_Init();
	// wait
	main_Delay(3);
}

/*******************************************************************************
* Function Name  : non_WriteNonVolatilSectorPage
* Description    : Escribe un sector de memoria no volatil
* Input          : src puntero char a datos de origen
* Input          : add direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_WritePageToEE(unsigned char * ptr, uint32_t address)
{
	// Page write (32 bytes)
	i2cee_PageWrite(ptr, address, 32);
	// return
	return(TRUE);
}


boolean
nonvolatil_ReadPageFromEE(unsigned char * ptr, uint32_t address)
{
	// Buffer read
	i2cee_BufferRead(ptr, address, 32);
	// return
	return(TRUE);
}


/*******************************************************************************
* Function Name  : non_WriteNonVolatilSectorPage
* Description    : Escribe un sector de memoria no volatil
* Input          : src puntero char a datos de origen
* Input          : add direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_ProgramPage(unsigned char * ptr, uint32_t page)
{
    // 1024 pages
    page &= 1023;
    page *= 256;

    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();

    // void SPI_FLASH_PageWrite(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite)
    SPI_FLASH_PageProgram((uint8_t*)ptr,page, 256);
    
    // Disable SPI_FLASH 
    SPI_FLASH_MEMDisable();

    return(TRUE);
}


/*******************************************************************************
* Function Name  : non_WriteNonVolatilSectorPage
* Description    : Escribe un sector de memoria no volatil
* Input          : src puntero char a datos de origen
* Input          : add direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_ProgramBuffer(unsigned char * ptr, uint32_t address, uint32_t size)
{
    // no more than 256 bytes
    size &= 255;

    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();

    // void SPI_FLASH_PageWrite(u8* pBuffer, u32 WriteAddr, u16 NumByteToWrite)
    SPI_FLASH_PageProgram((uint8_t*)ptr, address, size);

    // Disable SPI_FLASH
    SPI_FLASH_MEMDisable();

    return(TRUE);
}



/*******************************************************************************
* Function Name  : non_ReadNonVolatilSectorPage
* Description    : Lee  una pagina de la memoria NonVolatil
* Input          : dst  puntero char a datos de origen
* Input          : page direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_ReadPage(unsigned char * ptr, uint32_t page)
{

	// 1024 pages
	page &= 1023;
	page *= 256;

    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();

    // Read Sector 0 Page 0 
    SPI_FLASH_BufferRead((uint8_t*)ptr,page,256);

    // Disable SPI_FLASH 
    SPI_FLASH_MEMDisable();

    return(TRUE);
}


/*******************************************************************************
* Function Name  : non_ReadNonVolatilSectorPage
* Description    : Lee  una pagina de la memoria NonVolatil
* Input          : dst  puntero char a datos de origen
* Input          : page direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_ReadBuffer(unsigned char * ptr, uint32_t address, uint32_t size)
{
    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();

    // Read Sector 0 Page 0
    SPI_FLASH_BufferRead((uint8_t*)ptr,address,size);

    // Disable SPI_FLASH
    SPI_FLASH_MEMDisable();

    return(TRUE);
}



/*******************************************************************************
* Function Name  : non_WriteNonVolatilSectorPage
* Description    : Escribe un sector de memoria no volatil
* Input          : src puntero char a datos de origen
* Input          : add direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_WriteMultiplePages(uint32_t sector, uint32_t start_page,uint32_t size,unsigned char * ptr)
{
uint32_t secpag;
uint32_t i;

	// only two sectors
	sector &= 1;
	sector *= 65536;

	// pages of 256 bytes
	start_page &= 255;
	start_page *= 256;

	secpag = sector + start_page;

	// Enable SPI_FLASH
	SPI_FLASH_MEMEnable();

	for(i=0;i<size;i+=256){
		// Read Sector 0 Page 0
		SPI_FLASH_BufferWrite((uint8_t*)ptr,secpag,256);
		// next page
		secpag += 256;
		// next bytes to save
		ptr += 256;
		}

	// Disable SPI_FLASH
	SPI_FLASH_MEMDisable();

	return(TRUE);

}


/*******************************************************************************
* Function Name  : non_ReadNonVolatilSectorPage
* Description    : Lee  una pagina de la memoria NonVolatil
* Input          : dst  puntero char a datos de origen
* Input          : page direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean
nonvolatil_ReadMultiplePages(uint32_t sector, uint32_t page,uint32_t size, unsigned char * ptr)
{
uint32_t secpag;
uint32_t i;

	// only two sectors
	sector &= 1;
	sector *= 65536;

	// pages of 256 bytes
	page &= 255;
	page *= 256;

	secpag = sector + page;

    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();

	for(i=0;i<size;i+=256){
		// Read Sector 0 Page 0
		SPI_FLASH_BufferRead((uint8_t*)ptr,secpag,256);
		// next page
		secpag += 256;
		// next bytes to save
		ptr += 256;
		}

    // Disable SPI_FLASH
    SPI_FLASH_MEMDisable();

    return(TRUE);
}


void
nonvolatil_BulkErase(void)
{
    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();
    //void SPI_FLASH_SectorErase(u32 SectorAddr)
    SPI_FLASH_BulkErase();
    // Disable SPI_FLASH
    SPI_FLASH_MEMDisable();
}


void
nonvolatil_SectorErase(uint32_t sector)
{
	sector &= 1;
	sector *= 65536;

    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();
    //void SPI_FLASH_SectorErase(u32 SectorAddr)
    SPI_FLASH_SectorErase(sector);
    // Disable SPI_FLASH 
    SPI_FLASH_MEMDisable();
}

void
nonvolatil_PageErase(uint32_t page)
{

	page &= 1023;
	page *= 256;

    // Enable SPI_FLASH
    SPI_FLASH_MEMEnable();
    //void SPI_FLASH_SectorErase(u32 SectorAddr)
    SPI_FLASH_PageErase(page);
    // Disable SPI_FLASH
    SPI_FLASH_MEMDisable();
}



/******************* (C) COPYRIGHT 2008 ISI SA **** END OF FILE ***************/
