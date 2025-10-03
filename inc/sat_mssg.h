/*
 * sat_mssg.h
 *
 *  Created on: 16 de nov. de 2022
 *      Author: friq
 */

#ifndef SAT_MSSG_H_
#define SAT_MSSG_H_

/* Private enumeration -------------------------------------------------------*/
typedef enum {
	MSSG_EMPTY = 0,
	MSSG_READY,
	MSSG_SENT,
	}mssg_status_Enum;


void satmssg_BuildMessage1(calendar_date_time_TypeDef * time_p);
void satmssg_BuildMessage2(calendar_date_time_TypeDef * time_p);
void satmssg_BuildMessage3(calendar_date_time_TypeDef * time_p, dosage_config_typeDef * cfg);
void satmssg_BuildMessage4(calendar_date_time_TypeDef * time_p, dosage_config_typeDef * cfg);

void satmssg_FromMobileSend(void);

 uint32_t satmssg_AsciiHexToHex(char * ascii, uint8_t * output);

 uint32_t satmssg_IncNextMssg(void);
 uint32_t satmssg_GetNextMssg(void);
     void satmssg_ResetNextMssg(void);
 uint32_t satmssg_GetNextMssgStatus(void);
     void satmssg_ResetMssgByIndex(uint32_t indx);

     void satmssg_CopyMssg(uint32_t number);
     void satmssg_DeleteMssg(void);
     void satmssg_DeleteMssgByIndex(uint32_t indx);

 void satmssg_GetMssgName(char * name, uint32_t msg_number);
 mssg_status_Enum satmssg_GetMssgStatusByIndex(uint32_t indx);




#endif /* SAT_MSSG_H_ */
