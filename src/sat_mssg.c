/*
 * sat_mssg.c
 *
 *  Created on: 16 de nov. de 2022
 *      Author: friq
 */



/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

#include "consola.h"
#include "gps.h"
#include "satio.h"
#include "satellite.h"

#include "dosage.h"
#include "level.h"
#include "analog.h"

/* Private define ------------------------------------------------------------*/

#define _MSSG_PRINT_

/* Private macro -------------------------------------------------------------*/

/* Private enumeration -------------------------------------------------------*/
typedef enum {
	MSSG_EMPTY = 0,
	MSSG_READY,
	MSSG_SENT,
	}mssg_status_Enum;

/* Private typedef -----------------------------------------------------------*/

typedef struct {
	uint32_t type;
	uint8_t  bytes[32];
	uint8_t  base64[64];
	}payload_t;

typedef struct {
	mssg_status_Enum status;
	char     name[8];
	uint32_t type;
	uint8_t  base64[64];
	}message_t;


/* Private variables ---------------------------------------------------------*/

payload_t payload;
message_t dosage_mssg[8];
uint32_t  next_mssg;


/* External function prototypes ----------------------------------------------*/

/* Private function prototypes -----------------------------------------------*/

void sprintf_Float(char * buffer, float f, int digits);

/* Private functions ---------------------------------------------------------*/


uint32_t
satmssg_IncNextMssg(void)
{
	// Increment
	next_mssg++;
	// And logic
	next_mssg &= 7;

	return(next_mssg);
}

uint32_t
satmssg_GetNextMssg(void)
{
	return(next_mssg);
}

void
satmssg_SetNextMssg(uint32_t next)
{
	next_mssg = next;
}

void
satmssg_ResetNextMssg(void)
{
uint32_t j;

	// next message counter
	// next_mssg = 0;

	// delete all messages
	for(j=0;j<8;j++){
		if(dosage_mssg[j].status == MSSG_SENT){
			// send message again
			dosage_mssg[j].status = MSSG_READY;
			}
		}

}


void
satmssg_ResetMssgByIndex(uint32_t indx)
{
	if(dosage_mssg[indx].status == MSSG_SENT){
		// send message again
		dosage_mssg[indx].status = MSSG_READY;
		}
}


void
satmssg_InitNextMssg(void)
{
uint32_t j;

	// next message counter
	next_mssg = 0;

	// delete all messages
	for(j=0;j<8;j++){
		dosage_mssg[j].status = MSSG_EMPTY;
		}
}



uint32_t
satmssg_GetNextMssgStatus(void)
{
	return(dosage_mssg[next_mssg].status);
}


mssg_status_Enum
satmssg_GetMssgStatusByIndex(uint32_t indx)
{
	return(dosage_mssg[indx].status);
}


void
satmssg_GetMssgName(char * name, uint32_t msg_number)
{
	strcpy(name,dosage_mssg[msg_number].name);
}


void
satmssg_CopyMssg(uint32_t msg_number)
{
uint32_t i;
uint32_t j;
char     strng[8];

	j=0;

	while(j<8){

	if(dosage_mssg[j].status == MSSG_EMPTY){
		// message name
		strcpy(dosage_mssg[j].name,"msg");
		sprintf(strng,"%d",(int)msg_number);
		strcat(dosage_mssg[j].name,strng);
		// message type
		dosage_mssg[j].type = payload.type;
		// copy message
		for(i=0;i<32;i++){
			dosage_mssg[j].base64[i] = payload.base64[i];
			}
		// message ready to send
		dosage_mssg[j].status = MSSG_READY;
		// next message to send
		next_mssg = j;
		return;
		}else{
			// next message
			j++;
		}
	}

}


void
satmssg_DeleteAllMssg(void)
{
uint32_t j;

	// next message counter
	// next_mssg = 0;

	// delete all sent messages
	for(j=0;j<8;j++){
		if(dosage_mssg[j].status == MSSG_SENT){
			// message empty
			dosage_mssg[j].status = MSSG_EMPTY;
			}
		}

}


void
satmssg_DeleteMssgByIndex(uint32_t indx)
{
	// delete all sent messages
	if(dosage_mssg[indx].status == MSSG_SENT){
		// message empty
		dosage_mssg[indx].status = MSSG_EMPTY;
		}

}



////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////


uint16_t
lvl_GetSensor1(void)
{
uint16_t lvl;

//	lvl = level_GetLevel();
	lvl = level_GetAverage();

	#ifdef _MSSG_PRINT_
	 printf("\r\nEco %d",(int)lvl);
	#endif
	return((uint16_t)lvl);
}

int16_t
lvl_GetSensor2(void)
{
int16_t temp;

	temp = level_GetTemperature();
	#ifdef _MSSG_PRINT_
	 printf("\r\nTemp %d",(int)temp);
	#endif
	return((int16_t)temp);
}

uint32_t
lvl_GetAlarms(void)
{
	return((uint32_t)0);
}


int32_t
lvl_GetSensor3(void)
{
int32_t tmpi;

	// Differential Pressure Level
	tmpi = level_GetDPLevel();

	#ifdef _MSSG_PRINT_
	 printf("\r\nPD %d",(int)tmpi);
	#endif
	// return fixed point
	return(tmpi);
	// return(200);
}


int32_t
lvl_GetSensor4(void)
{
int32_t tmpi;

	// Temperature next Differential Pressure sensor
	tmpi = temp_pd_GetTemp();

	#ifdef _MSSG_PRINT_
	 printf("\r\nPD TEMP %d",(int)tmpi);
	#endif
	tmpi /= 10;
	// return fixed point
	return(tmpi);
	// return(200);
}


