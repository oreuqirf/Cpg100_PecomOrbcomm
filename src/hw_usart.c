/**
  ******************************************************************************
  * @file    hw_usart.c
  * @author  FRiq
  * @version Rev2.0
  * @date    2018/02/15
  * @brief   USART Configuration functions
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_pinmap.h"

// #include "commport.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

/* Private typedef -----------------------------------------------------------*/
typedef enum
{
  COM1 = 0,
  COM2 = 1,
  COM3 = 2,
  COM4 = 3
}COM_TypeDef;

typedef enum
{
  LED1 = 0,
  LED2 = 1,
}LED_TypeDef;

/* Private define ------------------------------------------------------------*/

#define WAITING      0
#define PTTON        1
#define SENDINGBYTES 2
#define PTTOFF       3

/* Private macro -------------------------------------------------------------*/

/* Private constants----------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

typedef struct {
	unsigned char buffer[256];
	uint32_t wrptr;
	uint32_t rdptr;
	boolean  emptly;
	boolean  timeout;
}com_buffer_TypeDef;

com_buffer_TypeDef Rx1,Tx2,Tx4;

typedef struct {
	unsigned char buffer[256];
	uint32_t hundredth[256];
	uint32_t old_hundredth[256];
	uint32_t wrptr;
	uint32_t rdptr;
	boolean  emptly;
	boolean  timeout;
}timeout_com_buffer_TypeDef;

timeout_com_buffer_TypeDef Rx2,Rx3,Rx4;


typedef struct {
	unsigned char buffer[2048];
	uint32_t wrptr;
	uint32_t rdptr;
	boolean  emptly;
}bigger_com_buffer_TypeDef;

bigger_com_buffer_TypeDef Tx1,Tx3;


struct PTT_st{
    uint32_t state;
    uint32_t hundredth;
    uint32_t oldhundredth;
     int32_t timer;
     int32_t warmup;
     int32_t warmdown;
     int32_t sending;
	//void (*PtrPttOnFunction)(void);
	//void (*PtrPttOffFunction)(void);
	//void (*PtrTxIntEnableFunction)(void);
    //bool (*PtrTxBusyFunction)(void);
	//bool (*PtrTxEmptlyFunction)(void);
    }ptt[4];


/* Private functions prototypes ----------------------------------------------*/

/** @defgroup RIEGO REMOTO REV1.0 Led Exported_Functions
  *
  */

uint32_t hw_tim_GetThousandthCounter(void);

/* Private functions ---------------------------------------------------------*/


void
hw_usart_WriteByteToUART1(uint8_t txbyte)
{
//com_buffer_TypeDef * combuffer_p;

   // se obtiene puntero al buffer
   //if(_COM == COM1){combuffer_p = &Tx1;}
   // se obtiene puntero al buffer
   //if(_COM == COM2){combuffer_p = &Tx2;}
   // se escribe el buffer
   Tx1.buffer[Tx1.wrptr] = txbyte;
   // nueva posicion del puntero de escritura
   Tx1.wrptr++;
   // no mas de 256 bytes en el buffer
   Tx1.wrptr &= (uint32_t)2047;
   // Bandera de buffer vacio en falso
   Tx1.emptly = FALSE;
}

void
hw_usart_WriteBytetoCOM2(COM_TypeDef _COM, uint8_t * txbyte)
{
//com_buffer_TypeDef * combuffer_p;

   // se obtiene puntero al buffer
   //if(_COM == COM1){combuffer_p = &Tx1;}
   // se obtiene puntero al buffer
   //if(_COM == COM2){combuffer_p = &Tx2;}
   // se escribe el buffer
   Tx2.buffer[Tx2.wrptr] = *txbyte;
   // nueva posicion del puntero de escritura
   Tx2.wrptr++;
   // no mas de 2048 bytes en el buffer
   // Tx2.wrptr &= (uint32_t)2047;
   Tx2.wrptr &= (uint32_t)255;
   // Bandera de buffer vacio en falso
   Tx2.emptly = FALSE;
}



/**
  * @name          : hw_usart_ReadBytefromCOM
  * @brief         : receive data byte from uart
  * 				 in any  data ret = success
  * 				 if none data ret = emptly
  * @param         : COM port , pointer to char
  * @retval        : None
  */
/*
boolean
hw_usart_ReadBytefromCOM(COM_TypeDef _COM, uint8_t * rxbyte)
{
com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	if(_COM==COM1){combuffer_p = &Rx1;}
	// se obtiene puntero al buffer
	if(_COM==COM2){combuffer_p = &Rx2;}
	// puntero de lectura != al puntero del escritura
	if(combuffer_p->rdptr != combuffer_p->wrptr){
		// se recibio nuevo byte
		* rxbyte = combuffer_p->buffer[combuffer_p->rdptr];
		// proxima lectura del buffer
		combuffer_p->rdptr++;
		// no mas de 256 bytes
		combuffer_p->rdptr &= 255;
		// success
		return TRUE;
		}else{
		// no hay diferencia de punteros
		// no exite byte recibido
		return FALSE;
		}
}
*/

boolean
hw_usart_ReadByteFromUART1(COM_TypeDef _COM, uint8_t * rxbyte)
{
//com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	//if(_COM==COM1){combuffer_p = &Rx1;}
	// se obtiene puntero al buffer
	//if(_COM==COM2){combuffer_p = &Rx2;}
	// puntero de lectura != al puntero del escritura
	if(Rx1.rdptr != Rx1.wrptr){
		// se recibio nuevo byte
		*rxbyte = Rx1.buffer[Rx1.rdptr];
		// proxima lectura del buffer
		Rx1.rdptr++;
		// no mas de 256 bytes
		Rx1.rdptr &= (uint32_t)255;
		// success
		return TRUE;
		}else{
		// no hay diferencia de punteros
		// no exite byte recibido
		return FALSE;
		}
}

