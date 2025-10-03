/*
 * dosage.h
 *
 *  Created on: 15 de nov. de 2022
 *      Author: friq
 */

#ifndef DOSAGE_H_
#define DOSAGE_H_


#define _DEBUG_SET_  1
#define _DEBUG_CLR_  0


typedef enum {
  DOSAGE_NONE_mode          = 0,
  DOSAGE_FIXED_mode     	= 1,
  DOSAGE_PERIODIC_mode      = 2,
}dosage_mode_Enum;


typedef struct {
	uint8_t hour;
	uint8_t min;
	}fixedtime_typeDef;

typedef struct {
	dosage_mode_Enum mode;
	uint32_t period_to_send;
	fixedtime_typeDef fixed[5];
	uint32_t dummy;
	}dosage_config_typeDef;


	void 	 dosage_SetDebugPrint(uint32_t flag);
	uint32_t dosage_GetDebugPrint(void);

dosage_config_typeDef * dosage_GetCfgPointer(void);
uint16_t dosage_GetCfgMode(void);
uint16_t dosage_GetCfgPeriod(void);
    void dosage_GetCfgFixed(uint8_t ch, uint8_t * hour, uint8_t * min);
    void dosage_ManufacturerConfiguration(void);

  char * dosage_GetMssgName(void);

    void dosage_GPSUpdateCommand(void);
    void dosage_SendMessageCommand(void);
    void dosage_AcknowledgeCommand(void);
    void dosage_MetricsCommand(void);
    void dosage_ModemRegistrationCommand(void);

    void dosage_ResetMaintenanceTimeout(void);
    void dosage_LogoutMaintenance(void);


#endif /* DOSAGE_H_ */