int32_t
lvl_GetSensor5(void)
{
int32_t tmpi;

	// Temperature next Differential Pressure sensor
	tmpi = temp_sensor_GetTemp();

	#ifdef _MSSG_PRINT_
	 printf("\r\nSENSOR TEMP %d",(int)tmpi);
	#endif
	// return fixed point
	return(tmpi);
	// return(200);
}


int32_t
lvl_GetSensor6(void)
{
float   tmpf;
int32_t tmpi;

	// battery
	tmpf = analog_GetEUValue(4);

	tmpf *= 10;
	tmpi = (int)tmpf;

	#ifdef _MSSG_PRINT_
	 printf("\r\nBATTERY %d",(int)tmpi);
	#endif
	// return fixed point
	return(tmpi);

}


int32_t
lvl_GetSensor7(void)
{
int32_t tmpi;

	// second PD sensor
	tmpi = analog_GetMeanValue(2);

	#ifdef _MSSG_PRINT_
	 printf("\r\n2nd DP SENSOR %d",(int)tmpi);
	#endif
	// return fixed point
	return(tmpi);

}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////

uint8_t
satmssg_AscToHex(uint8_t ch)
{
	if((ch>='0')&&(ch<='9')){
		ch -= '0';
		return(ch);
		}
	if((ch>='A')&&(ch<='F')){
		ch -= 'A';
		ch +=10;
		return(ch);
		}
	if((ch>='a')&&(ch<='f')){
		ch -= 'a';
		ch +=10;
		return(ch);
		}
	return(ch);
}

uint32_t
satmssg_AsciiHexToHex(char * ascii, uint8_t * output)
{
uint32_t i;
uint32_t length;
 uint8_t digit;
 uint8_t hex;
uint32_t hexdigit_counter;

	// string length
	length = strlen(ascii);
	// character counter
	i=0;
	hexdigit_counter=0;
	// while
	while(i<length) {

		// Backslash character
		if(*ascii=='\\'){

			// skip '\\'
			ascii++;
			#ifdef _MSSG_PRINT_
			 printf("%d ",(int)*ascii);
			#endif
			// first digit
			digit  = satmssg_AscToHex(*ascii);
			digit &= 0x0F;
			hex    = digit << 4;
			// second digit
			ascii++;
			#ifdef _MSSG_PRINT_
			 printf("%d ",(int)*ascii);
			#endif
			digit  = satmssg_AscToHex(*ascii);
			digit &= 0x0F;
			hex   |= digit;
			// next character
			ascii++;
			// characters counter
			i+=3;

			}else{

			hex = *ascii;
			#ifdef _MSSG_PRINT_
			 printf("%d ",(int)*ascii);
			#endif
			// next character
			ascii++;
			// character counter
			i++;
			}
		// store output
		*output++ = hex;

		hexdigit_counter++;
	}

	return(hexdigit_counter);

}



////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////


void
satmssg_PayloadToBase64(uint32_t length)
{
uint32_t len;


	int32_t
	base64_encode( unsigned char * data,
                    size_t input_length,
					unsigned char *encoded_data,
					size_t *output_length);

	base64_encode(payload.bytes,length,payload.base64,&len);
	payload.base64[len] = 0;

}


////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////


/*
void
satmssg_BuildMessage1(calendar_date_time_TypeDef * time_p)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;


	// payload type 1 -> GPS Message
	payload.type = 1;


	//payload.bytes[0] = 128;
	//payload.bytes[1] = 1;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 4;
	tmp1_8b  &= 0xF0;

	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x0F;

	tmp1_8b  += tmp2_8b;

	// month [3-0] day[4-1]
	payload.bytes[0] = tmp1_8b;

	// day.01
	tmp1_8b   = (uint8_t)time_p->day;
	tmp1_8b  &= 0x01;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	tmp2_8b   = (uint8_t)time_p->hour;
	tmp2_8b  &= 0x1F;
	tmp2_8b <<= 2;
	tmp2_8b  &= 0x7C;

	// [hour.04 - hour.00]
	tmp1_8b  += tmp2_8b;

	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 4;
	tmp2_8b  &= 0x03;

	// [min.5 min.4]
	tmp1_8b  += tmp2_8b;

	// day[0] hour[4-0] min[5-4]
	payload.bytes[1] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 4;
	tmp1_8b  &= 0xF0;

	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x00FFFFFF;
	tmp3_32b >>= 20;
	tmp3_32b  &= 0x0000000F;

	tmp1_8b   += (uint8_t)tmp3_32b;

	// min[3-0] latitude [23-20]
	payload.bytes[2] = tmp1_8b;

	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x000FFFFF;
	tmp3_32b >>= 12;
	tmp3_32b  &= 0x000000FF;

	// latitude [19-12]
	payload.bytes[3] = (uint8_t) tmp3_32b;

	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x00000FFF;
	tmp3_32b >>= 4;
	tmp3_32b  &= 0x000000FF;

	// latitude [11-4]
	payload.bytes[4] = (uint8_t) tmp3_32b;

	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x0000000F;
	tmp3_32b <<= 4;
	tmp3_32b  &= 0x000000F0;

	tmp1_8b = (uint8_t)tmp3_32b;


	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x01FFFFFF;
	tmp3_32b >>= 21;
	tmp3_32b  &= 0x0000000F;

	tmp1_8b += (uint8_t)tmp3_32b;

	// latitude [3-0] longitude[24-21]
	payload.bytes[5] = (uint8_t) tmp1_8b;

	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x001FFFFF;
	tmp3_32b >>= 13;
	tmp3_32b  &= 0x000000FF;

	// longitude[20-13]
	payload.bytes[6] = (uint8_t) tmp3_32b;

	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x00001FFF;
	tmp3_32b >>= 5;
	tmp3_32b  &= 0x000000FF;

	// longitude[12-5]
	payload.bytes[7] = (uint8_t) tmp3_32b;

	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x0000001F;
	tmp3_32b <<= 3;
	tmp3_32b  &= 0x000000F8;

	// longitude[4-0]
	tmp1_8b = (uint8_t)tmp3_32b;


	tmp4_16b = lvl_GetSensor1();

	tmp4_16b  &= 0xE000;
	tmp4_16b >>= 13;
	tmp4_16b  &= 0x0007;

	tmp1_8b += tmp4_16b;

	// longitude[4-0] sensor1[15-13]
	payload.bytes[8] = (uint8_t) tmp1_8b;

	tmp4_16b = lvl_GetSensor1();

	tmp4_16b  &= 0x1FE0;
	tmp4_16b >>= 5;
	tmp4_16b  &= 0x00FF;

	// sensor1[12-5]
	payload.bytes[9] = (uint8_t)tmp4_16b;

	tmp4_16b = lvl_GetSensor1();

	tmp4_16b  &= 0x001F;
	tmp4_16b <<= 3;
	tmp4_16b  &= 0x00F8;

	// sensor1[4-0]
	payload.bytes[10] = (uint8_t)tmp4_16b;

	tmp4_16b = lvl_GetSensor2();

	tmp4_16b  &= 0xE000;
	tmp4_16b >>= 13;
	tmp4_16b  &= 0x0007;

	// sensor1[4-0] sensor2[15-13]
	payload.bytes[10] += (uint8_t)tmp4_16b;

	tmp4_16b = lvl_GetSensor2();

	tmp4_16b  &= 0x1FE0;
	tmp4_16b >>= 5;
	tmp4_16b  &= 0x00FF;

	// sensor2[12-5]
	payload.bytes[11] = (uint8_t)tmp4_16b;


	tmp4_16b = lvl_GetSensor2();

	tmp4_16b  &= 0x001F;
	tmp4_16b <<= 3;
	tmp4_16b  &= 0x00F8;

	// sensor2[4-0]
	payload.bytes[12] = (uint8_t)tmp4_16b;

	// End of String
	payload.bytes[13] = 0x00;

}
*/





