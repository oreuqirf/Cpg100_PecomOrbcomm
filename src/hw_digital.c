/******************** (C) COPYRIGHT 2008 STMicroelectronics ********************
* File Name          : Digital.c
* Author             : FRiq
* Version            : V0.0.2
* Date               : 18/09/2009
* Description        : Main program body
********************************************************************************
* THE PRESENT FIRMWARE WHICH IS FOR GUIDANCE ONLY AIMS AT PROVIDING CUSTOMERS
* WITH CODING INFORMATION REGARDING THEIR PRODUCTS IN ORDER FOR THEM TO SAVE TIME.
* AS A RESULT, STMICROELECTRONICS SHALL NOT BE HELD LIABLE FOR ANY DIRECT,
* INDIRECT OR CONSEQUENTIAL DAMAGES WITH RESPECT TO ANY CLAIMS ARISING FROM THE
* CONTENT OF SUCH FIRMWARE AND/OR THE USE MADE BY CUSTOMERS OF THE CODING
* INFORMATION CONTAINED HEREIN IN CONNECTION WITH THEIR PRODUCTS.
********************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/
uint8_t dB_DO;
uint8_t dB_DI;

/* Private function prototypes -----------------------------------------------*/

/* Private functions ---------------------------------------------------------*/



void
hw_di_Config(void)
{
GPIO_InitTypeDef GPIO_InitStructure;


	// Configure DI0 Lines as input floating
	GPIO_InitStructure.GPIO_Pin = DIGITAL_INPUT_0_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(DIGITAL_INPUT_0_GPIO_PORT, &GPIO_InitStructure);
	// Configure DI1 Lines as input floating
	GPIO_InitStructure.GPIO_Pin = DIGITAL_INPUT_1_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(DIGITAL_INPUT_1_GPIO_PORT, &GPIO_InitStructure);
	// Configure DI2 Lines as input floating
	GPIO_InitStructure.GPIO_Pin = DIGITAL_INPUT_2_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(DIGITAL_INPUT_2_GPIO_PORT, &GPIO_InitStructure);
	// Configure DI3 Lines as input floating
	GPIO_InitStructure.GPIO_Pin = DIGITAL_INPUT_3_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(DIGITAL_INPUT_3_GPIO_PORT, &GPIO_InitStructure);

	// Clock Configuration
	RCC_APB2PeriphClockCmd(DIGITAL_INPUT_0_GPIO_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(DIGITAL_INPUT_2_GPIO_CLK, ENABLE);

}


/*******************************************************************************
* Function Name  : UpdateDigitalInputs
* Description    : Actualiza los valores fisicos en la base de datos
* Input          : None
* Output         : none
* Return         : none
********************************************************************************/
void 
hw_di_Update(void)
{
uint8_t tmp;

   dB_DI = 0;

   // DI3
   tmp = GPIO_ReadInputDataBit(DIGITAL_INPUT_3_GPIO_PORT,DIGITAL_INPUT_3_PIN);
   tmp &= 0x01;
   dB_DI |= tmp;
   dB_DI <<= 1;
   // DI2
   tmp = GPIO_ReadInputDataBit(DIGITAL_INPUT_2_GPIO_PORT,DIGITAL_INPUT_2_PIN);
   tmp &= 0x01;
   dB_DI |= tmp;
   dB_DI <<= 1;
   // DI1
   tmp = GPIO_ReadInputDataBit(DIGITAL_INPUT_1_GPIO_PORT,DIGITAL_INPUT_1_PIN);
   tmp &= 0x01;
   dB_DI |= tmp;
   dB_DI <<= 1;
   // DI0
   tmp = GPIO_ReadInputDataBit(DIGITAL_INPUT_0_GPIO_PORT,DIGITAL_INPUT_0_PIN);
   tmp &= 0x01;
   dB_DI |= tmp;
   // Complement 3033X
   // Do not Complement 4044X
   // dB_DI = ~(dB_DI);
   // Only 4 hardware inputs
   dB_DI &= 15;

}

/*******************************************************************************
* Function Name  : ReadDigitalInputs
* Description    : Main program
* Input          : None
* Output         : valor en byte
* Return         : valor
********************************************************************************/
uint16_t
hw_di_GetDIs(void)
{
uint16_t tmp16;

	// 4 entradas fisicas
	tmp16  = dB_DI;
	tmp16 &= 15;
	return(tmp16);
}


/*******************************************************************************
* Function Name  : ReadDigitalInput
* Description    : Main program
* Input          : channel [0..7]
* Output         : none
* Return         : valor DI [0/1] en byte
********************************************************************************/
uint8_t
hw_di_GetDI(uint8_t channel)
{
uint32_t di;

    // 8 entradas fisicas
    di   = dB_DI;
    // en la mitad baja
    di  &= 15;

    channel &= 3;
    di >>= channel;    
    di &= 0x00000001;
    return((uint8_t)di);
}


/*******************************************************************************
* Function Name  : WriteDigitalOutputs
* Description    : Escritura de las salidas digitales
* Input          : valor en byte
* Output         : None
* Return         : None
*******************************************************************************/
void
hw_do_Write(uint8_t valor)
{
   dB_DO = valor; 
}


/*******************************************************************************
* Function Name  : DO_GetDOs
* Description    : Devuelve el valor de 8 salidas digitales
* Input          : none
* Output         : none
* Return         : valor de 8 DO[7..0] en byte
*******************************************************************************/
uint8_t
hw_do_GetDOs(void)
{
    return(dB_DO);
}


/*******************************************************************************
* Function Name  : ReadDigitalOutput
* Description    : Main program
* Input          : channel [0..7]
* Output         : none
* Return         : valor DO [0/1] en byte
*******************************************************************************/
uint8_t
hw_do_GetDO(uint8_t channel)
{
uint8_t tmp;

    channel &= 3;
    tmp = dB_DO;
    tmp >>= channel;
    tmp &= 0x01;
    return(tmp);
}


/*******************************************************************************
* Function Name  : SetDigitalOutput
* Description    : Main program
* Input          : channel [0..7]
* Input          : value   [0..1]
* Output         : none
* Return         : none
*******************************************************************************/
void
hw_do_SetDO(uint8_t channel,uint8_t value)
{
uint8_t tmp;

    channel &= 3;
    value   &= 1;
    tmp = 1;
    tmp <<= channel;

    if(value){
    /* set bit */
        dB_DO |= tmp;
    }else{
    /* reset bit */
        tmp = ~(tmp);
        dB_DO &= tmp;
    }
    
}


void
hw_do_Update(void)
{
uint8_t tmp;

   // DO0
   tmp = dB_DO;
   tmp = ~(tmp);
   tmp &= 0x01;
   GPIO_WriteBit(DIGITAL_OUTPUT_0_GPIO_PORT,DIGITAL_OUTPUT_0_PIN,(BitAction)tmp);
   // DO1
   tmp = dB_DO;
   tmp >>= 1;
   tmp = ~(tmp);
   tmp &= 0x01;
   GPIO_WriteBit(DIGITAL_OUTPUT_1_GPIO_PORT,DIGITAL_OUTPUT_1_PIN,(BitAction)tmp);
   // DO2
   tmp = dB_DO;
   tmp >>= 2;
   tmp = ~(tmp);
   tmp &= 0x01;
   GPIO_WriteBit(DIGITAL_OUTPUT_2_GPIO_PORT,DIGITAL_OUTPUT_2_PIN,(BitAction)tmp);
   // DO3
   tmp = dB_DO;
   tmp >>= 3;
   tmp = ~(tmp);
   tmp &= 0x01;
   GPIO_WriteBit(DIGITAL_OUTPUT_3_GPIO_PORT,DIGITAL_OUTPUT_3_PIN,(BitAction)tmp);
}


/*******************************************************************************
* Function Name  : DO_Init
* Description    : Se ponen todas las salidas digitales en cero
*                  Se utiliza en la inicializacion para evitar el disparo de 
*                  las salidas digitales en la inicializacion 
* Input          : none
* Input          : none
* Output         : none
* Return         : none
*******************************************************************************/
void
hw_do_Config(void)
{
GPIO_InitTypeDef GPIO_InitStructure;

	// Pin Configuration
	GPIO_InitStructure.GPIO_Pin = DIGITAL_OUTPUT_0_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_Init(DIGITAL_OUTPUT_0_GPIO_PORT, &GPIO_InitStructure);

	GPIO_InitStructure.GPIO_Pin = DIGITAL_OUTPUT_1_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_Init(DIGITAL_OUTPUT_1_GPIO_PORT, &GPIO_InitStructure);

	// Pin Configuration
	GPIO_InitStructure.GPIO_Pin = DIGITAL_OUTPUT_2_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_Init(DIGITAL_OUTPUT_2_GPIO_PORT, &GPIO_InitStructure);

	// Pin Configuration
	GPIO_InitStructure.GPIO_Pin = DIGITAL_OUTPUT_3_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	GPIO_Init(DIGITAL_OUTPUT_3_GPIO_PORT, &GPIO_InitStructure);

	// Clock Configuration
	RCC_APB2PeriphClockCmd(DIGITAL_OUTPUT_0_GPIO_CLK, ENABLE);

	// Initial State
    GPIO_SetBits(DIGITAL_OUTPUT_3_GPIO_PORT, DIGITAL_OUTPUT_3_PIN);
    GPIO_SetBits(DIGITAL_OUTPUT_2_GPIO_PORT, DIGITAL_OUTPUT_2_PIN);
    GPIO_SetBits(DIGITAL_OUTPUT_1_GPIO_PORT, DIGITAL_OUTPUT_1_PIN);
    GPIO_SetBits(DIGITAL_OUTPUT_0_GPIO_PORT, DIGITAL_OUTPUT_0_PIN);
}


void
hw_di_PrintValues(void)
{
uint32_t i;

	printf("\r\nDigital  ");
	for(i=0;i<4;i++){
		printf("DI%d-",(int)i);
		}
	printf("\r\nDigital  ");
	for(i=0;i<4;i++){
		printf("  %d-",(int)hw_di_GetDI(i));
		}
}

/******************* (C) COPYRIGHT 2008 ISI SA *****END OF FILE*******************/
