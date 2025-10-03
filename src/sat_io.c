/*
 * sat_io.c
 *
 *  Created on: 14 de oct. de 2022
 *      Author: friq
 */


/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

#include "gps.h"

/* Private define -------------------------------------------------------------*/


#undef  _SATIO_PRINT_
//#define  _SATIO_PRINT_


#define _SATELLITE_UART_ USART3

#define SATELLITE_WRITE_UART(x)         hw_usart_WriteByteToUART3((uint8_t)x)
#define SATELLITE_UART_IT_ENABLE()      hw_usart_StartCOM3Now()
#define SATELLITE_UART_RX_BUSY()        hw_usart_IsRx3BufferBusy()
#define SATELLITE_READ_UART()           hw_usart_ReadByteFromUART3()


/*
#define _SATELLITE_UART_ USART2

#define SATELLITE_WRITE_UART(x)         hw_usart_WriteByteToUART2((uint8_t)x)
#define SATELLITE_UART_IT_ENABLE()      hw_usart_StartCOM2Now()
#define SATELLITE_UART_RX_BUSY()        hw_usart_IsRx2BufferBusy()
#define SATELLITE_READ_UART()           hw_usart_ReadByteFromUART2()
*/


/* Private const --------------------------------------------------------------*/

const char satio_AT_Cmd[]               = "AT";
const char satio_Factory_Cmd[]          = "AT&F";
const char satio_Quiet_Cmd[]            = "ATQ0";
const char satio_Echo_Cmd[]             = "ATE1";
const char satio_Verbose_Cmd[]          = "ATV1";
const char satio_Model_Cmd[]            = "AT+GMM";
const char satio_SoftwareRevision_Cmd[] = "AT+GMR";
const char satio_SerialNumber_Cmd[]     = "AT+GSN";
const char satio_IndicatorStatus_Cmd[]  = "ATS89?";
const char satio_LowPower_Cmd[]         = "ATS50=3 S51=4"; // WakeUp 10 minutes
//const char satio_LowPower_Cmd[]         = "ATS50=3 S51=5"; // WakeUp 30 minutes

const char satio_UTC_Cmd[]              = "AT%UTC";
const char satio_Registration_Cmd[]     = "ATS90=3 S91=1 S92=1 S122?";
// const char satio_GPS_Cmd[]              = "AT%GPS=60,120,\"GGA\"";
const char satio_GPS_Cmd[]              = "AT%GPS=60,120,\"RMC\"";


const char satio_FromMobileList_Cmd[]   = "AT%MGRL";
const char satio_FromMobileState_Cmd[]  = "AT%MGRS";
const char satio_FromMobileDelete_Cmd[] = "AT%MGRD";
const char satio_FromMobileSend_Cmd[]   = "AT%MGRT";

const char satio_ToMobileNew_Cmd[]      = "AT%MGFN";
const char satio_ToMobileRetrieve_Cmd[] = "AT%MGFM";
const char satio_ToMobileGet_Cmd[]      = "AT%MGFG";

const char satio_SatelliteState_Cmd[]    = "AT%EVNT=3,1";
const char satio_RxMetricsLastMin_Cmd[]  = "ATS90=3 S91=17 S92=1 S100? S105?";
const char satio_RxMetricsLastHour_Cmd[] = "ATS90=3 S91=18 S92=1 S100? S105?";
const char satio_RxMetricsLastDay_Cmd[]  = "ATS90=3 S91=19 S92=1 S100? S105?";



/* Private typedef -------------------------------------------------------------*/


typedef struct {
	int32_t year;
	int32_t month;
	int32_t day;
	int32_t hour;
	int32_t min;
	int32_t sec;
}utc_t;


/* Private variables ----------------------------------------------------------*/

//#define SATIORXQTTY   2048
//#define SATIORXQTTY_1 2047
#define SATIORXQTTY   256
#define SATIORXQTTY_1 255

struct{
    char rxbuffer[SATIORXQTTY];
    uint32_t rxqtty;
    uint32_t timeout;
    uint32_t time;
    uint32_t oldtime;
    boolean  incomingflag;
    boolean  newline;
    boolean  receiving_flag;
    }satrx;