void
satmssg_BuildMessage1(calendar_date_time_TypeDef * time_p)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;


	// payload type 1 -> GPS Message
	payload.type = 1;

	//payload.bytes[0] = 128;
	//payload.bytes[1] = 2;

	//tmp4_16b  = (uint8_t)time_p->year;
	//tmp4_16b -= 2000;
	//tmp1_8b   = tmp4_16b;
	tmp1_8b  = (uint8_t)time_p->year;
	tmp1_8b  &= 0x7F;
	tmp1_8b <<= 1;
	tmp1_8b  &= 0xFE;

	tmp2_8b   = (uint8_t)time_p->month;
	tmp2_8b  &= 0x0F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x01;

	tmp1_8b  += tmp2_8b;
	// year [6-0] month[3]
	payload.bytes[0] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;

	tmp1_8b  += tmp2_8b;
	// month [2-0] day[4-0]
	payload.bytes[1] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 3;
	tmp1_8b  &= 0xF8;

	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x07;

	// hour[4-0] min[5-3]
	tmp1_8b  += tmp2_8b;
	// hour[4-0] min[5-3]
	payload.bytes[2] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->sec;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x1F;

	//
	tmp1_8b  += tmp2_8b;
	// min[2-0] sec[5-1]
	payload.bytes[3] = tmp1_8b;


	tmp1_8b   = (uint8_t)time_p->sec;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x00FFFFFF;
	tmp3_32b >>= 17;
	tmp3_32b  &= 0x0000007F;

	tmp1_8b   += (uint8_t)tmp3_32b;
	// sec[0] latitude[23-17]
	payload.bytes[4] = tmp1_8b;


	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x00FFFFFF;
	tmp3_32b >>= 9;
	tmp3_32b  &= 0x000000FF;

	tmp1_8b    = (uint8_t)tmp3_32b;
	// latitude[16 -9]
	payload.bytes[5] = tmp1_8b;

	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x00FFFFFF;
	tmp3_32b >>= 1;
	tmp3_32b  &= 0x000000FF;

	tmp1_8b    = (uint8_t)tmp3_32b;
	// latitude[8-1]
	payload.bytes[6] = tmp1_8b;

	tmp3_32b   = mdm_GetLatitude();
	tmp3_32b  &= 0x00000001;
	tmp3_32b <<= 7;
	tmp3_32b  &= 0x00000080;

	tmp1_8b    = (uint8_t)tmp3_32b;

	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x01FFFFFF;
	tmp3_32b >>= 18;
	tmp3_32b  &= 0x0000007F;

	tmp1_8b   += (uint8_t)tmp3_32b;

	// latitude[0] longitude[24-18]
	payload.bytes[7] = tmp1_8b;

	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x0003FFFF;
	tmp3_32b >>= 10;
	tmp3_32b  &= 0x000000FF;

	tmp1_8b    = (uint8_t)tmp3_32b;

	// longitude[17-10]
	payload.bytes[8] = tmp1_8b;

	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x000003FF;
	tmp3_32b >>= 2;
	tmp3_32b  &= 0x000000FF;

	tmp1_8b    = (uint8_t)tmp3_32b;

	// longitude[9-2]
	payload.bytes[9] = tmp1_8b;

	tmp3_32b   = mdm_GetLongitude();
	tmp3_32b  &= 0x00000003;
	tmp3_32b <<= 6;
	tmp3_32b  &= 0x000000C0;

	tmp1_8b    = (uint8_t)tmp3_32b;

	tmp4_16b = lvl_GetSensor3();

	tmp4_16b  &= 0xFFFF;
	tmp4_16b >>= 10;
	tmp4_16b  &= 0x003F;

	tmp1_8b   += (uint8_t)tmp4_16b;

	// longitude[1-0] sensor1[15-10]
	payload.bytes[10] = (uint8_t)tmp1_8b;

	tmp4_16b = lvl_GetSensor3();

	tmp4_16b  &= 0x03FF;
	tmp4_16b >>= 2;
	tmp4_16b  &= 0x00FF;

	// sensor1[9-2]
	payload.bytes[11] = (uint8_t)tmp4_16b;

	tmp4_16b = lvl_GetSensor3();

	tmp4_16b  &= 0x0003;
	tmp4_16b <<= 6;
	tmp4_16b  &= 0x00C0;

	tmp1_8b    = (uint8_t)tmp4_16b;

	tmp3_32b = lvl_GetAlarms();

	tmp3_32b  &= 0x0000003F;

	// alarms[15-8]
	tmp1_8b += (uint8_t)tmp3_32b;

	// sensor1[1-0] alarms[5-0]
	payload.bytes[12] = (uint8_t)tmp1_8b;

	// ID.Alpha
	payload.bytes[13] = 'A';
	payload.bytes[14] = 'B';

	// ID.number (10 bits)
	tmp4_16b   = 999;
	tmp4_16b >>= 2;
	payload.bytes[15] =(uint8_t)tmp4_16b; // ID.number[9-2]

	tmp4_16b  = 999;
	tmp1_8b   = (uint8_t)tmp4_16b;
	tmp1_8b <<= 6;
	tmp1_8b  &= 0xC0; //ID.numer[1-0]

	// ID.month (4 bits)
	tmp2_8b   = 5;
	tmp2_8b  &= 0x0F;
	tmp1_8b  |= tmp2_8b;
	payload.bytes[16] = tmp1_8b;
	// ID.year (7 bits)
	tmp1_8b   = 24;
	payload.bytes[17] = tmp1_8b;

	// End of String
	payload.bytes[18] = 0x00;
	// convert to Base64
	satmssg_PayloadToBase64(18);

}