boolean
hw_usart_ReadBytefromCOM2(COM_TypeDef _COM, uint8_t * rxbyte)
{
//com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	//if(_COM==COM1){combuffer_p = &Rx1;}
	// se obtiene puntero al buffer
	//if(_COM==COM2){combuffer_p = &Rx2;}
	// puntero de lectura != al puntero del escritura
	if(Rx2.rdptr != Rx2.wrptr){
		// se recibio nuevo byte
		*rxbyte = Rx2.buffer[Rx2.rdptr];
		// proxima lectura del buffer
		Rx2.rdptr++;
		// no mas de 256 bytes
		Rx2.rdptr &= (uint32_t)255;
		// success
		return TRUE;
		}else{
		// no hay diferencia de punteros
		// no exite byte recibido
		return FALSE;
		}
}


/**
  * @name          : hw_usart_IsCOMTxBufferBusy
  * @brief         : sirve para determinar si se han enviado todos los bytes que
  * 				 se guardaron en el buffer con anterioridad
  * @param         : COM port
  * @retval        : TRUE  busy
  * 				 FALSE emptly
  */
/*
boolean
hw_usart_IsCOMTxBufferBusy(COM_TypeDef _COM)
{
com_buffer_TypeDef * combuffer_p;
// bigger_com_buffer_TypeDef * combuffer_b;

	// se obtiene puntero al buffer
	if(_COM==COM1){
		combuffer_p = &Tx1;
		if(combuffer_p->wrptr != combuffer_p->rdptr){
		  return(TRUE);
		}else{
		  return(FALSE);
		}
	}
	// se obtiene puntero al buffer
	if(_COM==COM2){
		combuffer_p = &Tx2;
		if(combuffer_p->wrptr != combuffer_p->rdptr){
		  return(TRUE);
		}else{
		  return(FALSE);
		}
	}
	return(FALSE);
}
*/

/**
  * @name          : hw_usart_IsCOMRxBufferBusy
  * @brief         : sirve para determinar si se ha recibido algun byte
  * @param         : COM port
  * @retval        : TRUE  busy
  * 				 FALSE emptly
  */
/*
boolean
hw_usart_IsCOMRxBufferBusy(COM_TypeDef _COM)
{
com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	if(_COM==COM1){combuffer_p = &Rx1;}
	// se obtiene puntero al buffer
	if(_COM==COM2){combuffer_p = &Rx2;}

	if(combuffer_p->wrptr != combuffer_p->rdptr){
	  return(TRUE);
	}else{
	  return(FALSE);
	}
}
*/


void
hw_usart_StartCom1Now(void)
{
	// Habilita Interrupcion
	USART_ITConfig(USART1, USART_IT_TC, ENABLE);
}

void
hw_usart_StartCom2Now(void)
{
	// Habilita Interrupcion
	USART_ITConfig(USART2, USART_IT_TC, ENABLE);
}


/**
  * @name          : hw_usart_WaitForCOM
  * @brief         : Espera a transmitir todos los caracteres por el puerto
  * @param         : COM port
  * @retval        : none
  */
/*
void
hw_usart_WaitForCom(COM_TypeDef _COM)
{
com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	if(_COM==COM1){combuffer_p = &Tx1;}
	// se obtiene puntero al buffer
	if(_COM==COM2){combuffer_p = &Tx2;}

	// si los punteros ya estan iguales entonces fin
	if(combuffer_p->wrptr == combuffer_p->rdptr){
		return;
		}

	// si se igualan puntero termino transmision
	while(combuffer_p->wrptr != combuffer_p->rdptr){}

}
*/
void
hw_usart_WaitForCom1(void)
{
//com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	//if(_COM==COM1){combuffer_p = &Tx1;}
	// se obtiene puntero al buffer
	//if(_COM==COM2){combuffer_p = &Tx2;}

	// si se igualan puntero termino transmision
	while(Tx1.wrptr != Tx1.rdptr){
		// Internal WatchDog
		hw_io_WatchDogUpdate();
		}
}

void
hw_usart_WaitForCom2(COM_TypeDef _COM)
{
//com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	//if(_COM==COM1){combuffer_p = &Tx1;}
	// se obtiene puntero al buffer
	//if(_COM==COM2){combuffer_p = &Tx2;}

	// si se igualan puntero termino transmision
	while(Tx2.wrptr != Tx2.rdptr){}
}



/*
boolean
hw_usart_WaitForCom(COM_TypeDef _COM)
{
com_buffer_TypeDef * combuffer_p;

	// se obtiene puntero al buffer
	if(_COM==COM1){combuffer_p = &Tx1;}
	// se obtiene puntero al buffer
	if(_COM==COM2){combuffer_p = &Tx2;}

	// si los punteros ya estan iguales entonces fin
	if(Tx1.wrptr == Tx1.rdptr){
		return FALSE;
		}else{
		return TRUE;
		}

}
*/