/* Private function prototypes -----------------------------------------------*/


/* Private functions ---------------------------------------------------------*/



/***********************************************************
  * @brief  Envia caracteres asciis al modulo simcom
  *         hasta detectar fin de string se agrega CR
  * @param  inptr  puntero a caracteres de entrada
  * @retval (bool) Success or Failure
  */
boolean
satio_SendCmd(char * inptr)
{
uint32_t q;
//uint32_t ch;

    // Se envia Comando
    q=256;
    do{
    	SATELLITE_WRITE_UART((uint8_t)*inptr++);
        q--;
    }while((q)&&(*inptr != 0));
    SATELLITE_WRITE_UART(0x0D);
    //Write_byte_to_UART2(0x0A);
    // enable Tx Interrupt
    SATELLITE_UART_IT_ENABLE();
    return(TRUE);
}



/******************************************************************************/
/******************************************************************************/



/******************************************************************************
  * @brief  Nueva linea recibida. caracter CR seguido de LF
  *
  * @param  none
  * @retval TRUE en caso de exito
  */
boolean
satio_IsNewLineReceived(void)
{
    if(satrx.newline==TRUE)
        {
            // simrx.newline=FALSE;
            return(TRUE);
        }else{
            return(FALSE);
        }
}

void
satio_ClearLineReceived(void)
{
	satrx.newline=FALSE;
}





/*******************************************************************
  * @brief  Inicializa el indice al buffer de recepcion
  * @param  none
  * @retval none
  */
void
satio_ReceiveAnswerInit(void)
{
uint32_t i;

    for(i=0;i<SATIORXQTTY;i++){
        satrx.rxbuffer[i]=0;
        }
    satrx.rxqtty = 0;
    satrx.newline = FALSE;
}


/******************************************************************************
  * @brief  Guarda en buffer los caracteres recibidos por el modulo simcom.
  *         Esta funcion se ejecuta en alto nivel (main.c)
  *
  * @param  * char -> puntero a char donde se deposita caracter recibido actual
  * @retval devuelve la cantidad de caracteres recibidos
  */
int32_t
satio_ReceiverMachine(void)
{
char ch;
//uint32_t i;

    // Is there new character in buffer
    while(SATELLITE_UART_RX_BUSY()){
        // Save Received character
        ch =(unsigned char)SATELLITE_READ_UART();
        // Carry Return OR Line Feed
        if((ch!=0x0D)&&(ch!=0x0A)){
        		// received character
                satrx.rxbuffer[satrx.rxqtty]=ch;
				// Flag
				satrx.newline=FALSE;
				//#ifdef _SATIO_PRINT_
				// printf("%c",ch);
				//#endif
            }else{
				//Replace CR LF with Space Character
				satrx.rxbuffer[satrx.rxqtty]=0x20;
				// Flag
				satrx.newline=TRUE;
				//rint
				// #ifdef _SATIO_PRINT_
				  // printf("\r\n<<RX=%s>>",satrx.rxbuffer);
				// #endif
            }
        // Increment index
        satrx.rxqtty++;
        // Avoid overflow
        satrx.rxqtty &= SATIORXQTTY_1;
    	//CR LF End of String
    	satrx.rxbuffer[satrx.rxqtty]=0;
        }
    // Return stored characters quantity
    return(satrx.rxqtty);
}




/******************************************************************************
  * @brief  Se vacia el buffer de recepcion
  *
  * @param  none
  * @retval none
  */
void
satio_RxBufferFlush(void)
{
//uint32_t timeout;

    // buffer con datos
    while(SATELLITE_UART_RX_BUSY()==TRUE){
        // lee byte recibido
    	SATELLITE_READ_UART();
        }
}


/********************************************************************
  * @brief  compara un string con otro
  * @param  puntero a string
  * @param  puntero a string
  * @retval exito o fracaso
  *******************************************************************/