void
satmssg_BuildMessage2(calendar_date_time_TypeDef * time_p)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;


	// payload type 2 -> Level Message
	payload.type = 2;


	//payload.bytes[0] = 128;
	//payload.bytes[1] = 2;

	//tmp4_16b  = (uint8_t)time_p->year;
	//tmp4_16b -= 2000;
	//tmp1_8b   = tmp4_16b;
	tmp1_8b  = (uint8_t)time_p->year;
	tmp1_8b  &= 0x7F;
	tmp1_8b <<= 1;
	tmp1_8b  &= 0xFE;

	tmp2_8b   = (uint8_t)time_p->month;
	tmp2_8b  &= 0x0F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x01;

	tmp1_8b  += tmp2_8b;
	// year [6-0] month[3]
	payload.bytes[0] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;

	tmp1_8b  += tmp2_8b;
	// month [2-0] day[4-0]
	payload.bytes[1] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 3;
	tmp1_8b  &= 0xF8;

	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x07;

	// hour[4-0] min[5-3]
	tmp1_8b  += tmp2_8b;
	// hour[4-0] min[5-3]
	payload.bytes[2] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->sec;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x1F;

	//
	tmp1_8b  += tmp2_8b;
	// min[2-0] sec[5-1]
	payload.bytes[3] = tmp1_8b;


	tmp1_8b   = (uint8_t)time_p->sec;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	tmp2_8b   = mdm_GetRegistrationStatus();
	// tmp2_8b = lvl_GetSensor4();

	tmp2_8b  &= 0x7F;

	//
	tmp1_8b  += tmp2_8b;
	// sec[0] status[6-0]
	payload.bytes[4] = tmp1_8b;


	tmp4_16b = lvl_GetSensor3();

	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	tmp1_8b  = tmp4_16b;
	// sensor1[15-8]
	payload.bytes[5] = (uint8_t) tmp1_8b;


	tmp4_16b = lvl_GetSensor3();

	tmp4_16b  &= 0x00FF;
	tmp1_8b  = tmp4_16b;
	// sensor1[7-0]
	payload.bytes[6] = (uint8_t) tmp1_8b;


	tmp4_16b = lvl_GetSensor4();

	tmp4_16b  &= 0x7F80;
	tmp4_16b >>= 7;
	tmp4_16b  &= 0x00FF;

	tmp1_8b  = tmp4_16b;
	// sensor2[14-7]
	payload.bytes[7] = (uint8_t) tmp1_8b;


	tmp4_16b = lvl_GetSensor4();

	tmp4_16b  &= 0x007F;
	tmp4_16b <<= 1;
	tmp4_16b  &= 0x00FE;

	tmp1_8b  = tmp4_16b;

	// tmp4_16b = mdm_GetRxPower();
	tmp4_16b = lvl_GetSensor6();

	tmp4_16b  &= 0x01FF;
	tmp4_16b >>= 8;
	tmp4_16b  &= 0x0001;

	tmp2_8b  = tmp4_16b;

	tmp1_8b  += tmp2_8b;
	// sensor2[6-0] power[8]
	payload.bytes[8] = (uint8_t) tmp1_8b;


	//tmp4_16b = mdm_GetRxPower();
	tmp4_16b = lvl_GetSensor6();

	tmp4_16b  &= 0x00FF;

	// sensor2[12-5]
	payload.bytes[9] = (uint8_t)tmp4_16b;


	tmp3_32b = lvl_GetAlarms();

	tmp3_32b  &= 0x00FFFFFF;
	tmp3_32b >>= 16;
	tmp3_32b  &= 0x000000FF;

	// alarms[23-16]
	payload.bytes[10] = (uint8_t)tmp3_32b;

	//tmp3_32b = lvl_GetSensor3();
	//tmp3_32b = lvl_GetAlarms();
	tmp3_32b = lvl_GetSensor7();

	tmp3_32b  &= 0x00FFFFFF;
	tmp3_32b >>= 8;
	tmp3_32b  &= 0x000000FF;

	// alarms[15-8]
	payload.bytes[11] = (uint8_t)tmp3_32b;


	// tmp3_32b = lvl_GetSensor3();
	// tmp3_32b = lvl_GetAlarms();
	tmp3_32b = lvl_GetSensor7();

	tmp3_32b  &= 0x000000FF;

	// alarms[7-0]
	payload.bytes[12] = (uint8_t)tmp3_32b;

	// End of String
	payload.bytes[13] = 0x00;

	// convert to Base64
	satmssg_PayloadToBase64(13);

}