void
hw_usart_COM4Init(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
USART_InitTypeDef USART_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	/*------------------------ Alternate Function Clock ------------------------*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	// Enable GPIO clock
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	// Enable UART4 clock
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);

	// Configure UART4 Rx and TX as input floating
	GPIO_InitStructure.GPIO_Pin = GPIO_Tx4Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIO_UART4, &GPIO_InitStructure);

	// Configure UART4 Rx and TX as input floating
	GPIO_InitStructure.GPIO_Pin = GPIO_Rx4Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIO_UART4, &GPIO_InitStructure);

	// Configure RTS4 as output push-pull
	GPIO_InitStructure.GPIO_Pin = GPIO_RTS4Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIO_UART4, &GPIO_InitStructure);

    // Peripheral Reset
	USART_DeInit(UART4);

	USART_InitStructure.USART_BaudRate = 9600;
	// USART_InitStructure.USART_BaudRate = 38400;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

	/* USART configuration */
	USART_Init(UART4, &USART_InitStructure);

	// Inicializacion del buffer de transmision
	Tx4.rdptr = 0;
	Tx4.wrptr = 0;
	Tx4.emptly = TRUE;
	// Inicializacion del buffer de recepcion
	Rx4.rdptr = 0;
	Rx4.wrptr = 0;
	Rx4.emptly = TRUE;

	// Configure two bits for preemption priority
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	/* Enable USART4 */
	USART_Cmd(UART4, ENABLE);

	// Enable UART4 Receive and Transmit interrupts
	USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);
	USART_ITConfig(UART4, USART_IT_TXE, DISABLE);
	USART_ITConfig(UART4, USART_IT_TC, DISABLE);

	//USART_SendData(USART2, '?');
	//while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);

}

void
hw_usart_USART4Disable(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	/* Enable USART3 clock */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, DISABLE);

	// Configure USART3 Rx and TX as input floating
	GPIO_InitStructure.GPIO_Pin = GPIO_Tx4Pin | GPIO_Rx4Pin | GPIO_RTS4Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIO_UART4, &GPIO_InitStructure);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// Disable UART4
	USART_Cmd(UART4, DISABLE);

	// Enable UART4 Receive and Transmit interrupts
	USART_ITConfig(UART4, USART_IT_RXNE, DISABLE);
	USART_ITConfig(UART4, USART_IT_TXE, DISABLE);
	USART_ITConfig(UART4, USART_IT_TC, DISABLE);

}

void
hw_usart_USART4BufferFlush(void)
{
	// Inicializacion del buffer de recepcion
	Rx4.rdptr = 0;
	Rx4.wrptr = 0;
	Rx4.emptly = TRUE;
}



///////////////////////////////////////////////////////////////////////////////////


void
hw_usart_COM3Init(uint32_t baudrate)
{
GPIO_InitTypeDef GPIO_InitStructure;
USART_InitTypeDef USART_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	/*------------------------ Alternate Function Clock ------------------------*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	// Enable GPIO clock
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);
	// Enable USART3 clock
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

	// Configure USART3 Rx and TX as input floating
	GPIO_InitStructure.GPIO_Pin = GPIO_Tx3Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIO_USART3, &GPIO_InitStructure);

	// Configure USART3 Rx and TX as input floating
	GPIO_InitStructure.GPIO_Pin = GPIO_Rx3Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIO_USART3, &GPIO_InitStructure);

	// Configure RTS3 as output push-pull
	GPIO_InitStructure.GPIO_Pin = GPIO_RTS3Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIO_USART3_E, &GPIO_InitStructure);

    // Peripheral Reset
	USART_DeInit(USART3);

	//USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_BaudRate = baudrate;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

	/* USART configuration */
	USART_Init(USART3, &USART_InitStructure);

	// Inicializacion del buffer de transmision
	Tx3.rdptr = 0;
	Tx3.wrptr = 0;
	Tx3.emptly = TRUE;
	// Inicializacion del buffer de recepcion
	Rx3.rdptr = 0;
	Rx3.wrptr = 0;
	Rx3.emptly = TRUE;

	// Configure two bits for preemption priority
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	/* Enable USART3 */
	USART_Cmd(USART3, ENABLE);

	// Enable USART3 Receive and Transmit interrupts
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);
	USART_ITConfig(USART3, USART_IT_TXE, DISABLE);
	USART_ITConfig(USART3, USART_IT_TC, DISABLE);

}

void
hw_usart_USART3Disable(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	/* Enable USART3 clock */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, DISABLE);

	// Configure USART3 Rx and TX as input floating
	GPIO_InitStructure.GPIO_Pin = GPIO_Tx3Pin | GPIO_Rx3Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIO_USART3, &GPIO_InitStructure);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// Disable USART3
	USART_Cmd(USART3, DISABLE);

	// Enable USART3 Receive and Transmit interrupts
	USART_ITConfig(USART3, USART_IT_RXNE, DISABLE);
	USART_ITConfig(USART3, USART_IT_TXE, DISABLE);
	USART_ITConfig(USART3, USART_IT_TC, DISABLE);

}