boolean
satio_CheckString(char * s1, char * s2)
{
//uint32_t  i;
uint32_t  len;
char * s3;

    // longitud del string a comparar
    len = strlen(s2);
    // no hay comparacion
    if(len==0){
        return(FALSE);
        }
    // puntero a la comparacion
    s3 = strstr(s1,s2);
    //
    if(s3==0){
        #ifdef  _SATIO_PRINT_
          //xprintf("\r\nCk Err");
          //mon_PrintNow();
          //mon_WaitForPrinter();
        #endif
    	return(FALSE);
     }else{
        #ifdef  _SATIO_PRINT_
          printf("\r\nCheckString %s = ",s1);
          printf("%s",s3);
          //printf("\r\nCheckString %s = ",s1);
          //for(i=0;i<len;i++){
          // printf("%c",(int)*s3);
          // s3++;
          // }
        #endif
     }
    return(TRUE);
}



/******************************************************************
  * @brief:  Verifica si se ha recibido respuesta
  * @param:  char *     ->puntero a string con la comparacion
  * @retval: bool TRUE  answer  ok
  *               FALSE timeout
  */
boolean
satio_CheckForAnswer(char * check_strng)
{
boolean flag;
// char qtty;

    // Almacena cantidad de caracteres
    satio_ReceiverMachine();

    flag = satio_IsNewLineReceived();

    if(flag == TRUE){
		#ifdef _SATIO_PRINT_
		 printf("\r\n<<RX=%s>>",satrx.rxbuffer);
		#endif
		// se compara el string contra los caracteres recibidos
		flag = satio_CheckString(satrx.rxbuffer,check_strng);
	    return(flag);
    }else{
    	return(FALSE);
    }
}




/**************************************************************************
  * @brief:  Copia string recibido
  *
  * @param:  get_strng  ->puntero a ascii donde se deposita string recibido
  * @retval: bool TRUE FALSE
  */
boolean
satio_GetAnswer(char * get_strng)
{
    #ifdef _SATELLITE_DEBUG_XPRINT_
     printf("\r\nGet String %s",satrx.rxbuffer);
    #endif
    // se leen todos los caracteres recibidos
    strcpy(get_strng,satrx.rxbuffer);

    return(TRUE);
}




/**
  * @brief  AT Command Ready
  * @param
  * @retval
  */
boolean
satio_AT(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_AT_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_AT_Cmd);

	return(status);

}


/**
  * @brief  Factory Command
  * @param
  * @retval
  */
boolean
satio_Factory(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_Factory_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_Factory_Cmd);

	return(status);

}


/**
  * @brief  Quiet Command
  * @param
  * @retval
  */
boolean
satio_Quiet(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_Quiet_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_Quiet_Cmd);

	return(status);

}

/**
  * @brief  Echo Command
  * @param
  * @retval
  */
boolean
satio_Echo(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_Echo_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_Echo_Cmd);

	return(status);

}

/**
  * @brief  Verbose Command
  * @param
  * @retval
  */
boolean
satio_Verbose(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_Verbose_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_Verbose_Cmd);

	return(status);

}


/**
  * @brief  Verbose Command
  * @param
  * @retval
  */
boolean
satio_Model(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_Model_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_Model_Cmd);

	return(status);

}


int32_t
satio_ExtractModel(char * model)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"+GMM:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// skip ':' character
		source_p++;
		read_bytes++;

		// skip ' ' space bar character
		source_p++;
		read_bytes++;

		// new line detected
		while((read_bytes<len)&(*source_p!=' ')){

			*model++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*model = '\0';

		return(1);
}


/**
  * @brief  Verbose Command
  * @param
  * @retval
  */
boolean
satio_SoftwareRevision(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_SoftwareRevision_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_SoftwareRevision_Cmd);

	return(status);

}


int32_t
satio_ExtractSoftwareRevision(char * soft)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"+GMR:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// skip ':' character
		source_p++;
		read_bytes++;

		// skip ' ' space bar character
		source_p++;
		read_bytes++;

		// new line detected
		while((read_bytes<len)&(*source_p!=' ')){

			*soft++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*soft = '\0';

		return(1);
}