void
satmssg_BuildMessage3(calendar_date_time_TypeDef * time_p, dosage_config_typeDef * cfg)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;


	// payload type 1 -> GPS Message
	payload.type = 3;

	//payload.bytes[0] = 128;
	//payload.bytes[1] = 2;

	//tmp4_16b  = (uint8_t)time_p->year;
	//tmp4_16b -= 2000;
	//tmp1_8b   = tmp4_16b;
	tmp1_8b  = (uint8_t)time_p->year;
	tmp1_8b  &= 0x7F;
	tmp1_8b <<= 1;
	tmp1_8b  &= 0xFE;

	tmp2_8b   = (uint8_t)time_p->month;
	tmp2_8b  &= 0x0F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x01;

	tmp1_8b  += tmp2_8b;
	// year [6-0] month[3]
	payload.bytes[0] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;

	tmp1_8b  += tmp2_8b;
	// month [2-0] day[4-0]
	payload.bytes[1] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 3;
	tmp1_8b  &= 0xF8;

	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x07;

	// hour[4-0] min[5-3]
	tmp1_8b  += tmp2_8b;
	// hour[4-0] min[5-3]
	payload.bytes[2] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->sec;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x1F;

	//
	tmp1_8b  += tmp2_8b;
	// min[2-0] sec[5-1]
	payload.bytes[3] = tmp1_8b;


	tmp1_8b   = (uint8_t)time_p->sec;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	tmp2_8b   = cfg->mode;
	tmp2_8b  &= 0x07;

	tmp1_8b   += (uint8_t)tmp2_8b;
	// sec[0] mode[2-0]
	payload.bytes[4] = tmp1_8b;

	// Hour0 Min0
	tmp1_8b   = (uint8_t)cfg->fixed[0].hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 3;
	tmp1_8b  &= 0xF8;

	tmp2_8b   = (uint8_t)cfg->fixed[0].min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x07;

	// hour0[4-0] min0[5-3]
	tmp1_8b  += tmp2_8b;
	// hour0[4-0] min0[5-3]
	payload.bytes[5] = tmp1_8b;

	// Min0 Hour1
	tmp1_8b   = (uint8_t)cfg->fixed[0].min;
	tmp1_8b  &= 0x07;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)cfg->fixed[1].hour;
	tmp2_8b  &= 0x1F;

	// min0[2-0] hour1[4-0]
	tmp1_8b  += tmp2_8b;
	// min0[2-0] hour1[4-0]
	payload.bytes[6] = tmp1_8b;

	// Min1 Hour2
	tmp1_8b   = (uint8_t)cfg->fixed[1].min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 2;
	tmp1_8b  &= 0xFC;

	tmp2_8b   = (uint8_t)cfg->fixed[2].hour;
	tmp2_8b  &= 0x1F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x03;

	// min1[5-0] hour2[4-3]
	tmp1_8b  += tmp2_8b;
	// min1[5-0] hour2[4-3]
	payload.bytes[7] = tmp1_8b;

	// Hour2 Min2
	tmp1_8b   = (uint8_t)cfg->fixed[2].hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)cfg->fixed[2].min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x1F;

	// hour2[2-0] min2[5-1]
	tmp1_8b  += tmp2_8b;
	// hour2[2-0] min2[5-1]
	payload.bytes[8] = tmp1_8b;


	// Min2 Hour3 Min3
	tmp1_8b   = (uint8_t)cfg->fixed[2].min;
	tmp1_8b  &= 0x01;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	tmp2_8b   = (uint8_t)cfg->fixed[3].hour;
	tmp2_8b  &= 0x1F;
	tmp2_8b <<= 2;
	tmp2_8b  &= 0x7C;

	// min2[0] hour3[4-0]
	tmp1_8b  += tmp2_8b;
	tmp1_8b  &= 0xFC;

	tmp2_8b   = (uint8_t)cfg->fixed[3].min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 4;
	tmp2_8b  &= 0x03;

	// min2[0] hour3[4-0] min3[5-4]
	tmp1_8b  += tmp2_8b;
	// min2[0] hour3[4-0] min3[5-4]
	payload.bytes[9] = tmp1_8b;


	// Min3 Hour4
	tmp1_8b   = (uint8_t)cfg->fixed[3].min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 4;
	tmp1_8b  &= 0xF0;

	tmp2_8b   = (uint8_t)cfg->fixed[4].hour;
	tmp2_8b  &= 0x1F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x0F;

	// min3[3-0] hour4[4-1]
	tmp1_8b  += tmp2_8b;
	// min3[3-0] hour4[4-1]
	payload.bytes[10] = tmp1_8b;


	// Hour4 Min4 Hour5
	tmp1_8b   = (uint8_t)cfg->fixed[4].hour;
	tmp1_8b  &= 0x01;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	tmp2_8b   = (uint8_t)cfg->fixed[4].min;
	tmp2_8b  &= 0x3F;
	tmp2_8b <<= 1;
	tmp2_8b  &= 0x7E;

	// hour4[0] min4[5-0]
	tmp1_8b  += tmp2_8b;
	tmp1_8b  &= 0xFE;
	// hour4[0] min4[5-0]
	payload.bytes[11] = tmp1_8b;

	// End of String
	payload.bytes[12] = 0x00;
	// End of String
	payload.bytes[13] = 0x00;

	// convert to Base64
	satmssg_PayloadToBase64(12);

}