void
hw_usart_COM2Init(uint32_t baudrate)
{
GPIO_InitTypeDef GPIO_InitStructure;
USART_InitTypeDef USART_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	/*------------------------ Alternate Function Clock ------------------------*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	/* Enable GPIO clock */
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
	/* Enable USART2 clock */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

	// Remap USART2
	GPIO_PinRemapConfig(GPIO_Remap_USART2, ENABLE);

	// Configure USART2 Rx as input floating
	GPIO_InitStructure.GPIO_Pin = GPIO_Rx2Pin;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIO_USART2, &GPIO_InitStructure);

	// Configure USART2 Tx as alternate function push-pull
	GPIO_InitStructure.GPIO_Pin = GPIO_Tx2Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_Init(GPIO_USART2, &GPIO_InitStructure);

    // Peripheral Reset
	USART_DeInit(USART2);

	USART_InitStructure.USART_BaudRate = baudrate;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

	/* USART configuration */
	USART_Init(USART2, &USART_InitStructure);

	// Inicializacion del buffer de transmision
	Tx2.rdptr = 0;
	Tx2.wrptr = 0;
	Tx2.emptly = TRUE;
	// Inicializacion del buffer de recepcion
	Rx2.rdptr = 0;
	Rx2.wrptr = 0;
	Rx2.emptly = TRUE;

	// Configure two bits for preemption priority
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	/* Enable USART */
	USART_Cmd(USART2, ENABLE);

	// Enable USART1 Receive and Transmit interrupts
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
	USART_ITConfig(USART2, USART_IT_TXE, DISABLE);
	USART_ITConfig(USART2, USART_IT_TC, DISABLE);

	//USART_SendData(USART2, '?');
	//while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);

}


void
hw_usart_USART2Disable(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	/* Enable USART2 clock */
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, DISABLE);

	/* Configure USART Rx & Tx as alternate function */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOD, &GPIO_InitStructure);

	// Configure two bits for preemption priority
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// Disable USART */
	USART_Cmd(USART2, DISABLE);

	// Disable USART1 Receive and Transmit interrupts
	USART_ITConfig(USART2, USART_IT_RXNE, DISABLE);
	USART_ITConfig(USART2, USART_IT_TXE, DISABLE);
	USART_ITConfig(USART2, USART_IT_TC, DISABLE);

	//USART_SendData(USART2, '?');
	//while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);

}



void
hw_usart_COM1Init(USART_InitTypeDef* USART_InitStruct)
{
USART_InitTypeDef USART_InitStructure;
GPIO_InitTypeDef GPIO_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	/*------------------------ Alternate Function Clock ------------------------*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
  	// Enable GPIOA and USART1 clock
  	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
  	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

  	/* Connect P9 to USART1_Tx
	 * Connect P10 to USART1_Rx
	 * Connect P11 to USART1_CTS
	 * Connect P12 to USART1_RTS
	 */

    // Configure USART1 Rx (PA.10) as input floating
    GPIO_InitStructure.GPIO_Pin = GPIO_Rx1Pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIO_USART1, &GPIO_InitStructure);

    // Configure USART1 Tx (PA.09) as alternate function push-pull
    GPIO_InitStructure.GPIO_Pin = GPIO_Tx1Pin;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIO_USART1, &GPIO_InitStructure);

    // Peripheral Reset
	USART_DeInit(USART1);

  	/***************************************************************************
  	USARTx configured as follow:
  	- BaudRate = 9600 baud
  	- Word Length = 8 Bits
  	- One Stop Bit
  	- No parity
  	- Hardware flow control enabled (RTS and CTS signals)
  	- Receive and transmit enabled
  	****************************************************************************/
	USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	//USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_RTS_CTS;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART1, &USART_InitStructure);

	// Inicializacion del buffer de transmision
	Tx1.rdptr = 0;
	Tx1.wrptr = 0;
	Tx1.emptly = TRUE;
	// Inicializacion del buffer de recepcion
	Rx1.rdptr = 0;
	Rx1.wrptr = 0;
	Rx1.emptly = TRUE;

	// Configure two bits for preemption priority
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	// Enable USART1
	USART_Cmd(USART1, ENABLE);

	// Enable USART1 Receive and Transmit interrupts
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	USART_ITConfig(USART1, USART_IT_TXE, DISABLE);
	USART_ITConfig(USART1, USART_IT_TC, DISABLE);

}


void
hw_usart_USART1Disable(void)
{
GPIO_InitTypeDef GPIO_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

  	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, DISABLE);

  	/* Configure USART Tx and Rx as alternate function push-pull */
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12;
  	GPIO_Init(GPIOA, &GPIO_InitStructure);

	// Configure two bits for preemption priority
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	// Enable the USARTx Interrupt
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);

	// Disble USART1
	USART_Cmd(USART1, DISABLE);

	// Disable USART1 Receive and Transmit interrupts
	USART_ITConfig(USART1, USART_IT_RXNE, DISABLE);
	USART_ITConfig(USART1, USART_IT_TXE, DISABLE);
	USART_ITConfig(USART1, USART_IT_TC, DISABLE);

}


boolean
hw_usart_IsTx1BufferBusy(void)
{
   if(Tx1.wrptr != Tx1.rdptr){
      return(TRUE);
   }else{
      return(FALSE);
   }
}

boolean
hw_usart_IsTx1BufferEmptly(void)
{
	return(Tx1.emptly);
}


////////////////////////////////////////////////////////////////////////////////

