/******************** (C) COPYRIGHT 2008 STMicroelectronics ********************
* File Name          : Non_volatil.h
* Author             : FRiq
* Version            : V1.0
* Date               : 24/12/2008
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

/* Private function prototypes -----------------------------------------------*/

void nonvolatil_EEInit(void);

boolean nonvolatil_ReadBufferFromEE(unsigned char * ptr, uint32_t address, uint32_t length);
boolean nonvolatil_WriteBufferToEE(unsigned char * ptr, uint32_t address, uint32_t length);



/*******************************************************************************
* Function Name  : non_WriteNonVolatilSectorPage
* Description    : Escribe un sector de memoria no volatil
* Input          : src puntero char a datos de origen
* Input          : add direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean nonvolatil_WriteSectorPage(uint32_t sector, uint32_t page,unsigned char * ptr);
boolean nonvolatil_WriteMultiplePages(uint32_t sector, uint32_t page,uint32_t size,unsigned char * ptr);

/*******************************************************************************
* Function Name  : non_ReadNonVolatilSectorPage
* Description    : Lee  una pagina de la memoria NonVolatil
* Input          : dst  puntero char a datos de origen
* Input          : page direccion del sector a escribir
* Output         : None
* Return         : bool bandera de exito
*******************************************************************************/
boolean nonvolatil_ReadSectorPage(uint32_t sector, uint32_t page, unsigned char * ptr);
boolean nonvolatil_ReadMultiplePages(uint32_t sector, uint32_t page,uint32_t size, unsigned char * ptr);


   void nonvolatil_SectorErase(uint32_t sector);
boolean nonvolatil_ProgramBuffer(unsigned char * ptr, uint32_t address, uint32_t size);
boolean nonvolatil_ReadBuffer(unsigned char * ptr, uint32_t address, uint32_t size);
   void nonvolatil_PageErase(uint32_t page);
   void nonvolatil_BulkErase(void);