void
satmssg_BuildMessage4(calendar_date_time_TypeDef * time_p, dosage_config_typeDef * cfg)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;


	// payload type 1 -> GPS Message
	payload.type = 4;

	//payload.bytes[0] = 128;
	//payload.bytes[1] = 2;

	//tmp4_16b  = (uint8_t)time_p->year;
	//tmp4_16b -= 2000;
	//tmp1_8b   = tmp4_16b;
	tmp1_8b  = (uint8_t)time_p->year;
	tmp1_8b  &= 0x7F;
	tmp1_8b <<= 1;
	tmp1_8b  &= 0xFE;

	tmp2_8b   = (uint8_t)time_p->month;
	tmp2_8b  &= 0x0F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x01;

	tmp1_8b  += tmp2_8b;
	// year [6-0] month[3]
	payload.bytes[0] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;

	tmp1_8b  += tmp2_8b;
	// month [2-0] day[4-0]
	payload.bytes[1] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 3;
	tmp1_8b  &= 0xF8;

	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x07;

	// hour[4-0] min[5-3]
	tmp1_8b  += tmp2_8b;
	// hour[4-0] min[5-3]
	payload.bytes[2] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->sec;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x1F;

	//
	tmp1_8b  += tmp2_8b;
	// min[2-0] sec[5-1]
	payload.bytes[3] = tmp1_8b;


	tmp1_8b   = (uint8_t)time_p->sec;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	tmp2_8b   = cfg->mode;
	tmp2_8b  &= 0x07;

	tmp1_8b   += (uint8_t)tmp2_8b;
	// sec[0] mode[2-0]
	payload.bytes[4] = tmp1_8b;


	tmp4_16b   = cfg->period_to_send;
	tmp4_16b  &= 0xFF00;
	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	payload.bytes[5] = (uint8_t)tmp4_16b;

	tmp4_16b  = cfg->period_to_send;
	tmp4_16b &= 0x00FF;

	payload.bytes[6] = (uint8_t)tmp4_16b;

	// End of String
	payload.bytes[7] = 0x00;

	// End of String
	payload.bytes[13] = 0x00;

	// convert to Base64
	satmssg_PayloadToBase64(7);

}




void
satmssg_BuildMessage5(calendar_date_time_TypeDef * time_p, level_pd_typeDef * lvl)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;


	// payload type 5 -> Level Config Message
	payload.type = 5;

	//payload.bytes[0] = 128;
	//payload.bytes[1] = 2;

	//// Year   ////
	//// 6-bits ////
	//tmp4_16b  = (uint8_t)time_p->year;
	//tmp4_16b -= 2000;
	//tmp1_8b   = tmp4_16b;
	tmp1_8b  = (uint8_t)time_p->year;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 2;
	tmp1_8b  &= 0xFC;

	//// Month  ////
	//// 4-bits ////
	tmp2_8b   = (uint8_t)time_p->month;
	tmp2_8b  &= 0x0F;
	tmp2_8b >>= 2;
	tmp2_8b  &= 0x03;

	tmp1_8b  += tmp2_8b;
	// year [6-0] month[3]
	payload.bytes[0] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x03;
	tmp1_8b <<= 6;
	tmp1_8b  &= 0xC0;

	//// Day    ////
	//// 5-bits ////
	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;
	tmp2_8b <<= 1;
	tmp2_8b  &= 0x3E;

	tmp1_8b  += tmp2_8b;

	//// Hour   ////
	//// 5-bits ////
	tmp2_8b   = (uint8_t)time_p->hour;
	tmp2_8b  &= 0x10;
	tmp2_8b >>= 4;
	tmp2_8b  &= 0x01;

	tmp1_8b  += tmp2_8b;
	// month [2-0] day[4-0] hour[5]
	payload.bytes[1] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->hour;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 4;
	tmp1_8b  &= 0xF0;

	//// Min    ////
	//// 6-bits ////
	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 2;
	tmp2_8b  &= 0x0F;

	// hour[3-0] min[5-2]
	tmp1_8b  += tmp2_8b;
	// hour[3-0] min[5-2]
	payload.bytes[2] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x03;
	tmp1_8b <<= 6;
	tmp1_8b  &= 0xC0;

	//// Sec    ////
	//// 6-bits ////
	tmp2_8b   = (uint8_t)time_p->sec;
	tmp2_8b  &= 0x3F;

	//
	tmp1_8b  += tmp2_8b;
	// min[1-0] sec[5-0]
	payload.bytes[3] = tmp1_8b;

	// raw min
	tmp4_16b   = lvl->rawmin;
	tmp4_16b  &= 0xFF00;
	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	payload.bytes[4] = (uint8_t)tmp4_16b;

	tmp4_16b  = lvl->rawmin;
	tmp4_16b &= 0x00FF;

	payload.bytes[5] = (uint8_t)tmp4_16b;

	// raw max
	tmp4_16b   = lvl->rawmax;
	tmp4_16b  &= 0xFF00;
	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	payload.bytes[6] = (uint8_t)tmp4_16b;

	tmp4_16b  = lvl->rawmax;
	tmp4_16b &= 0x00FF;

	payload.bytes[7] = (uint8_t)tmp4_16b;

	// eu min
	tmp3_32b   = lvl->eumin;
	tmp3_32b  &= 0xFF000000;
	tmp3_32b >>= 24;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[8] = (uint8_t)tmp3_32b;

	tmp3_32b   = lvl->eumin;
	tmp3_32b  &= 0x00FF0000;
	tmp3_32b >>= 16;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[9] = (uint8_t)tmp3_32b;

	tmp3_32b   = lvl->eumin;
	tmp3_32b  &= 0x0000FF00;
	tmp3_32b >>= 8;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[10] = (uint8_t)tmp3_32b;

	tmp3_32b   = lvl->eumin;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[11] = (uint8_t)tmp3_32b;


	// eu max
	tmp3_32b   = lvl->eumax;
	tmp3_32b  &= 0xFF000000;
	tmp3_32b >>= 24;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[12] = (uint8_t)tmp3_32b;

	tmp3_32b   = lvl->eumax;
	tmp3_32b  &= 0x00FF0000;
	tmp3_32b >>= 16;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[13] = (uint8_t)tmp3_32b;

	tmp3_32b   = lvl->eumax;
	tmp3_32b  &= 0x0000FF00;
	tmp3_32b >>= 8;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[14] = (uint8_t)tmp3_32b;

	tmp3_32b   = lvl->eumax;
	tmp3_32b  &= 0x000000FF;

	payload.bytes[15] = (uint8_t)tmp3_32b;

	// End of String
	payload.bytes[16] = 0x00;

	// convert to Base64
	satmssg_PayloadToBase64(16);

}