/**
  * @brief  Verbose Command
  * @param
  * @retval
  */
boolean
satio_SerialNumber(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_SerialNumber_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_SerialNumber_Cmd);

	return(status);

}


int32_t
satio_ExtractSerialNumber(char * serial)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"+GSN:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// skip ':' character
		source_p++;
		read_bytes++;

		// skip ' ' space bar character
		source_p++;
		read_bytes++;

		// new line detected
		while((read_bytes<len)&(*source_p!=' ')){

			*serial++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*serial = '\0';

		return(1);
}



/**
  * @brief  Verbose Command
  * @param
  * @retval
  */
boolean
satio_IndicatorStatus(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_IndicatorStatus_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_IndicatorStatus_Cmd);

	return(status);

}


int32_t
satio_ExtractIndicatorStatus(char * indicator)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"ATS89?");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!='?')){
			source_p++;
			read_bytes++;
			}

		// skip '?' character
		source_p++;
		read_bytes++;

		// new line detected
		while((read_bytes<len)&(*source_p!='O')){

			if(isdigit(*source_p)){
				*indicator++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*indicator = '\0';

		return(1);
}



/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_LowPower(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_LowPower_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_LowPower_Cmd);

	return(status);

}


/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_UTC(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_UTC_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_UTC_Cmd);

	return(status);

}


