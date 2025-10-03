/*
 * satio.h
 *
 *  Created on: 14 de oct. de 2022
 *      Author: friq
 */

#ifndef SATIO_H_
#define SATIO_H_




/* Private typedef -----------------------------------------------------------*/


typedef struct {
	int32_t year;
	int32_t month;
	int32_t day;
	int32_t hour;
	int32_t min;
	int32_t sec;
}utc_t;

/* Private function prototypes -----------------------------------------------*/




/***********************************************************
  * @brief  Envia caracteres asciis al modulo simcom
  *         hasta detectar fin de string se agrega CR
  * @param  inptr  puntero a caracteres de entrada
  * @retval (bool) Success or Failure
  */
boolean satio_SendCmd(char * inptr);


/******************************************************************************
  * @brief  Nueva linea recibida. caracter CR seguido de LF
  *
  * @param  none
  * @retval TRUE en caso de exito
  */
boolean satio_IsNewLineReceived(void);

void satio_ClearLineReceived(void);


void satio_ReceiveAnswerInit(void);

/******************************************************************************
  * @brief  Guarda en buffer los caracteres recibidos por el modulo simcom.
  *         Esta funcion se ejecuta en alto nivel (main.c)
  *
  * @param  * char -> puntero a char donde se deposita caracter recibido actual
  * @retval devuelve la cantidad de caracteres recibidos
  */
int32_t satio_ReceiverMachine(void);



/******************************************************************************
  * @brief  Se vacia el buffer de recepcion
  *
  * @param  none
  * @retval none
  */
void satio_RxBufferFlush(void);



/******************************************************************
  * @brief:  Verifica si se ha recibido respuesta
  * @param:  char *     ->puntero a string con la comparacion
  * @retval: bool TRUE  answer  ok
  *               FALSE timeout
  */
boolean satio_CheckForAnswer(char * check_strng);



/**************************************************************************
  * @brief:  Copia string recibido
  *
  * @param:  get_strng  ->puntero a ascii donde se deposita string recibido
  * @retval: bool TRUE FALSE
  */
boolean satio_GetAnswer(char * get_strng);

boolean satio_AT(void);
boolean satio_Factory(void);
boolean satio_Quiet(void);
boolean satio_Echo(void);
boolean satio_Verbose(void);

boolean satio_Model(void);
int32_t satio_ExtractModel(char * model);
boolean satio_SoftwareRevision(void);
int32_t satio_ExtractSoftwareRevision(char * soft);
boolean satio_SerialNumber(void);
int32_t satio_ExtractSerialNumber(char * serial);

boolean satio_IndicatorStatus(void);
int32_t satio_ExtractIndicatorStatus(char * indicator);

boolean satio_LowPower(void);

boolean satio_UTC(void);
int32_t satio_ExtractUTC(calendar_date_time_TypeDef * timestamp);
boolean satio_Registration(void);
int32_t satio_ExtractRegistration(char * registration);

boolean satio_GPS(void);
int32_t satio_ExtractGPS(calendar_date_time_TypeDef * time_stamp,wgs84_t * lati, wgs84_t * longi);

boolean satio_RxMetricsLastMinute(void);
boolean satio_RxMetricsLastHour(void);
boolean satio_RxMetricsLastDay(void);

boolean satio_FromMobileDeleteAll(void);
boolean satio_FromMobileDeleteByName(char * name);
boolean satio_FromMobileSend(char * name,int32_t type, char * payload);
boolean satio_FromMobileListAll(void);
boolean satio_FromMobileListByName(char * mssg);
int32_t satio_ExtractFromMobileList(char * state);

boolean satio_ToMobileNew(void);
int32_t satio_ExtractToMobileNew(char * newmssg);
boolean satio_ToMobileRetrieve(char * msgname);
int32_t satio_ExtractToMobileRetrieve(char * state);
boolean satio_ToMobileGet(char * msgname);
int32_t satio_ExtractToMobileGet(char * sin, char * mssg);



#endif /* SATIO_H_ */