void
satmssg_BuildMessage6(calendar_date_time_TypeDef * time_p)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;


	// payload type 6 -> Show inputs Message
	payload.type = 6;


	//payload.bytes[0] = 128;
	//payload.bytes[1] = 2;

	//tmp4_16b  = (uint8_t)time_p->year;
	//tmp4_16b -= 2000;
	//tmp1_8b   = tmp4_16b;
	tmp1_8b  = (uint8_t)time_p->year;
	tmp1_8b  &= 0x7F;
	tmp1_8b <<= 1;
	tmp1_8b  &= 0xFE;

	tmp2_8b   = (uint8_t)time_p->month;
	tmp2_8b  &= 0x0F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x01;

	tmp1_8b  += tmp2_8b;
	// year [6-0] month[3]
	payload.bytes[0] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;

	tmp1_8b  += tmp2_8b;
	// month [2-0] day[4-0]
	payload.bytes[1] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 3;
	tmp1_8b  &= 0xF8;

	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x07;

	// hour[4-0] min[5-3]
	tmp1_8b  += tmp2_8b;
	// hour[4-0] min[5-3]
	payload.bytes[2] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->sec;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x1F;

	//
	tmp1_8b  += tmp2_8b;
	// min[2-0] sec[5-1]
	payload.bytes[3] = tmp1_8b;


	tmp1_8b   = (uint8_t)time_p->sec;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	// Digital Inputs
	tmp2_8b   = hw_di_GetDIs();
	tmp2_8b  &= 0x7F;
	//
	tmp1_8b  += tmp2_8b;
	// sec[0] status[6-0]
	payload.bytes[4] = tmp1_8b;

	// ADC_0
	tmp4_16b = analog_AdjustValue(0);

	// Low Nibble
	tmp2_8b = (uint8_t)tmp4_16b;

	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	tmp1_8b  = tmp4_16b;

	// adc[15-8]
	payload.bytes[5] = (uint8_t) tmp1_8b;
	// adc[7-0]
	payload.bytes[6] = (uint8_t) tmp2_8b;


	// ADC_1
	tmp4_16b = analog_AdjustValue(1);

	// Low Nibble
	tmp2_8b = (uint8_t)tmp4_16b;

	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	tmp1_8b  = tmp4_16b;

	// adc[15-8]
	payload.bytes[7] = (uint8_t) tmp1_8b;
	// adc[7-0]
	payload.bytes[8] = (uint8_t) tmp2_8b;

	// ADC_2
	tmp4_16b = analog_AdjustValue(2);

	// Low Nibble
	tmp2_8b = (uint8_t)tmp4_16b;

	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	tmp1_8b  = tmp4_16b;

	// adc[15-8]
	payload.bytes[9] = (uint8_t) tmp1_8b;
	// adc[7-0]
	payload.bytes[10] = (uint8_t) tmp2_8b;


	// ADC_3
	tmp4_16b = analog_AdjustValue(3);

	// Low Nibble
	tmp2_8b = (uint8_t)tmp4_16b;

	tmp4_16b >>= 8;
	tmp4_16b  &= 0x00FF;

	tmp1_8b  = tmp4_16b;

	// adc[15-8]
	payload.bytes[11] = (uint8_t) tmp1_8b;
	// adc[7-0]
	payload.bytes[12] = (uint8_t) tmp2_8b;

	// End of String
	payload.bytes[13] = 0x00;

	// convert to Base64
	satmssg_PayloadToBase64(13);

}