int32_t
satio_ExtractUTC(calendar_date_time_TypeDef * timestamp)
{
  char * source_p;
uint32_t len,read_bytes;
  char target[8];
  char * target_p;

		// search for new line
		source_p = strstr(satrx.rxbuffer,"%UTC:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// skip ':' character
		source_p++;
		read_bytes++;

		// skip ' ' space bar character
		source_p++;
		read_bytes++;

		// pointer to buffer
		target_p = target;

		// new line detected
		while((read_bytes<len)&(*source_p!='-')){
			if(isdigit(*source_p)){
				*target_p++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		*target_p = '\0';

		// Year
		timestamp->year = atoi(target);

		// skip '-' character
		source_p++;
		read_bytes++;

		// pointer to buffer
		target_p = target;

		// new line detected
		while((read_bytes<len)&(*source_p!='-')){
			if(isdigit(*source_p)){
				*target_p++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*target_p = '\0';

		// No unread message
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		// month
		timestamp->month = atoi(target);

		// skip '-' character
		source_p++;
		read_bytes++;

		// pointer to buffer
		target_p = target;

		// new line detected
		while((read_bytes<len)&(*source_p!=' ')){
			if(isdigit(*source_p)){
				*target_p++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*target_p = '\0';

		// No unread message
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		// Year
		timestamp->day = atoi(target);

		// skip ' ' space bar character
		source_p++;
		read_bytes++;

		// pointer to buffer
		target_p = target;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			if(isdigit(*source_p)){
				*target_p++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*target_p = '\0';

		// No unread message
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		// Hour
		timestamp->hour = atoi(target);

		// skip ':' character
		source_p++;
		read_bytes++;

		// pointer to buffer
		target_p = target;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			if(isdigit(*source_p)){
				*target_p++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*target_p = '\0';

		// No unread message
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		// Min
		timestamp->min = atoi(target);

		// skip ':' character
		source_p++;
		read_bytes++;


		// pointer to buffer
		target_p = target;

		// new line detected
		while((read_bytes<len)&(*source_p!=' ')){
			if(isdigit(*source_p)){
				*target_p++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*target_p = '\0';

		// No unread message
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		// Sec
		timestamp->sec = atoi(target);

		return(1);
}




/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_Registration(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_Registration_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_Registration_Cmd);

	return(status);

}


int32_t
satio_ExtractRegistration(char * registration)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"S122?");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!='?')){
			source_p++;
			read_bytes++;
			}

		// skip '?' character
		source_p++;
		read_bytes++;


		// new line detected
		while((read_bytes<len)&(*source_p!='O')){

			if(isdigit(*source_p)){
				*registration++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*registration = '\0';

		return(1);
}





/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_GPS(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_GPS_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_GPS_Cmd);

	return(status);

}


int32_t
satio_ExtractGPS(calendar_date_time_TypeDef * time_stamp,wgs84_t * lati, wgs84_t * longi)
{
  char * source_p;
uint32_t len,read_bytes;
  char target[12];
  char * target_p;
  char value[8];

		// search for new line
		source_p = strstr(satrx.rxbuffer,"%GPS:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// Sentence Identifier
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}


		// skip ',' character
		source_p++;
		read_bytes++;

		target_p = target;
		// UTC of position fix
		while((read_bytes<len)&(*source_p!=',')){
			*target_p++ = *source_p;
			source_p++;
			read_bytes++;
			}
		*target_p = '\0';

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		value[0] = target[0];
		value[1] = target[1];
		value[2] = '\0';

		time_stamp->hour = atoi(value);

		value[0] = target[2];
		value[1] = target[3];
		value[2] = '\0';

		time_stamp->min = atoi(value);

		value[0] = target[4];
		value[1] = target[5];
		value[2] = '\0';

		time_stamp->sec = atoi(value);

		// skip ',' character
		source_p++;
		read_bytes++;

		// status A=active V=void
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		// skip ',' character
		source_p++;
		read_bytes++;

		target_p = target;
		// Latitude
		while((read_bytes<len)&(*source_p!=',')){
			*target_p++ = *source_p;
			source_p++;
			read_bytes++;
			}
		*target_p = '\0';

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		value[0] = target[0];
		value[1] = target[1];
		value[2] = '\0';

		lati->degrees = atoi(value);

		value[0] = target[2];
		value[1] = target[3];
		value[2] = target[4];
		value[3] = target[5];
		value[4] = target[6];
		value[5] = target[7];
		value[6] = target[8];
		value[7] = '\0';

		lati->minutes = atof(value);

		// skip ',' character
		source_p++;
		read_bytes++;

		target_p = target;
		// Hemisphere
		while((read_bytes<len)&(*source_p!=',')){
			*target_p++ = *source_p;
			source_p++;
			read_bytes++;
			}
		*target_p = '\0';

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}


		lati->hemisphere = target[0];

		// skip ',' character
		source_p++;
		read_bytes++;


		target_p = target;
		// Longitude
		while((read_bytes<len)&(*source_p!=',')){
			*target_p++ = *source_p;
			source_p++;
			read_bytes++;
			}
		*target_p = '\0';

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}


		value[0] = target[0];
		value[1] = target[1];
		value[2] = target[2];
		value[3] = '\0';

		longi->degrees = atoi(value);

		value[0] = target[3];
		value[1] = target[4];
		value[2] = target[5];
		value[3] = target[6];
		value[4] = target[7];
		value[5] = target[8];
		value[6] = target[9];
		value[7] = '\0';

		longi->minutes = atof(value);


		// skip ',' character
		source_p++;
		read_bytes++;

		target_p = target;
		// Hemisphere
		while((read_bytes<len)&(*source_p!=',')){
			*target_p++ = *source_p;
			source_p++;
			read_bytes++;
			}
		*target_p = '\0';

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		longi->hemisphere = target[0];


		// skip ',' character
		source_p++;
		read_bytes++;

		// Speed
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}


		// skip ',' character
		source_p++;
		read_bytes++;

		// Track Angle
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		// skip ',' character
		source_p++;
		read_bytes++;

		target_p = target;
		// Date
		while((read_bytes<len)&(*source_p!=',')){
			*target_p++ = *source_p;
			source_p++;
			read_bytes++;
			}
		*target_p = '\0';

		// Error
		if(read_bytes>=len){
			// error - no message frame
			return(-1);
			}

		value[0] = target[0];
		value[1] = target[1];
		value[2] = '\0';

		time_stamp->day = atoi(value);

		value[0] = target[2];
		value[1] = target[3];
		value[2] = '\0';

		time_stamp->month = atoi(value);

		value[0] = target[4];
		value[1] = target[5];
		value[2] = '\0';

		time_stamp->year = atoi(value);
		time_stamp->year += 2000;

		return(1);
}



/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_FromMobileListAll(void)
{
boolean status;
char strng[64];

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();


	strcpy(strng,(char*)satio_FromMobileList_Cmd);

	strcat(strng,"=\"\"");

	#ifdef _DRIVER_PRINT_
	 printf("\n\rTx %s",strng);
	#endif

	status = satio_SendCmd(strng);

	return(status);

}


/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_FromMobileListByName(char * mssg)
{
boolean status;
char strng[64];

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();


	strcpy(strng,(char*)satio_FromMobileList_Cmd);

	strcat(strng,"=\"");
	strcat(strng,mssg);
	strcat(strng,"\"");

	#ifdef _DRIVER_PRINT_
	 printf("\n\rTx %s",strng);
	#endif

	status = satio_SendCmd(strng);

	return(status);

}




/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_FromMobileDeleteAll(void)
{
boolean status;
char strng[64];

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();


	strcpy(strng,(char*)satio_FromMobileDelete_Cmd);

	strcat(strng,"=\"\" C");

	#ifdef _DRIVER_PRINT_
	 printf("\n\rTx %s",strng);
	#endif

	status = satio_SendCmd(strng);

	return(status);

}


/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_FromMobileDeleteByName(char * name)
{
boolean status;
char strng[64];

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();


	strcpy(strng,(char*)satio_FromMobileDelete_Cmd);

	strcat(strng,"=\"");
	strcat(strng,name);
	strcat(strng,"\"");

	#ifdef _DRIVER_PRINT_
	 printf("\n\rTx %s",strng);
	#endif

	status = satio_SendCmd(strng);

	return(status);

}




/**
  * @brief  UTC Command
  * @param
  * @retval
  */
boolean
satio_FromMobileSend(char * name, int32_t msgtype, char * payload)
{
boolean status;
char strng[128];
char num[8];


	// 1 decimal digit
	msgtype   &= 0x07;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	strcpy(strng,(char*)satio_FromMobileSend_Cmd);

	// name
	strcat(strng,"=\"");
	strcat(strng,name);
	strcat(strng,"\",4,128.");

	sprintf(num,"%d",(int)msgtype);
	strcat(strng,num);

	strcat(strng,",3,");
	strcat(strng,payload);

	#ifdef _DRIVER_PRINT_
	 printf("\n\rTx %s",strng);
	#endif

	status = satio_SendCmd(strng);

	return(status);

}



int32_t
satio_ExtractFromMobileList(char * state)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"%MGRL:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// skip ':' character
		source_p++;
		read_bytes++;
		// skip ' ' space bar character
		source_p++;
		read_bytes++;


		// message name
		while((read_bytes<len)&(*source_p!=',')){

			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state++ = '6';
			*state   = '\0';
			// error - no message frame
			return(0);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// message number
		while((read_bytes<len)&(*source_p!=',')){

			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// priority
		while((read_bytes<len)&(*source_p!=',')){

			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// sin
		while((read_bytes<len)&(*source_p!=',')){

			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// state
		while((read_bytes<len)&(*source_p!=',')){

			*state++ = *source_p;
			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		*state = '\0';
		return(1);
}




int32_t
satio_ExtractFromMobileListWithName(char * name, char * state)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"%MGRL:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// skip ':' character
		source_p++;
		read_bytes++;
		// skip ' ' space bar character
		source_p++;
		read_bytes++;

		// message name
		while((read_bytes<len)&(*source_p!=',')){

			if(*source_p != '\"'){
				*name = *source_p;
				name++;
				}

			source_p++;
			read_bytes++;
			}

		// end of string
		*name  = '\0';

		// No unread message
		if(read_bytes>=len){
			*state++ = '6';
			*state   = '\0';
			// error - no message frame
			return(0);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// message number
		while((read_bytes<len)&(*source_p!=',')){

			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// priority
		while((read_bytes<len)&(*source_p!=',')){

			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// sin
		while((read_bytes<len)&(*source_p!=',')){

			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		// skip ',' comma
		source_p++;
		read_bytes++;

		// state
		while((read_bytes<len)&(*source_p!=',')){

			*state++ = *source_p;
			source_p++;
			read_bytes++;
			}

		// No unread message
		if(read_bytes>=len){
			*state = '\0';
			// error - no message frame
			return(-1);
			}

		*state = '\0';
		return(1);
}





/**
  * @brief  To Mobile New Message
  * @param
  * @retval
  */
boolean
satio_ToMobileNew(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_ToMobileNew_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_ToMobileNew_Cmd);

	return(status);

}


int32_t
satio_ExtractToMobileNew(char * newmssg)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"%MGFN:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// skip until \" double quoted character
		while((read_bytes<len)&(*source_p!='"')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}

		// skip '"' double quoted character
		source_p++;
		read_bytes++;

		// new message name
		while((read_bytes<len)&(*source_p!='"')){

			*newmssg++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*newmssg = '\0';

		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}else{
			return(1);
			}

}



/**
  * @brief  To Mobile Retrieve
  * @param
  * @retvalo
  */
boolean
satio_ToMobileRetrieve(char * msgname)
{
boolean status;
char strng[64];

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();


	strcpy(strng,(char*)satio_ToMobileRetrieve_Cmd);

	strcat(strng,"=\"");
	strcat(strng,msgname);
	strcat(strng,"\"");

	#ifdef _DRIVER_PRINT_
	 printf("\n\rTx %s",strng);
	#endif

	status = satio_SendCmd(strng);

	return(status);

}




/**
  * @brief  To Mobile Retrieve
  * @param
  * @retvalo
  */
boolean
satio_ToMobileGet(char * msgname)
{
boolean status;
char strng[64];

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();


	strcpy(strng,(char*)satio_ToMobileGet_Cmd);

	strcat(strng,"=\"");
	strcat(strng,msgname);
	strcat(strng,"\",1");

	#ifdef _DRIVER_PRINT_
	 printf("\n\rTx %s",strng);
	#endif

	status = satio_SendCmd(strng);

	return(status);

}



int32_t
satio_ExtractToMobileGet(char * sin, char * mssg)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"%MGFG:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!=':')){
			source_p++;
			read_bytes++;
			}

		// NAME skip until , comma character
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;


		// NUMBER skip until , comma character
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;


		// skip until , comma character
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;


		// SIN until , comma character
		while((read_bytes<len)&(*source_p!=',')){
			*sin++ = *source_p;
			source_p++;
			read_bytes++;
			}
		// end of string
		*sin = '\0';
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;


		// skip until , comma character
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;


		// skip until , comma character
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;

		// skip until , comma character
		while((read_bytes<len)&(*source_p!=',')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;


		// skip until , double quoted
		while((read_bytes<len)&(*source_p!='"')){
			source_p++;
			read_bytes++;
			}
		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}
		// skip ',' comma character
		source_p++;
		read_bytes++;


		// new message name
		while((read_bytes<len)&(*source_p!='"')){
			*mssg++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*mssg = '\0';

		// Nothing new
		if(read_bytes>=len){
			return(-1);
			}else{
			return(1);
			}

}





/**
  * @brief  Satellite State
  * @param
  * @retval
  */
boolean
satio_SatelliteState(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_SatelliteState_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_SatelliteState_Cmd);

	return(status);

}


int32_t
satio_ExtractSatelliteState(char * state)
{
  char * source_p;
uint32_t len,read_bytes;
uint32_t i;
  char * target_p;
  char buffer[16];

		// search for new line
		source_p = strstr(satrx.rxbuffer,"%EVNT:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;


		for(i=0;i<29;i++){

			target_p = buffer;

			// new field
			while((read_bytes<len)&(*source_p!=',')){
				*target_p++ = *source_p;
				source_p++;
				read_bytes++;
				}

			// error
			if(read_bytes>=len){
				return(-1);
				}

			*target_p = '\0';

			// skip ',' comma character
			source_p++;
			read_bytes++;

			#ifdef _SATIO_PRINT_
			 printf("\r\n %d %s",(int)i,buffer);
			#endif

			}


		// new field
		while((read_bytes<len)&(*source_p!=',')){
			*state++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*state = '\0';

		return(1);
}




/**
  * @brief  Receive Metrics of Last Minute
  * @param
  * @retval
  */
boolean
satio_RxMetricsLastMinute(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_RxMetricsLastMin_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_RxMetricsLastMin_Cmd);

	return(status);

}


boolean
satio_RxMetricsLastHour(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_RxMetricsLastHour_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_RxMetricsLastHour_Cmd);

	return(status);

}

boolean
satio_RxMetricsLastDay(void)
{
boolean status;

    // Clear Reception Buffer
    satio_RxBufferFlush();

    // Clear Reception String
    satio_ReceiveAnswerInit();

	#ifdef _SATIO_PRINT_
	 printf("\n\rTx %s",(char *)satio_RxMetricsLastDay_Cmd);
	#endif

	status = satio_SendCmd((char *)satio_RxMetricsLastDay_Cmd);

	return(status);

}





int32_t
satio_ExtractRxMetricsLastMinute(char * cn, char * samples)
{
  char * source_p;
uint32_t len,read_bytes;


		// search for new line
		source_p = strstr(satrx.rxbuffer,"S105?");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;

		// new line detected
		while((read_bytes<len)&(*source_p!='?')){
			source_p++;
			read_bytes++;
			}

		// skip '?' character
		source_p++;
		read_bytes++;

		// new line detected
		while((read_bytes<len)&(*source_p==' ')){
			source_p++;
			read_bytes++;
			}

		// new line detected
		while((read_bytes<len)&(*source_p!=' ')){

			if(isdigit(*source_p)){
				*cn++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*cn = '\0';

		// new line detected
		while((read_bytes<len)&(*source_p==' ')){
			source_p++;
			read_bytes++;
			}

		// new line detected
		while((read_bytes<len)&(*source_p!=' ')){

			if(isdigit(*source_p)){
				*samples++ = *source_p;
				}
			source_p++;
			read_bytes++;
			}

		*samples = '\0';

		return(1);
}


/*

int32_t
satio_ExtractRxMetricsLastMinute(char * cn, char * samples)
{
  char * source_p;
uint32_t len,read_bytes;
uint32_t i;
  char buffer[16];
  char * target_p;

		// search for new line
		source_p = strstr(satrx.rxbuffer,"%EVNT:");

		// No unread message
		if(source_p == 0){
			// error - no message frame
			return(-1);
			}

		// length of string buffer
		len = strlen(source_p);

		// reset index
		read_bytes=0;


		for(i=0;i<7;i++){

			target_p = buffer;

			// new field
			while((read_bytes<len)&(*source_p!=',')){
				*target_p++ = *source_p;
				source_p++;
				read_bytes++;
				}

			// error
			if(read_bytes>=len){
				return(-1);
				}

			*target_p = '\0';

			// skip ',' comma character
			source_p++;
			read_bytes++;

			printf("\r\n %d %s",(int)i,buffer);
			}


		// new field
		while((read_bytes<len)&(*source_p!=',')){
			*cn++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*cn = '\0';

		// skip ',' comma character
		source_p++;
		read_bytes++;

		// skip next 4 fields
		for(i=0;i<4;i++){

			target_p = buffer;
			// new field
			while((read_bytes<len)&(*source_p!=',')){
				*target_p++ = *source_p;
				source_p++;
				read_bytes++;
				}

			// error
			if(read_bytes>=len){
				return(-1);
				}

			*target_p = '\0';
			// skip ',' comma character
			source_p++;
			read_bytes++;

			printf("\r\n %d %s",(int)i,buffer);

			}

		// new field
		while((read_bytes<len)&(*source_p!=',')){
			*samples++ = *source_p;
			source_p++;
			read_bytes++;
			}

		*samples = '\0';

		return(1);
}

*/