/*******************************************************************************
* Function Name  : Write_byte_to_UART2
* Description    : This function handles NMI exception.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void
hw_usart_WriteByteToUART2(uint8_t var)
{
	Tx2.buffer[Tx2.wrptr] = var;
	Tx2.wrptr++;
	// Tx2.emptly=FALSE;
	// Tx2.wrptr &= (uint32_t)2047;
	Tx2.wrptr &= (uint32_t)255;
}

uint8_t
hw_usart_ReadByteFromUART2(void)
{
uint8_t var;

   var = Rx2.buffer[Rx2.rdptr++];
   Rx2.rdptr &= (uint32_t)255;
   return var;
}

uint8_t
hw_usart_ReadHundredthFromUART2(uint32_t * hundredth, uint32_t * old_hundredth)
{
   *hundredth     = Rx2.hundredth[Rx2.rdptr];
   *old_hundredth = Rx2.old_hundredth[Rx2.rdptr];
   return(Rx2.buffer[Rx2.rdptr]);
}

boolean
hw_usart_IsTx2BufferBusy(void)
{
   if(Tx2.wrptr != Tx2.rdptr){
      return(TRUE);
   }else{
      return(FALSE);
   }
}

boolean
hw_usart_IsTx2BufferEmptly(void)
{
boolean flag;

	flag = Tx2.emptly;
	Tx2.emptly = FALSE;
	return(flag);
}

boolean
hw_usart_IsRx2BufferBusy(void)
{
   if(Rx2.wrptr != Rx2.rdptr){
      return(TRUE);
   }else{
      return(FALSE);
   }
}

void
hw_usart_StartCOM2Now(void)
{
	// Habilita Interrupcion
	USART_ITConfig(USART2, USART_IT_TC, ENABLE);
}


//////////////////////////////////////////////////////////////////////////

/*******************************************************************************
* Function Name  : Write_byte_to_UART3
* Description    : This function handles NMI exception.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/

void
hw_usart_StartCOM3Now(void)
{
	// Habilita Interrupcion
	USART_ITConfig(USART3, USART_IT_TC, ENABLE);
}


void
hw_usart_WriteByteToUART3(uint8_t var)
{
	Tx3.buffer[Tx3.wrptr] = var;
	Tx3.wrptr++;
	// Tx3.emptly = FALSE;
	Tx3.wrptr &=(uint32_t)2047;
	//Tx3.wrptr &=(uint32_t)255;
}

uint8_t
hw_usart_ReadByteFromUART3(void)
{
uint8_t var;

   var = Rx3.buffer[Rx3.rdptr++];
   Rx3.rdptr &= (uint32_t)255;
   return(var);
}

uint8_t
hw_usart_ReadHundredthFromUART3(uint32_t * hundredth, uint32_t * old_hundredth)
{
   *hundredth     = Rx3.hundredth[Rx3.rdptr];
   *old_hundredth = Rx3.old_hundredth[Rx3.rdptr];
   return(Rx3.buffer[Rx3.rdptr]);
}

boolean
hw_usart_IsTx3BufferBusy(void)
{
   if(Tx3.wrptr != Tx3.rdptr){
      return(TRUE);
   }else{
      return(FALSE);
   }
}

boolean
hw_usart_IsTx3BufferEmptly(void)
{
boolean flag;

	flag = Tx3.emptly;
	Tx3.emptly = FALSE;
	return(flag);
}

boolean
hw_usart_IsRx3BufferBusy(void)
{
   if(Rx3.wrptr != Rx3.rdptr){
      return(TRUE);
   }else{
      return(FALSE);
   }
}

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////


void
hw_usart_StartCOM4Now(void)
{
	// Habilita Interrupcion
	USART_ITConfig(UART4, USART_IT_TC, ENABLE);
}

/*******************************************************************************
* Function Name  : Write_byte_to_UART4
* Description    : This function handles NMI exception.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void
hw_usart_WriteByteToUART4(uint8_t var)
{
	Tx4.buffer[Tx4.wrptr] = var;
	Tx4.wrptr++;
	// Tx4.emptly = FALSE;
	// Tx4.wrptr &=(uint32_t)2047;
	Tx4.wrptr &=(uint32_t)255;
}

uint8_t
hw_usart_ReadByteFromUART4(void)
{
uint8_t var;

   var = Rx4.buffer[Rx4.rdptr++];
   Rx4.rdptr &= (uint32_t)255;
   return var;
}

uint8_t
hw_usart_ReadHundredthFromUART4(uint32_t * hundredth, uint32_t * old_hundredth)
{
   *hundredth     = Rx4.hundredth[Rx4.rdptr];
   *old_hundredth = Rx4.old_hundredth[Rx4.rdptr];
   return(Rx4.buffer[Rx4.rdptr]);
}

boolean
hw_usart_IsTx4BufferBusy(void)
{
   if(Tx4.wrptr != Tx4.rdptr){
      return(TRUE);
   }else{
      return(FALSE);
   }
}

boolean
hw_usart_IsTx4BufferEmptly(void)
{
boolean flag;

	flag = Tx4.emptly;
	Tx4.emptly = FALSE;
	return(flag);
}

boolean
hw_usart_IsRx4BufferBusy(void)
{
   if(Rx4.wrptr != Rx4.rdptr){
      return(TRUE);
   }else{
      return(FALSE);
   }
}

boolean
hw_usart_IsRx4Timeout(void)
{
   if(Rx4.timeout == TRUE){
	   Rx4.timeout = FALSE;
      return(TRUE);
   }else{
      return(FALSE);
   }
}


//////////////////////////////////////////////////////////////////////////



void
Uart1_ptt_config(void)
{
    ptt[0].warmup   = -3;
    ptt[0].warmdown = -3;
    ptt[0].sending  = -120;
}

void
PTT_Uart1_Machine_Reset(void)
{
    ptt[0].state = WAITING;
}

void
PTT_Uart1_Machine(void)
{
	// Hundredth of seconds
	ptt[0].hundredth = hw_tim_GetThousandthCounter();
	if(ptt[0].hundredth != ptt[0].oldhundredth){
		ptt[0].oldhundredth = ptt[0].hundredth;
		ptt[0].timer++;
		}

	switch (ptt[0].state){

      // Wait until new character
      case WAITING:
	     ptt[0].state = WAITING;
         // new character ?
         if(hw_usart_IsTx1BufferBusy()){
            ptt[0].timer = ptt[0].warmup;
            ptt[0].state = PTTON;
            }
         break;

      // Push to talk
      case PTTON:
         ptt[0].state = PTTON;
         // Warm Up timeout
         if(ptt[0].timer>0){
            // TXD Enable
            USART_ITConfig(USART1, USART_IT_TC, ENABLE);
            ptt[0].state = SENDINGBYTES;
            // sending watchdog no more than 1.2 seconds in this state
            ptt[0].timer = ptt[0].sending;
            }
         break;

      // TXD all characters
      case SENDINGBYTES:
         ptt[0].state = SENDINGBYTES;
         // Any character left ?
         if(hw_usart_IsTx1BufferEmptly()){
            ptt[0].timer = ptt[0].warmdown;
            ptt[0].state = PTTOFF;
            }
         // sending no more than 1.2 seconds
         if(ptt[0].timer>0){
             ptt[0].timer = ptt[0].warmdown;
             ptt[0].state = PTTOFF;
         	 }
         break;

      // Warm Down
      case PTTOFF:
         ptt[0].state = PTTOFF;
         // Start Again
         if(ptt[0].timer>0){
            ptt[0].state = WAITING;
            }
         break;

      // Reset Machine if error
      default:
         ptt[0].state = WAITING;
         break;
      }
}

//////////////////////////////////////////////////////////////////////////





//////////////////////////////////////////////////////////////////////////

void
Uart2_ptt_config(void)
{
    ptt[1].warmup   = -5;
    ptt[1].warmdown = -5;
    ptt[1].sending  = -120;
}

void
PTT_Uart2_Machine_Reset(void)
{
    ptt[1].state = WAITING;
}

void
PTT_Uart2_Machine(void)
{
	// Ha ocurrido un nueva milesima de segundo
	ptt[1].hundredth = hw_tim_GetThousandthCounter();
	if(ptt[1].hundredth != ptt[1].oldhundredth){
		ptt[1].oldhundredth = ptt[1].hundredth;
		ptt[1].timer++;
		}

	switch (ptt[1].state){

      // se espera hasta q haya un caracter para Tx en el Buffer
      case WAITING:
	     ptt[1].state = WAITING;
         // Se deshabilita PTT
         // GPIO_SetBits(GPIOD, GPIO_Pin_4);
         // algun byte para Tx ?
         if(hw_usart_IsTx2BufferBusy()){
            ptt[1].timer = ptt[1].warmup;
            ptt[1].state = PTTON;
            }
         break;

      // se activa PTT y se espera un tiempo
      case PTTON:
         ptt[1].state = PTTON;
         // Se Habilita PTT
         // GPIO_ResetBits(GPIOD, GPIO_Pin_4);
         if(ptt[1].timer>0){
            // Se habilita Transmision por Interrupcion
            //ptt->PtrTxIntEnableFunction();
            USART_ITConfig(USART2, USART_IT_TC, ENABLE);
            ptt[1].state = SENDINGBYTES;
            // sending watchdog no more than 1.2 seconds in this state
            ptt[1].timer = ptt[1].sending;
            }
         break;

      // se transmiten todos los caracteres del buffer
      case SENDINGBYTES:
         ptt[1].state = SENDINGBYTES;
         // Se Habilita PTT
         // GPIO_ResetBits(GPIOD, GPIO_Pin_4);
         // fin de la transmision ?
         if(hw_usart_IsTx2BufferEmptly()){
            ptt[1].timer = ptt[1].warmdown;
            ptt[1].state = PTTOFF;
            }
         // sending no more than 1.2 seconds
         if(ptt[1].timer>0){
             ptt[1].timer = ptt[1].warmdown;
             ptt[1].state = PTTOFF;
         	 }
         break;

      // se espera un tiempo antes de apagar PTT
      case PTTOFF:
         ptt[1].state = PTTOFF;
         // Se Habilita PTT
         // GPIO_ResetBits(GPIOD, GPIO_Pin_4);
         // se agoto warm down
         if(ptt[1].timer>0){
            ptt[1].state = WAITING;
            }
         break;

      // si hay algun error se resetea la maquina
      default:
         ptt[1].state = WAITING;
         break;
      }
}

//////////////////////////////////////////////////////////////////////////

void
Uart3_ptt_config(void)
{
    ptt[2].warmup   = -5;
    ptt[2].warmdown = -5;
    ptt[2].sending  = -120;
}


void
PTT_Uart3_Machine(void)
{
   // Ha ocurrido un nueva milesima de segundo
   ptt[2].hundredth = hw_tim_GetThousandthCounter();
   if(ptt[2].hundredth != ptt[2].oldhundredth){
      ptt[2].oldhundredth = ptt[2].hundredth;
      ptt[2].timer++;
      }

   switch (ptt[2].state){

      // se espera hasta q haya un caracter para Tx en el Buffer
      case WAITING:
	     ptt[2].state = WAITING;
         // Se deshabilita PTT
         // RS485 en modo Recepcion
         GPIO_WriteBit(GPIO_USART3_E, GPIO_RTS3Pin,(BitAction)Bit_RESET);
         // algun byte para Tx ?
         if(hw_usart_IsTx3BufferBusy()){
            ptt[2].timer = ptt[2].warmup;
            ptt[2].state = PTTON;
            }
         break;

      // se activa PTT y se espera un tiempo
      case PTTON:
         ptt[2].state = PTTON;
         // Se Habilita PTT
         // RS485 en modo Transmision
         GPIO_WriteBit(GPIO_USART3_E, GPIO_RTS3Pin,(BitAction)Bit_SET);
         if(ptt[2].timer>0){
            // Se habilita Transmision por Interrupcion
            //ptt->PtrTxIntEnableFunction();
            USART_ITConfig(USART3, USART_IT_TC, ENABLE);
            ptt[2].state = SENDINGBYTES;
            // sending watchdog
            ptt[2].timer = ptt[2].sending;
            }
         break;

      // se transmiten todos los caracteres del buffer
      case SENDINGBYTES:
         ptt[2].state = SENDINGBYTES;
         // Se Habilita PTT
         // RS485 en modo Transmision
         GPIO_WriteBit(GPIO_USART3_E, GPIO_RTS3Pin,(BitAction)Bit_SET);
         // fin de la transmision ?
         if(hw_usart_IsTx3BufferEmptly()){
            ptt[2].timer = ptt[2].warmdown;
            ptt[2].state = PTTOFF;
            }
         if(ptt[2].timer>0){
             ptt[2].timer = ptt[2].warmdown;
             ptt[2].state = PTTOFF;
         	 }
         break;

      // se espera un tiempo antes de apagar PTT
      case PTTOFF:
         ptt[2].state = PTTOFF;
         // Se Habilita PTT
         // RS485 en modo Transmision
         GPIO_WriteBit(GPIO_USART3_E, GPIO_RTS3Pin,(BitAction)Bit_SET);
         // se agoto warm down
         if(ptt[2].timer>0){
            ptt[2].state = WAITING;
            }
         break;

      // si hay algun error se resetea la maquina
      default:
         ptt[2].state = WAITING;
         break;
      }
}


//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////

void
Uart4_ptt_config(void)
{
    ptt[3].warmup   = 1;
    ptt[3].warmdown = 1;
    ptt[3].sending  = -120;
}


void
PTT_Uart4_Machine(void)
{
   // Ha ocurrido un nueva milesima de segundo
   ptt[3].hundredth = hw_tim_GetThousandthCounter();
   if(ptt[3].hundredth != ptt[3].oldhundredth){
      ptt[3].oldhundredth = ptt[3].hundredth;
      ptt[3].timer++;
      }

   switch (ptt[3].state){

      // se espera hasta q haya un caracter para Tx en el Buffer
      case WAITING:
	     ptt[3].state = WAITING;
         // Se deshabilita PTT

         // RS485 en modo Recepcion
         GPIO_WriteBit(GPIO_UART4, GPIO_RTS4Pin,(BitAction)Bit_RESET);

         // algun byte para Tx ?
         if(hw_usart_IsTx4BufferBusy()){
            ptt[3].timer = ptt[3].warmup;
            ptt[3].state = PTTON;
            }
         break;

      // se activa PTT y se espera un tiempo
      case PTTON:
         ptt[3].state = PTTON;
         // Se Habilita PTT
         // RS485 en modo Transmision
         GPIO_WriteBit(GPIO_UART4, GPIO_RTS4Pin,(BitAction)Bit_SET);
         if(ptt[3].timer>0){
            // Se habilita Transmision por Interrupcion
            //ptt->PtrTxIntEnableFunction();
            USART_ITConfig(UART4, USART_IT_TC, ENABLE);
            ptt[3].state = SENDINGBYTES;
            // sending watchdog
            ptt[3].timer = ptt[3].sending;
            }
         break;

      // se transmiten todos los caracteres del buffer
      case SENDINGBYTES:
         ptt[3].state = SENDINGBYTES;
         // Se Habilita PTT
         // RS485 en modo Transmision
         GPIO_WriteBit(GPIO_UART4, GPIO_RTS4Pin,(BitAction)Bit_SET);
         // fin de la transmision ?
         if(hw_usart_IsTx4BufferEmptly()){
            ptt[3].timer = ptt[3].warmdown;
            ptt[3].state = PTTOFF;
            }
         if(ptt[3].timer>0){
             ptt[3].timer = ptt[3].warmdown;
             ptt[3].state = PTTOFF;
         	 }
         break;

      // se espera un tiempo antes de apagar PTT
      case PTTOFF:
         ptt[3].state = PTTOFF;
         // Se Habilita PTT
         // RS485 en modo Transmision
         GPIO_WriteBit(GPIO_UART4, GPIO_RTS4Pin,(BitAction)Bit_SET);
         // se agoto warm down
         if(ptt[3].timer>0){
            ptt[3].state = WAITING;
            }
         break;

      // si hay algun error se resetea la maquina
      default:
         ptt[3].state = WAITING;
         break;
      }
}

/////////////////////////////////////////////////////////////////////////////

/*
void
hw_usart_CommSetting(uint32_t comm_id,commport_TypeDef * port)
{
GPIO_InitTypeDef GPIO_InitStructure;
USART_InitTypeDef USART_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;

	if(strcmp(port->baudrate,"NONE")==0){
		USART_InitStructure.USART_BaudRate = 9600;
		}
	if(strcmp(port->baudrate,"1200")==0){
		USART_InitStructure.USART_BaudRate = 1200;
		}
	if(strcmp(port->baudrate,"2400")==0){
		USART_InitStructure.USART_BaudRate = 2400;
		}
	if(strcmp(port->baudrate,"4800")==0){
		USART_InitStructure.USART_BaudRate = 4800;
		}
	if(strcmp(port->baudrate,"9600")==0){
		USART_InitStructure.USART_BaudRate = 9600;
		}
	if(strcmp(port->baudrate,"14400")==0){
		USART_InitStructure.USART_BaudRate = 14400;
		}
	if(strcmp(port->baudrate,"19200")==0){
		USART_InitStructure.USART_BaudRate = 19200;
		}
	if(strcmp(port->baudrate,"38400")==0){
		USART_InitStructure.USART_BaudRate = 38400;
		}
	if(strcmp(port->baudrate,"57600")==0){
		USART_InitStructure.USART_BaudRate = 57600;
		}
	if(strcmp(port->baudrate,"115200")==0){
		USART_InitStructure.USART_BaudRate = 115200;
		}

	if(strcmp(port->length,"NONE")==0){
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		}
	if(strcmp(port->length,"8")==0){
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		}
	if(strcmp(port->length,"7")==0){
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		}

	if(strcmp(port->parity,"NONE")==0){
		USART_InitStructure.USART_Parity = USART_Parity_No;
		}
	if(strcmp(port->parity,"EVEN")==0){
		USART_InitStructure.USART_Parity = USART_Parity_Even;
		}
	if(strcmp(port->parity,"ODD")==0){
		USART_InitStructure.USART_Parity = USART_Parity_Odd;
		}

	if(strcmp(port->stopbits,"NONE")==0){
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		}
	if(strcmp(port->stopbits,"1")==0){
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		}
	if(strcmp(port->stopbits,"2")==0){
		USART_InitStructure.USART_StopBits = USART_StopBits_2;
		}

	if(strcmp(port->flow,"NONE")==0){
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		}
	if(strcmp(port->flow,"HARD")==0){
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_RTS_CTS;
		}
	if(strcmp(port->flow,"SOFT")==0){
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
		}


	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;

	printf("\r\n COMM ID %d",(int)comm_id);


	// Comm2
	if(comm_id==1){

		//------------------------ Alternate Function Clock ------------------------
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
		// Enable GPIO clock
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
		// Enable USART2 clock
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

		// Remap USART2
		GPIO_PinRemapConfig(GPIO_Remap_USART2, ENABLE);

		// Configure USART2 Rx as input floating
		GPIO_InitStructure.GPIO_Pin = GPIO_Rx2Pin;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_Init(GPIO_USART2, &GPIO_InitStructure);

		// Configure USART2 Tx as alternate function push-pull
		GPIO_InitStructure.GPIO_Pin = GPIO_Tx2Pin;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_Init(GPIO_USART2, &GPIO_InitStructure);

		// Peripheral Reset
		USART_DeInit(USART2);

		// USART configuration
		USART_Init(USART2, &USART_InitStructure);

		// Inicializacion del buffer de transmision
		Tx2.rdptr = 0;
		Tx2.wrptr = 0;
		Tx2.emptly = TRUE;
		// Inicializacion del buffer de recepcion
		Rx2.rdptr = 0;
		Rx2.wrptr = 0;
		Rx2.emptly = TRUE;

		// Configure two bits for preemption priority
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

		// Enable the USARTx Interrupt
		NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);

		// Enable USART
		USART_Cmd(USART2, ENABLE);

		// Enable USART1 Receive and Transmit interrupts
		USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
		USART_ITConfig(USART2, USART_IT_TXE, DISABLE);
		USART_ITConfig(USART2, USART_IT_TC, DISABLE);

		//USART_SendData(USART2, '?');
		//while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
	}

	// Comm4
	if(comm_id==3){

		//------------------------ Alternate Function Clock ------------------------
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
		// Enable GPIO clock
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
		// Enable UART4 clock
		RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);

		// Configure UART4 Rx and TX as input floating
		GPIO_InitStructure.GPIO_Pin = GPIO_Tx4Pin;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_Init(GPIO_UART4, &GPIO_InitStructure);

		// Configure UART4 Rx and TX as input floating
		GPIO_InitStructure.GPIO_Pin = GPIO_Rx4Pin;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_Init(GPIO_UART4, &GPIO_InitStructure);

		// Configure RTS4 as output push-pull
		GPIO_InitStructure.GPIO_Pin = GPIO_RTS4Pin;
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
		GPIO_Init(GPIO_UART4, &GPIO_InitStructure);

		// Peripheral Reset
		USART_DeInit(UART4);

		// USART configuration
		USART_Init(UART4, &USART_InitStructure);

		// Inicializacion del buffer de transmision
		Tx4.rdptr = 0;
		Tx4.wrptr = 0;
		Tx4.emptly = TRUE;
		// Inicializacion del buffer de recepcion
		Rx4.rdptr = 0;
		Rx4.wrptr = 0;
		Rx4.emptly = TRUE;

		// Configure two bits for preemption priority
		NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

		// Enable the USARTx Interrupt
		NVIC_InitStructure.NVIC_IRQChannel = UART4_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);

		// Enable USART
		USART_Cmd(UART4, ENABLE);

		// Enable USART1 Receive and Transmit interrupts
		USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);
		USART_ITConfig(UART4, USART_IT_TXE, DISABLE);
		USART_ITConfig(UART4, USART_IT_TC, DISABLE);

		//USART_SendData(USART2, '?');
		//while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
	}


}


*/


/************************************ END OF FILE ****************************************/