void
satmssg_BuildMessage7(calendar_date_time_TypeDef * time_p, char * version)
{
 uint8_t tmp1_8b;
 uint8_t tmp2_8b;
uint32_t tmp3_32b;
uint16_t tmp4_16b;
 uint8_t * ptr;

	// payload type 6 -> Show inputs Message
	payload.type = 7;

	//payload.bytes[0] = 128;
	//payload.bytes[1] = 2;

	//tmp4_16b  = (uint8_t)time_p->year;
	//tmp4_16b -= 2000;
	//tmp1_8b   = tmp4_16b;
	tmp1_8b  = (uint8_t)time_p->year;
	tmp1_8b  &= 0x7F;
	tmp1_8b <<= 1;
	tmp1_8b  &= 0xFE;

	tmp2_8b   = (uint8_t)time_p->month;
	tmp2_8b  &= 0x0F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x01;

	tmp1_8b  += tmp2_8b;
	// year [6-0] month[3]
	payload.bytes[0] = tmp1_8b;

	tmp1_8b   = (uint8_t)time_p->month;
	tmp1_8b  &= 0x0F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->day;
	tmp2_8b  &= 0x1F;

	tmp1_8b  += tmp2_8b;
	// month [2-0] day[4-0]
	payload.bytes[1] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->hour;
	tmp1_8b  &= 0x1F;
	tmp1_8b <<= 3;
	tmp1_8b  &= 0xF8;

	tmp2_8b   = (uint8_t)time_p->min;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 3;
	tmp2_8b  &= 0x07;

	// hour[4-0] min[5-3]
	tmp1_8b  += tmp2_8b;
	// hour[4-0] min[5-3]
	payload.bytes[2] = tmp1_8b;

	//
	tmp1_8b   = (uint8_t)time_p->min;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 5;
	tmp1_8b  &= 0xE0;

	tmp2_8b   = (uint8_t)time_p->sec;
	tmp2_8b  &= 0x3F;
	tmp2_8b >>= 1;
	tmp2_8b  &= 0x1F;

	//
	tmp1_8b  += tmp2_8b;
	// min[2-0] sec[5-1]
	payload.bytes[3] = tmp1_8b;


	tmp1_8b   = (uint8_t)time_p->sec;
	tmp1_8b  &= 0x3F;
	tmp1_8b <<= 7;
	tmp1_8b  &= 0x80;

	// sec[0] status[6-0]
	payload.bytes[4] = tmp1_8b;

	// version
	payload.bytes[5]  = (uint8_t) version[0];
	payload.bytes[6]  = (uint8_t) version[1];
	payload.bytes[7]  = (uint8_t) version[2];
	payload.bytes[8]  = (uint8_t) version[3];
	payload.bytes[9]  = (uint8_t) version[4];
	payload.bytes[10] = (uint8_t) version[5];
	payload.bytes[11] = (uint8_t) version[6];
	payload.bytes[12] = (uint8_t) version[7];

	// End of String
	payload.bytes[13] = 0x00;

	// convert to Base64
	satmssg_PayloadToBase64(13);

}






int32_t
satmssg_FromMobileSend(void)
{

	if((next_mssg < 8)&&(dosage_mssg[next_mssg].status == MSSG_READY)){

		// Print Payload
		// for(i=0;i<15;i++){
			// print
		//	printf(" %02x",payload.bytes[i]);
		//	}
		/*
		// print
		printf("\r\n%s",payload.base64);

		if(payload.type == 1){
			satio_FromMobileSend(number,1,payload.base64);
			}
		if(payload.type == 2){
			satio_FromMobileSend(number,2,payload.base64);
			}
		if(payload.type == 3){
			satio_FromMobileSend(number,3,payload.base64);
			}
		if(payload.type == 4){
			satio_FromMobileSend(number,4,payload.base64);
			}
		*/

		#ifdef _MSSG_PRINT_
		 printf("\r\n%s",dosage_mssg[next_mssg].base64);
		#endif

		if(dosage_mssg[next_mssg].type == 1){
			satio_FromMobileSend(dosage_mssg[next_mssg].name,1,dosage_mssg[next_mssg].base64);
			dosage_mssg[next_mssg].status = MSSG_SENT;
			}
		if(dosage_mssg[next_mssg].type == 2){
			satio_FromMobileSend(dosage_mssg[next_mssg].name,2,dosage_mssg[next_mssg].base64);
			dosage_mssg[next_mssg].status = MSSG_SENT;
			}
		if(dosage_mssg[next_mssg].type == 3){
			satio_FromMobileSend(dosage_mssg[next_mssg].name,3,dosage_mssg[next_mssg].base64);
			dosage_mssg[next_mssg].status = MSSG_SENT;
			}
		if(dosage_mssg[next_mssg].type == 4){
			satio_FromMobileSend(dosage_mssg[next_mssg].name,4,dosage_mssg[next_mssg].base64);
			dosage_mssg[next_mssg].status = MSSG_SENT;
			}
		if(dosage_mssg[next_mssg].type == 5){
			// Be careful only for debug purposes 7 was the number
			satio_FromMobileSend(dosage_mssg[next_mssg].name,5,dosage_mssg[next_mssg].base64);
			dosage_mssg[next_mssg].status = MSSG_SENT;
			}
		if(dosage_mssg[next_mssg].type == 6){
			satio_FromMobileSend(dosage_mssg[next_mssg].name,6,dosage_mssg[next_mssg].base64);
			dosage_mssg[next_mssg].status = MSSG_SENT;
			}
		if(dosage_mssg[next_mssg].type == 7){
			satio_FromMobileSend(dosage_mssg[next_mssg].name,7,dosage_mssg[next_mssg].base64);
			dosage_mssg[next_mssg].status = MSSG_SENT;
			}

		return(1);

	}else{
		return(-1);
	}

}
