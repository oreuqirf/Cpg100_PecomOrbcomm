/*
 * satellite.h
 *
 *  Created on: 1 de nov. de 2022
 *      Author: friq
 */

#ifndef SATELLITE_H_
#define SATELLITE_H_


typedef enum {
  SAT_NONE_cmmnd            = 0,
  SAT_REGISTRATION_cmmnd    = 1,
  SAT_GPS_cmmnd             = 2,
  SAT_SEND_cmmnd            = 4,
  SAT_ACK_cmmnd             = 8,
  SAT_UTC_cmmnd             = 16,
  SAT_METRICS_cmmnd         = 32,
  SAT_SATCONTROL_cmmnd      = 64,
  SAT_TOMOBILE_cmmnd        = 128,
  SAT_DELALL_cmmnd          = 256,
}sat_command_Enum;


typedef enum {
  SAT_NONE_flag            = 0,
  SAT_REGISTRATION_flag    = 1,
  SAT_GPS_flag             = 2,
  SAT_SEND_flag            = 3,
  SAT_ACK_flag             = 4,
  SAT_UTC_flag             = 5,
  SAT_METRICS_flag         = 6,
  SAT_SATCONTROL_flag      = 7,
  SAT_TOMOBILE_flag        = 8,
  SAT_DELALL_flag          = 9,
  SAT_ALL_flags            = 15,
}sat_flags_Enum;



     void satellite_SetCommand(sat_command_Enum cmmnd);
     void satellite_ResetFlag(sat_flags_Enum cmmnd);
 uint32_t satellite_GetFlag(sat_flags_Enum flag);

     void satellite_Machine(void);

     void mdm_GetMobileID(uint8_t * id);

 uint16_t mdm_GetRxPower(void);
 uint16_t mdm_GetRegistrationStatus(void);

  int16_t mdm_GetReturnStatus(void);

     void mdm_GetModemUTCTime(calendar_date_time_TypeDef * time_p);
     void mdm_UpdateRTCfromUTC(void);

uint8_t * mdm_GetArrayPtr(void);
     void mdm_ResetCmmdArray(void);

  int32_t mdm_GetLatitude(void);
  int32_t mdm_GetLongitude(void);

     void mdm_SetMssgState(int32_t state);
  int32_t mdm_GetMssgState(void);


#endif /* SATELLITE_H_ */
