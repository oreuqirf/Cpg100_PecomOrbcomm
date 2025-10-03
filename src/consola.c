/**
  ******************************************************************************
  * @file    consola.c
  * @author  FRiq
  * @version R3.0
  * @date    05/02/2011
  * @brief   Puerto de consola con 
  *          Protocolo Ascii Apto para Descargar Archivo Logger via puerto serie
  ******************************************************************************     
  * <h2><center>&copy; COPYRIGHT ISINGSA </center></h2>
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h> 
#include <string.h> 
#include <ctype.h>
#include <stdlib.h>

#include "calendar.h"

#include "analog.h"
#include "ao.h"

#include "hispeed.h"

//#include "dbase.h"
// #include "dbasetable.h"
#include "configuration.h"
// #include "mdbslv.h"
// #include "mdbsslv.h"

#include "level.h"
#include "satellite.h"
#include "dosage.h"

// #include "timestamp.h"
// #include "gps.h"

/* Private typedef -----------------------------------------------------------*/

/* Private define ------------------------------------------------------------*/

#define _CONSOLA_XPRINT_

/*
 * VT100 characters definitions
 * representation OCTAL
NUL	000	Ignored on input (not stored in input buffer; see full duplex protocol).
ENQ	005	Transmit answerback message.
BEL	007	Sound bell tone from keyboard.
BS	010	Move the cursor to the left one character position, unless it is at the left margin, in which case no action occurs.
HT	011	Move the cursor to the next tab stop, or to the right margin if no further tab stops are present on the line.
LF	012	This code causes a line feed or a new line operation. (See new line mode).
VT	013	Interpreted as LF.
FF	014	Interpreted as LF.
CR	015	Move cursor to the left margin on the current line.
SO	016	Invoke G1 character set, as designated by SCS control sequence.
SI	017	Select G0 character set, as selected by ESC ( sequence.
XON	021	Causes terminal to resume transmission.
XOFF	023	Causes terminal to stop transmitted all codes except XOFF and XON.
CAN	030	If sent during a control sequence, the sequence is immediately terminated and not executed. It also causes the error character to be displayed.
SUB	032	Interpreted as CAN.
ESC	033	Invokes a control sequence.
DEL	177	Ignored on input (not stored in input buffer).
*/

#define BEL_byte 0x07
#define BS_byte  0x08
#define LF_byte  0x0A
#define CR_byte  0x0D
#define ESC_byte 0x1B

/* Private macro -------------------------------------------------------------*/

/* Private typedef   ---------------------------------------------------------*/

typedef struct {
	unsigned char * ptr;
	unsigned char buffer[64];
	unsigned char rxbyte;
	boolean flag;
}console_TypeDef;

typedef enum {

	MAIN_menu = 1,
	MAIN_selection = 2,
	FIRMWARE_menu = 3,
	FIRMWARE_selection = 4,
	IO_menu = 5,
	IO_selection = 6,
	RTC_menu = 7,
	RTC_selection = 8,

	IO_SAVE_selection = 9,
	IO_MANUFACTURER_selection = 10,

	IO_DI_menu = 20,
	IO_DI_selection = 21,
	IO_PI_menu = 22,
	IO_PI_selection = 23,
	IO_DO_menu = 24,
	IO_DO_selection = 25,
	IO_AI_menu = 26,
	IO_AI_selection = 27,
	IO_AO_menu = 28,
	IO_AO_selection = 29,

	RTC_DATE_TIME_EDITION_menu = 30,
	RTC_DATE_TIME_EDITION_selection = 31,

	IO_DO_EDITION_menu = 50,
	IO_DO_EDITION_selection = 51,
	IO_AI_EDITION_menu = 52,
	IO_AI_EDITION_selection = 53,
	IO_AO_EDITION_menu = 54,
	IO_AO_EDITION_selection = 55,
	IO_PI_EDITION_menu = 56,
	IO_PI_EDITION_selection = 57,
	IO_PI_ACC_EDITION_menu = 58,

	IO_PARAM_EDITION_menu = 60,
	IO_PARAM_EDITION_selection = 61,
	IO_FLOAT_PARAM_EDITION_menu = 62,
	IO_FLOAT_PARAM_EDITION_selection = 63,
	IO_INTEGER_EDITION_menu = 64,
	IO_INTEGER_EDITION_selection = 65,

	DIAGNOSTIC_menu = 70,
	DIAGNOSTIC_selection = 71,
	MODBUS_ID_edition = 72,
	MODBUS_DIAGNOSTIC_selection = 73,
	GPRS_DIAGNOSTIC_selection = 74,

	CONFIGURATION_menu = 80,
	CONFIGURATION_selection = 81,
	CONFIGURATION_FACTORY_menu = 82,
	CONFIGURATION_FACTORY_selection = 83,
	CONFIG_PARAM_EDITION_menu = 84,
	CONFIG_PARAM_EDITION_submenu = 85,
	CONFIG_PARAM_EDITION_selection = 86,
	CONFIGURATION_MODBUS_ID_menu = 87,
	CONFIGURATION_MODBUS_ID_selection = 88,
	CONFIGURATION_MODBUS_ID_edition = 89,

	ASCII_EDITION_menu = 90,
	ASCII_EDITION_selection = 91,

	LEVEL_menu = 100,
	LEVEL_selection = 101,
	LEVEL_SAVE_selection = 102,
	LEVEL_ULTRA_menu = 103,
	LEVEL_ULTRA_selection = 104,
	LEVEL_PRESSURE_menu = 105,
	LEVEL_PRESSURE_selection = 106,

	MODEM_menu = 120,
	MODEM_selection = 121,

	MODEMCFG_menu        = 130,
	MODEMCFG_selection   = 131,
	MODEMFIXED_selection = 132,
	MODEMFIXED_edition   = 133,
	MODEMSAVE_selection  = 134,

	LOGOUT_selection     = 140,

}menus_Enum;


typedef struct {
	menus_Enum state;
	menus_Enum retstate;
	uint32_t   selected_option;
	uint32_t   tenth;
	uint32_t   old_tenth;
	uint32_t   delta_t;
	uint32_t   old_timeout;
	uint32_t   timeout;
	uint32_t   param_index;
	uint32_t   param_value;
	uint32_t   param_value_1;
	uint32_t   param_value_2;
	uint32_t   * param32_p;
	int16_t    * param16_p;
	int16_t    param16_value;
	float      float_param_value;
	float      * float_param_p;
	char	   ascii_param_1[32];
	char	   ascii_param_2[32];
	char	   ascii_param_3[32];
	char	   * ascii_param_p;
	char       strng[64];
	boolean    rxflag;
	boolean    debug_flag;
	}menus_TypeDef;


/* Private macro -------------------------------------------------------------*/

/* Private variables ---------------------------------------------------------*/

unsigned char * ptr;
unsigned char * ptr1;
unsigned char AsciiBuffer[64];

console_TypeDef console_m;
menus_TypeDef menumachine;


/* Private function prototypes -----------------------------------------------*/
void sprintf_Float(char * buffer, float f, int digits);
void main_WelcomeMessage(void);

/* Private functions ---------------------------------------------------------*/


/*
 * @brief  Inicializacion maquina de decodificacion de comandos ascii
 * @param  None
 * @retval None
 */
void
console_RxMachineInit(void)
{
	console_m.ptr = console_m.buffer;

	#ifdef _CONSOLE_PRINT_
		printf("\r\nCONSOLE INIT");
	#endif
}


/**
  * @brief  Maquina decodificadora de comandos por consola
  * @param  None
  * @retval None
  */
boolean
console_RxMachine(char * strng)
{
	// read rx character from comm1
	console_m.flag = hw_usart_ReadByteFromUART1(COM1,&console_m.rxbyte);
	// console_m.flag = hw_usart_IsRx3BufferBusy();
	// new character
	if(console_m.flag==TRUE){
		// console_m.rxbyte = hw_usart_ReadByteFromUART3();
		// end of string ?
		if(console_m.rxbyte==CR_byte){
			// Enter Key pressed, may be a new command
			*console_m.ptr = '\0';
			// reset pointer to command buffer
			console_m.ptr  = console_m.buffer;
			// copy string
			strcpy(strng,(const char *)console_m.buffer);
			// success
			return(TRUE);
			}
		if(console_m.rxbyte==LF_byte){
			// string incomplete
			return(FALSE);
			}
		if((console_m.rxbyte!=CR_byte)||(console_m.rxbyte!=LF_byte)){
			// Enter key not pressed yet
			*console_m.ptr++ = console_m.rxbyte;
			// string incomplete
			return(FALSE);
			}
		}// true
	// string incomplete
	return(FALSE);
}



/*---------------------------------------------------------------------------*/


void
console_ClearScreen(void)
{
	printf("%c[2J",ESC_byte);
}

void
console_CursorPosition(uint32_t file, uint32_t column)
{
	// ESC [ Pn ; Pn H
	printf("%c[%d;%dH",ESC_byte,(int)file,(int)column);
}

/*---------------------------------------------------------------------------*/


/*
 * @brief  Convierte un string con la representacion
 *         de un numero en formato hexadecimal -->
 *         en un numero binario
 *         El string no puede ser superior a cuatro digitos
 * @param  puntero al Ascii con el numero en formato hexadecimal
 * @retval binario
 *
 */
uint32_t
console_AsciiToHexa(char * ptr)
{
uint32_t i;
uint8_t  bindigit;
uint32_t binvalue;

	#ifdef _CONSOLE_PRINT_
	 printf("\r\nAsciiToHexa %s",ptr);
	#endif

	i = 0;
	bindigit = 0;
	binvalue = 0;
	// Avanza hasta encontrar el caracter ascii NULO
	while((*ptr != CR_byte)&&(i < 4)&&(*ptr != '\0')){
		// digito ascii de 0 a 9
		if((*ptr > 0x2F)&&(*ptr < 0x3A)){
			bindigit = *ptr - '0';
    		}
		// digito 10 a 15 minuscula
		if((*ptr > 0x60) &&(*ptr < 0x67)){
			bindigit = *ptr - 'a' + 10;
			}
		// digito 10 a 15 mayuscula
		if((*ptr > 0x40) && (*ptr < 0x47)){
			bindigit = *ptr - 'A' + 10;
			}
		// comienzo del numero
		if(*ptr == 'x'){
			i = 0;
			bindigit = 0;
			binvalue = 0;
			}
		// nuevo digito
		binvalue <<= 4;
		binvalue += bindigit;
		// proximo digito
		bindigit = 0;
		i++;
		ptr++;
		}

	#ifdef _CONSOLE_PRINT_
	 printf("\r\n Bin 0x%x",(unsigned int)binvalue);
	#endif

	// devuelve binario
	return(binvalue);
}

/**
  * @brief  Read Ascii value and return binary value
  * @param  Ascii pointer with numeric value
  * @retval None
  */
uint32_t
console_AsciiValueToBinay(unsigned char * ptr)
{
char     ascii[8];
char *   ascii_ptr;
uint32_t binary;
uint32_t i;

		#ifdef _CONSOLE_PRINT_
		 printf("\r\nAscii Value %s",ptr);
		#endif
		// pointer
		ascii_ptr = ascii;
		// character counter
		i=0;
		// Forward one position and store character until end of string or ASCII character ' '  ','  ';' 0x0D 0x0A
		while((*ptr!=' ')&&(*ptr!=',')&&(*ptr!=';')&&(*ptr!=0x0D)&&(*ptr!=0x0A)&&(i<8)){
            *ascii_ptr++ = *ptr++;
            i++;
			}
		// end of string
	    *ascii_ptr = '\0';
		// value
		binary = console_AsciiToHexa(ascii);
		#ifdef _CONSOLE_PRINT_
		 printf("\r\nBinary Value %d",(int)binary);
		#endif
		// binary value
		return(binary);
}


/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/


void
console_RTCMenu(void)
{
calendar_date_time_TypeDef console_date;
calendar_date_time_TypeDef console_time;

	console_ClearScreen();
	console_CursorPosition(1,1);

	printf("\r\n\tMenu Reloj Calendario");
	printf("\r\n\r\n\t 1.Fecha");
	calendar_GetDateAndTime(&console_date);
	printf(" %02d/%02d/%02d",(int)console_date.year,(int)console_date.month,(int)console_date.day);
	printf("\r\n\t 2.Hora ");
	calendar_GetDateAndTime(&console_time);
	printf(" %02d:%02d:%02d",(int)console_time.hour,(int)console_time.min,(int)console_time.sec);
	printf("\r\n\t 3.Posix ");
	printf(" %d",(int)hw_rtc_ReturnPOSIXTime());
	printf("\r\n\t Seleccion: ");

}

void
console_DateAndTimeEditionMenu(void)
{
calendar_date_time_TypeDef console_time;

	console_ClearScreen();
	console_CursorPosition(1,1);

	printf("\r\n\tAjuste Reloj Calendario");
	calendar_GetDateAndTime(&console_time);
	printf("\r\n\r\n\tFecha %02d/%02d/%02d",(int)console_time.year,(int)console_time.month,(int)console_time.day);
	printf("\r\n\tHora %02d:%02d:%02d",(int)console_time.hour,(int)console_time.min,(int)console_time.sec);
	printf("\r\n\tIngrese YYYY/MM/DD-HH:MM:SS ");
}


/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/





/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/


void
console_IOMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Entradas / Salidas");
	printf("\r\n\r\n\t1.Entradas Digitales");
	printf("\r\n\t2.Entradas de Pulsos");
	printf("\r\n\t3.Salidas Digitales");
	printf("\r\n\t4.Entradas Analogicas");
	printf("\r\n\t5.Salidas Analogicas");
	printf("\r\n\t6.Salvar Config");
	printf("\r\n\t7.Fabricante Config");
	printf("\r\n\n\t  Seleccion:");
}

void
console_IOSavedMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tEntradas/Salidas");
	printf("\r\n\n\tConfiguracion Guardada");
}

void
console_IOManufacturerMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tEntradas/Salidas");
	printf("\r\n\n\tConfiguracion Fabricante");
}


void
console_IODIMenu(void)
{
uint32_t i;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Entradas Digitales");

	printf("\r\n\r\n\tDigital  ");
	for(i=0;i<4;i++){
		printf("DI%d-",(int)i);
		}
	printf("\r\n\tDigital  ");
	for(i=0;i<4;i++){
		printf("  %d-",(int)hw_di_GetDI(i));
		}
}




void
console_IOPIMenu(void)
{
uint32_t i;
hispeed_TypeDef * hispeed_p;
char bufferf[32];
float tmpf;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tENTRADAS DE PULSOS");
	printf("\r\n\r\n\tPIn");
	for(i=0;i<4;i++){
		printf("\tPI%d",(int)i);
		}
	printf("\r\n\tFrec");
	for(i=0;i<4;i++){
		printf("\t%05d",(int)hw_extint_GetFrequency(i));
		}
	printf("\r\n\tFlow");
	for(i=0;i<4;i++){
		tmpf = hispeed_GetFlow(i);
		sprintf_Float(bufferf,tmpf,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tAcc");
	for(i=0;i<4;i++){
		printf("\t%05d",(int)hw_extint_GetAccum(i));
		}
	printf("\r\n\tVol");
	for(i=0;i<4;i++){
		tmpf = hispeed_GetVolume(i);
		sprintf_Float(bufferf,tmpf,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tKt");
	for(i=0;i<4;i++){
		hispeed_p = hispeed_GetPointer(i);
		sprintf_Float(bufferf,hispeed_p->Kt,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tKv");
	for(i=0;i<4;i++){
		hispeed_p = hispeed_GetPointer(i);
		sprintf_Float(bufferf,hispeed_p->Kv,3);
		printf("\t%s",bufferf);
		}

	printf("\r\n\tSetLO");
	for(i=0;i<4;i++){
		hispeed_p = hispeed_GetPointer(i);
		sprintf_Float(bufferf,hispeed_p->setpointLO,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tSetHI");
	for(i=0;i<4;i++){
		hispeed_p = hispeed_GetPointer(i);
		sprintf_Float(bufferf,hispeed_p->setpointHI,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tdeadB");
	for(i=0;i<4;i++){
		hispeed_p = hispeed_GetPointer(i);
		sprintf_Float(bufferf,hispeed_p->deadband,3);
		printf("\t%s",bufferf);
		}

	printf("\r\n\n\tSeleccion: ");

}



void
console_IOPIEditionMenu(uint32_t indxi)
{
hispeed_TypeDef * hispeed_p;
char asciif[16];

	console_ClearScreen();
	console_CursorPosition(1,1);

	printf("\r\n\tENTRADA DE PULSOS %d",(int)indxi);

	hispeed_p = hispeed_GetPointer(indxi);
	sprintf_Float(asciif,hispeed_p->flow,3);
	printf("\r\n\r\n\t  Flow\t%s",asciif);
	printf("\r\n\t  Frec\t%05d",(int)hw_extint_GetFrequency(indxi));
	sprintf_Float(asciif,hispeed_p->volume,3);
	printf("\r\n\t  Vol\t%s",asciif);
	printf("\r\n\t1.Acc\t%05d",(int)hw_extint_GetAccum(indxi));
	sprintf_Float(asciif,hispeed_p->Kt,3);
	printf("\r\n\t2.Kt\t%s",asciif);
	sprintf_Float(asciif,hispeed_p->Kv,3);
	printf("\r\n\t3.Kv\t%s",asciif);
	sprintf_Float(asciif,hispeed_p->setpointLO,3);
	printf("\r\n\t4.SetLO\t%s",asciif);
	sprintf_Float(asciif,hispeed_p->setpointHI,3);
	printf("\r\n\t5.SetHI\t%s",asciif);
	sprintf_Float(asciif,hispeed_p->deadband,3);
	printf("\r\n\t6.DeadB\t%s",asciif);

	printf("\r\n\n\t  Seleccion: ");

}




void
console_IODOMenu(void)
{
uint32_t i;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Salidas Digitales");

	printf("\r\n\r\n\tDigital  ");
	for(i=0;i<4;i++){
		printf("Do%d-",(int)i);
		}
	printf("\r\n\tDigital  ");
	for(i=0;i<4;i++){
		printf("  %d-",(int)hw_do_GetDO(i));
		}
}


void
console_IODOChangeValue(uint32_t param)
{
uint32_t console_do;

	console_do = hw_do_GetDO(param);
	if(console_do){
		hw_do_SetDO(param,0);
	}else{
		hw_do_SetDO(param,1);
	}
}


void
console_IOAIMenu(void)
{
uint32_t i;
AI_TypeDef * analog_p;
char bufferf[16];
float tmpf;

	console_ClearScreen();
	console_CursorPosition(1,1);

	printf("\r\n\tENTRADAS ANALOGICAS");
	printf("\r\n\r\n\tAIn");
	for(i=0;i<5;i++){
		printf("\tAI%d",(int)i);
		}
	printf("\r\n\tRaw");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		printf("\t%d",(int)analog_p->mean_value);
		}
	printf("\r\n\tRawMin");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		printf("\t%d",(int)analog_p->rawmin);
		}
	printf("\r\n\tRawMax");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		printf("\t%d",(int)analog_p->rawmax);
		}
	printf("\r\n\tRawAdj");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		printf("\t%d",(int)analog_p->adj_value);
		}
	printf("\r\n\tEu");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		sprintf_Float(bufferf,analog_p->eu_value,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tEuMin");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		sprintf_Float(bufferf,analog_p->eumin,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tEuMax");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		sprintf_Float(bufferf,analog_p->eumax,3);
		printf("\t%s",bufferf);
		}
	/*
	printf("\r\n\tSetLO");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		sprintf_Float(bufferf,analog_p->setpointLO,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tSetHI");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		sprintf_Float(bufferf,analog_p->setpointHI,3);
		printf("\t%s",bufferf);
		}
	printf("\r\n\tDeadB");
	for(i=0;i<5;i++){
		analog_p = analog_GetPointer(i);
		sprintf_Float(bufferf,analog_p->deadband,3);
		printf("\t%s",bufferf);
		}
	 */
}


void
console_IOAOMenu(void)
{
uint32_t i;
AO_TypeDef * analog_p;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Salidas Analogicas");

	printf("\r\n\r\n\tAO - Raw - Rawmin - RawMax - Adj");
	for(i=0;i<1;i++){
		analog_p = ao_GetPointer(i);
		printf("\r\n\t%d - %d - %d - %d - %d",(int)i,(int)analog_p->Raw,(int)analog_p->Rawmin,(int)analog_p->RawMax,(int)analog_p->Adj);
		}

}


void
console_IOAIEditionMenu(uint32_t indxi)
{
AI_TypeDef * analog_p;
char asciif[16];

	console_ClearScreen();
	console_CursorPosition(1,1);

	printf("\r\n\tENTRADA ANALOGICA %d",(int)indxi);

	analog_p = analog_GetPointer(indxi);

	printf("\r\n\r\n\t  Raw\t%05d",(int)analog_p->mean_value);
	printf("\r\n\t  Adj\t%05d",(int)analog_p->adj_value);
	sprintf_Float(asciif,analog_p->eu_value,3);
	printf("\r\n\t  Eu\t%s",asciif);
	printf("\r\n\t1.Rawmin\t%05d",(int)analog_p->rawmin);
	printf("\r\n\t2.RawMax\t%05d",(int)analog_p->rawmax);
	sprintf_Float(asciif,analog_p->eumin,3);
	printf("\r\n\t3.EuMin\t%s",asciif);
	sprintf_Float(asciif,analog_p->eumax,3);
	printf("\r\n\t4.EuMax\t%s",asciif);
	/*
	sprintf_Float(asciif,analog_p->setpointLO,3);
	printf("\r\n\t5.SetLO\t%s",asciif);
	sprintf_Float(asciif,analog_p->setpointHI,3);
	printf("\r\n\t6.SetHI\t%s",asciif);
	sprintf_Float(asciif,analog_p->deadband,3);
	printf("\r\n\t7.DeadB\t%s",asciif);
	*/

	printf("\r\n\n\t  Seleccion: ");

}


void
console_IOAOEditionMenu(uint32_t indxo)
{
AO_TypeDef * analog_p;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Salida Analogica");

	analog_p = ao_GetPointer(indxo);

	printf("\r\n\r\n\t1.AO %d",(int)indxo);
	printf("\r\n\t2.Raw %d",(int)analog_p->Raw);
	printf("\r\n\t3.Rawmin %d",(int)analog_p->Rawmin);
	printf("\r\n\t4.RawMax %d",(int)analog_p->RawMax);
	printf("\r\n\t5.Adj %d",(int)analog_p->Adj);
	printf("\r\n\tSeleccion: ");
}

/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/


void
console_IOIntegerEditionMenu(int16_t * param_p)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Edicion Parametro");
	printf("\r\n\r\n\t Valor Actual %d",(int)*param_p);
	printf("\r\n\t Ingrese nuevo valor: ");
}


void
console_IOParamEditionMenu(uint32_t * param_p)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Edicion Parametro");
	printf("\r\n\r\n\t Valor Actual %d",(int)*param_p);
	printf("\r\n\t Ingrese nuevo valor: ");
}

void
console_IOFloatParamEditionMenu(char * ascii_float)
{

	console_ClearScreen();
	console_CursorPosition(1,1);

	printf("\r\n\tEDICION PARAMETRO");
	printf("\r\n\r\n\t Valor Actual %s",ascii_float);
	printf("\r\n\n\t Ingrese nuevo valor: ");

}

void
console_ConfigParamEditionMenu(uint32_t param)
{
uint32_t value;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Edicion Parametro");
//	value = GetdBaseInt(ZONA_V,param);
	printf("\r\n\r\n\t Direccion %d Valor %d",(int)param,(int)value);
	printf("\r\n\t Ingrese nuevo valor: ");
}

void
console_AsciiEditionMenu(char * ascii_p)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Edicion Ascii");
	printf("\r\n\r\n\t Valor Actual %s",ascii_p);
	printf("\r\n\t Ingrese nuevo valor: ");
}



/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/

// Diagnostic
void
console_DiagnosticMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu Estadisticas");

	// mdbsslv_ShowPerformance2();
	//gprs_ShowPerformance3();
	// mdbsslv_ShowPerformance3();
	// mdbsslv_ShowPerformance4();

	// printf("\r\n\r\n\t1.Nr Dispositivo %d",(int)mdbsslv_GetModBusID());
	printf("\r\n\t2.Trafico COMM2 ");
	// printf("\r\n\t3.Trafico GPRS ");
	printf("\r\n\t3.Diagnostico COMM3 ");
	// printf("\r\n\t4.Trafico COMM4 ");
	printf("\r\n\t  Seleccion: ");

}


/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/


void
console_ModbusConfigurationMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu MODBUS");

	printf("\r\n\n\t1.Listar ");
	printf("\r\n\t2.Guardar ");
	printf("\r\n\t3.Recuperar ");
	printf("\r\n\t4.Recuperar Fabrica ");
	printf("\r\n\t5.Nro Dispositivo ");
	printf("\r\n\n\t  Seleccion: ");
}

void
console_ListConfig(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tRegistros MODBUS\r\n ");
	// void dbasetable_ShowConfig(void);
	// dbasetable_ShowConfig();
}

void
console_SaveConfig(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tConfiguracion MODBUS Guardada");
	// config_SaveModbusConfiguration();
}

void
console_RestoreConfig(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tConfiguracion MODBUS Recuperada");
	// config_RestoreModbusConfiguration();
	// dbasetable_Download();
}

void
console_FactoryConfig(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tConfiguracion MODBUS de Fabrica");
	// dbasetable_SetManufacturerConfig();
	// dbasetable_Upload();
	// config_SaveModbusConfiguration();
}



void
console_ModBusIDMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMODBUS ID");
	// printf("\r\n\n\t1.Nr Dispositivo %d",(int)mdbsslv_GetModBusID());
	printf("\r\n\n\t  Seleccion: ");
}


void
console_ModBusIDEditionMenu(void)
{
uint32_t idvalue;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tEDICION NUMERO DE DISPOSITIVO");
	// idvalue = mdbsslv_GetModBusID();
	printf("\r\n\n\t Valor Actual %d",(int)idvalue);
	printf("\r\n\t Ingrese nuevo valor: ");

}




/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/

void
console_LevelMenu(void)
{
calendar_date_time_TypeDef time_s;
int32_t tmp;
level_pd_typeDef * lvl_pd_p;
temp_pd_typeDef * tmp_pd_p;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu NIVEL");

	tmp = level_GetAverage();
	printf("\r\n\n\t -Ultrasonico: %d [mm]",(int)tmp);

	tmp = level_GetTemperature();
	printf("\r\n\t  Temperatura: %d [C]",(int)tmp);

    level_GetTimeStamp(&time_s);
	printf("\r\n\t  TimeStamp: %d/%02d/%02d %d:%02d:%02d ",
			(int)time_s.year,(int)time_s.month,(int)time_s.day,
			(int)time_s.hour,(int)time_s.min,(int)time_s.sec);


	lvl_pd_p = level_pd_GetLevelPtr();
	printf("\r\n\n\t -P.Diferencial: %d [mm]",(int)lvl_pd_p->eu);

	tmp_pd_p = temp_pd_GetTempPtr();
	printf("\r\n\t  Temp Fluido: %d [C]",(int)tmp_pd_p->eu);

	tmp_pd_p = temp_sensor_GetTempPtr();
	printf("\r\n\t  Temp Sensor: %d [C]",(int)tmp_pd_p->eu);

	printf("\r\n\n\t1.Configuracion Ultrasonico");
	printf("\r\n\t2.Configuracion P.Diferencial");

	printf("\r\n\n\t  Seleccion: ");
}



void
console_UltrasonicLevelMenu(void)
{
int32_t tmp;
calendar_date_time_TypeDef time_s;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu NIVEL ULTRASONICO");

	tmp = level_GetLevel();
	printf("\r\n\n\t  Instantaneo: %d [mm]",(int)tmp);
	tmp = level_GetAverage();
	printf("\r\n\t  Promedio: %d [mm]",(int)tmp);
	tmp = level_GetTemperature();
	printf("\r\n\t  Temperatura: %d [C]",(int)tmp);
    level_GetTimeStamp(&time_s);
	printf("\r\n\t  TimeStamp: %d/%02d/%02d %d:%02d:%02d ",
			(int)time_s.year,(int)time_s.month,(int)time_s.day,
			(int)time_s.hour,(int)time_s.min,(int)time_s.sec);

	tmp = level_GetLevelZero();
	printf("\r\n\n\t1.Cero: %d [mm]",(int)tmp);
	printf("\r\n\t2.Guardar ");

	printf("\r\n\n\t  Seleccion: ");

}


void
console_DiffPressureLevelMenu(void)
{
level_pd_typeDef * lvl_pd_p;
temp_pd_typeDef * tmp_pd_p;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu NIVEL P.DIFERENCIAL");

	lvl_pd_p = level_pd_GetLevelPtr();
	printf("\r\n\n\t  Nivel: %d [mm] -",(int)lvl_pd_p->eu);
	printf("Cuentas: %d",(int)lvl_pd_p->raw);

	tmp_pd_p = temp_pd_GetTempPtr();
	printf("\r\n\t  Temp: %d [C] -",(int)tmp_pd_p->eu);
	printf("Cuentas: %d",(int)tmp_pd_p->raw);

	printf("\r\n\n\t1.Nivel Min [cuentas]: %d",(int)lvl_pd_p->rawmin);
	printf("\r\n\t2.Nivel Min [mm]: %d",(int)lvl_pd_p->eumin);
	printf("\r\n\t3.Nivel Max [cuentas]: %d",(int)lvl_pd_p->rawmax);
	printf("\r\n\t4.Nivel Max [mm]: %d",(int)lvl_pd_p->eumax);
	printf("\r\n\t5.Guardar ");

	printf("\r\n\n\t  Seleccion: ");

}

void
console_LevelSavedMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMenu NIVEL");
	printf("\r\n\n\tConfiguracion Guardada");
}



/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/


void
console_ModemMenu(void)
{
char * ptr;
char mdm_strng[32];
calendar_date_time_TypeDef mdm_time;
int32_t tmp;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMODEM Satelital\r\n");

	mdm_strng[0] = '\0';
	mdm_GetMobileID(mdm_strng);
	printf("\r\n\t1.Modem ID: %s",mdm_strng);

	tmp = mdm_GetRegistrationStatus();
	printf("\r\n\t2.Registro Red: %d",(int)tmp);

	tmp = mdm_GetRxPower();
	printf("\r\n\t3.Metrica: %d",(int)tmp);

	tmp = mdm_GetMssgState();
	printf("\r\n\t4.Estado Mensaje: %d",(int)tmp);

	ptr = dosage_GetMssgName();
	printf("\r\n\t Nombre Mensaje: %s",ptr);

	mdm_GetModemUTCTime(&mdm_time);
	printf("\r\n\t5.Fecha: %d/%02d/%02d",(int)mdm_time.year,(int)mdm_time.month,(int)mdm_time.day);
	printf("\r\n\t  Hora: %02d:%02d:%02d",(int)mdm_time.hour,(int)mdm_time.min,(int)mdm_time.sec);

	tmp = mdm_GetLatitude();
	printf("\r\n\t6.Latitud: %d",(int)tmp);

	tmp = mdm_GetLongitude();
	printf("\r\n\t7.Longitud: %d",(int)tmp);

	printf("\r\n\t8.Actualizar GPS");
	printf("\r\n\t9.Enviar Mensaje");
	printf("\r\n\t10.Actualizar Estado Mensaje");
	printf("\r\n\t11.Actualizar Metrica Rx");
	printf("\r\n\t12.Actualizar Estado Modem");

	printf("\r\n\t  Seleccion: ");

}

/*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*/


void
console_ModemCfgMenu(void)
{
int32_t tmp,i;
uint8_t hour,min;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\n\tConfiguracion Satelital\r\n");

	// Mode
	tmp = dosage_GetCfgMode();
	if((tmp == 1)||(tmp == 2)){
		if(tmp == 2){
			printf("\r\n\t1.Modo: Periodico");
			}
		if(tmp == 1){
			printf("\r\n\t1.Modo: Horas Fijas");
			}
		}else{
			printf("\r\n\t1.Modo: Desconocido (%d) ",(int)tmp);
		}

	// Period
	tmp = dosage_GetCfgPeriod();
	printf("\r\n\t2.Periodo: %d [min]",(int)tmp);

	// Fixed Times
	for(i=0;i<5;i++){
		dosage_GetCfgFixed(i, &hour, &min);
		if(i==0){
			printf("\r\n\t3.Hora Fija[%d]: %02d:%02d",(int)i,(int)hour,(int)min);
			}else{
			printf("\r\n\t  Hora Fija[%d]: %02d:%02d",(int)i,(int)hour,(int)min);
			}
		}

	printf("\r\n\t4.Guardar Configuracion");
	printf("\r\n\n\t  Seleccion: ");

}


void
console_FixedTimesMenu(void)
{
uint32_t i;
uint8_t hour,min;

	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\n\tMenu Horas Fijas");

	// Fixed Times
	for(i=0;i<5;i++){
		dosage_GetCfgFixed(i, &hour, &min);
		printf("\r\n\t%d.Hora Fija[%d]: %02d:%02d",(int)(i+1),(int)i,(int)hour,(int)min);
		}

	printf("\r\n\n\t  Seleccion: ");

}



void
console_FixedTimesEditionMenu(uint32_t ch)
{
uint8_t hour,min;
dosage_config_typeDef * cfg_p;

	cfg_p = dosage_GetCfgPointer();

	hour = cfg_p->fixed[ch].hour;
	min  = cfg_p->fixed[ch].min;

	printf("\r\n\t Hora Fija[%d]: %02d:%02d",(int)ch,(int)hour,(int)min);
	printf("\r\n\t Ingrese nuevo valor [HH:MM]: ");
}


void
console_StrngToFixedTimes(uint8_t * strng, uint8_t ch)
{
uint16_t hour,min;
dosage_config_typeDef * cfg_p;

	hour  = atoi(&strng[0]);
	min   = atoi(&strng[3]);

	cfg_p = dosage_GetCfgPointer();

	cfg_p->fixed[ch].hour = hour;
	cfg_p->fixed[ch].min  = min;

}

void
console_ModemSavedMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMODEM Satelital");
	printf("\r\n\n\tConfiguracion Guardada");
}


/* --------------------------------------------------------------------------- */
/* --------------------------------------------------------------------------- */

void
console_LogoutMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\tMODO Mantenimiento");
	printf("\r\n\n\tIngrese 1 para salir  ");
}

void
console_ByebyeMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\nBye-bye!");
}


/* --------------------------------------------------------------------------- */
/* --------------------------------------------------------------------------- */

void
console_MainMenu(void)
{
	console_ClearScreen();
	console_CursorPosition(1,1);
	printf("\r\n\r\n\tCPG100 Menu Principal");
	printf("\r\n\r\n\t1.Firmware");
	printf("\r\n\t2.Entradas/Salidas");
	printf("\r\n\t3.Reloj");
	// printf("\r\n\t4.Estadisticas");
	// printf("\r\n\t5.ModBus");
	printf("\r\n\t4.Nivel");
	printf("\r\n\t5.Modem");
	printf("\r\n\t6.Configuracion");
	printf("\r\n\t7.Salir Modo Mantenimiento");
	printf("\r\n\n\t  Seleccion:");
}


/* --------------------------------------------------------------------------- */
/* --------------------------------------------------------------------------- */


void
console_MenuMachineInit(void)
{
	console_RxMachineInit();
	menumachine.state = MAIN_menu;
}


void
console_MenuMachine(void)
{
AI_TypeDef * analogi_p;
AO_TypeDef * analogo_p;
hispeed_TypeDef * hispeed_p;
dosage_config_typeDef * dosage_cfg_p;
level_pd_typeDef * lvl_p;

	// read thousandth counter
	menumachine.tenth = hw_tim_GetTenthCounter();

	menumachine.delta_t = 0;
	if(menumachine.tenth > menumachine.old_tenth){
		menumachine.delta_t = menumachine.tenth - menumachine.old_tenth;
		}
	if(menumachine.old_tenth > menumachine.tenth){
		menumachine.delta_t = 0x80000000 + menumachine.tenth - menumachine.old_tenth;
		}
	menumachine.timeout += menumachine.delta_t;
	menumachine.old_tenth = menumachine.tenth;

  	// Console RxD Machine
	menumachine.rxflag = console_RxMachine(menumachine.strng);

	// Logout Watchdog
	if(menumachine.rxflag == TRUE){
	    dosage_ResetMaintenanceTimeout();
		}

	switch(menumachine.state){

	// print main menu
	case MAIN_menu:

		console_MainMenu();
		menumachine.timeout = 0;
		menumachine.state = MAIN_selection;
		break;

	// wait for selected option or timeout
	case MAIN_selection:

		// same state
		menumachine.state = MAIN_selection;

		if((menumachine.rxflag == TRUE)&&(strcmp(menumachine.strng,"1")==0)){
			menumachine.state = FIRMWARE_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state = IO_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			menumachine.state = RTC_menu;
			}
		/*
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.state = DIAGNOSTIC_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			menumachine.state = CONFIGURATION_menu;
			}
		*/
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.state = LEVEL_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			menumachine.state = MODEM_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='6')){
			menumachine.state = MODEMCFG_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='7')){
			console_LogoutMenu();
			menumachine.state = LOGOUT_selection;
			}
		if(menumachine.timeout > 150){
			menumachine.timeout = 0;
			menumachine.state = MAIN_menu;
			}
		break;


	case RTC_menu:
		menumachine.state = RTC_selection;
		console_RTCMenu();
		menumachine.timeout = 0;
		break;

	case RTC_selection:

		menumachine.state = RTC_selection;

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state = RTC_DATE_TIME_EDITION_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state = RTC_DATE_TIME_EDITION_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
			}
		if(menumachine.timeout > 30){
			menumachine.state = RTC_menu;
			}

		break;

	case RTC_DATE_TIME_EDITION_menu:
		menumachine.state = RTC_DATE_TIME_EDITION_selection;
		console_DateAndTimeEditionMenu();
		menumachine.timeout = 0;
		break;

	case RTC_DATE_TIME_EDITION_selection:
		if((menumachine.rxflag == TRUE)&&(strlen(menumachine.strng)>6)){
			calendar_WriteDateAndTime((unsigned char *)menumachine.strng);
			menumachine.state = RTC_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = RTC_menu;
			}
		if(menumachine.timeout > 300){
			menumachine.state = MAIN_menu;
			}
		break;

	case FIRMWARE_menu:
		menumachine.state = FIRMWARE_selection;
		console_ClearScreen();
		console_CursorPosition(1,1);
		main_WelcomeMessage();
		menumachine.timeout = 0;
		break;

	case FIRMWARE_selection:
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
			}
		if(menumachine.timeout > 100){
			menumachine.state = MAIN_menu;
			}
		break;

	case IO_menu:
		menumachine.state = IO_selection;
		console_IOMenu();
		menumachine.timeout = 0;
		break;

	case IO_selection:
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state = IO_DI_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state = IO_PI_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			menumachine.state = IO_DO_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.state = IO_AI_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			menumachine.state = IO_AO_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='6')){
			config_SaveAnalogConfig();
			console_IOSavedMenu();
 			menumachine.timeout = 0;
			menumachine.state = IO_SAVE_selection;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='7')){
			analog_ManufacturerCfgValues();
			console_IOManufacturerMenu();
 			menumachine.timeout = 0;
			menumachine.state = IO_SAVE_selection;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
			}
		if(menumachine.timeout > 100){
			menumachine.state = MAIN_menu;
			}
		break;


	case IO_SAVE_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_menu;
 			menumachine.timeout = 0;
			}
		if(menumachine.timeout > 20){
			menumachine.state = IO_menu;
 			menumachine.timeout = 0;
			}

		break;


	case IO_DI_menu:
		menumachine.state = IO_DI_selection;
		console_IODIMenu();
		menumachine.timeout = 0;
		break;

	case IO_DI_selection:
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_menu;
			}
		if(menumachine.timeout > 50){
			menumachine.state = IO_DI_menu;
			}
		break;

	case IO_PI_menu:
		menumachine.state = IO_PI_selection;
		console_IOPIMenu();
		menumachine.timeout = 0;
		break;


	case IO_PI_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_index = atoi(menumachine.strng);
			if(menumachine.param_index < 4){
				menumachine.state = IO_PI_EDITION_menu;
				}
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_menu;
			}
		if(menumachine.timeout > 150){
			menumachine.state = IO_PI_menu;
			}
		break;

	case IO_PI_EDITION_menu:
		menumachine.state = IO_PI_EDITION_selection;
		console_IOPIEditionMenu(menumachine.param_index);
		menumachine.timeout = 0;
		break;

	case IO_PI_EDITION_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = IO_PI_ACC_EDITION_menu;
			menumachine.param_value = hw_extint_GetAccum(menumachine.param_index);
			menumachine.param32_p = (uint32_t *) &menumachine.param_value;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_PI_menu;
			hispeed_p = hispeed_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &hispeed_p->Kt;
			sprintf_Float(menumachine.ascii_param_1,hispeed_p->Kt,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_PI_menu;
			hispeed_p = hispeed_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &hispeed_p->Kv;
			sprintf_Float(menumachine.ascii_param_1,hispeed_p->Kv,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_PI_menu;
			hispeed_p = hispeed_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &hispeed_p->setpointLO;
			sprintf_Float(menumachine.ascii_param_1,hispeed_p->setpointLO,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_PI_menu;
			hispeed_p = hispeed_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &hispeed_p->setpointHI;
			sprintf_Float(menumachine.ascii_param_1,hispeed_p->setpointHI,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='6')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_PI_menu;
			hispeed_p = hispeed_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &hispeed_p->deadband;
			sprintf_Float(menumachine.ascii_param_1,hispeed_p->deadband,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_AI_menu;
			}
		if(menumachine.timeout > 150){
			menumachine.state = IO_AI_menu;
			}
		break;


	case IO_PI_ACC_EDITION_menu:

		hw_extint_AccumPreset(menumachine.param_index,menumachine.param_value);
		menumachine.state = IO_PI_menu;
		menumachine.timeout = 0;
		break;


	case IO_DO_menu:
		menumachine.state = IO_DO_selection;
		console_IODOMenu();
		menumachine.timeout = 0;
		break;

	case IO_DO_selection:
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_index = atoi(menumachine.strng);
			if(menumachine.param_index < 4){
				console_IODOChangeValue(menumachine.param_index);
				}
			menumachine.state = IO_DO_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_menu;
			}
		if(menumachine.timeout > 50){
			menumachine.state = IO_DO_menu;
			}
		break;

	case IO_AI_menu:
		menumachine.state = IO_AI_selection;
		console_IOAIMenu();
		menumachine.timeout = 0;
		break;

	case IO_AI_selection:
		// same state
		menumachine.state = IO_AI_selection;
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_index = atoi(menumachine.strng);
			if(menumachine.param_index < 5){
				menumachine.state = IO_AI_EDITION_menu;
				}
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_menu;
			}
		if(menumachine.timeout > 50){
			menumachine.state = IO_AI_menu;
			}
		break;


	case IO_AI_EDITION_menu:
		menumachine.state = IO_AI_EDITION_selection;
		console_IOAIEditionMenu(menumachine.param_index);
		menumachine.timeout = 0;
		break;

	case IO_AI_EDITION_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = IO_AI_menu;
			analogi_p = analog_GetPointer(menumachine.param_index);
			menumachine.param32_p = (uint32_t *) &analogi_p->rawmin;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = IO_AI_menu;
			analogi_p = analog_GetPointer(menumachine.param_index);
			menumachine.param32_p = (uint32_t *) &analogi_p->rawmax;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_AI_menu;
			analogi_p = analog_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &analogi_p->eumin;
			sprintf_Float(menumachine.ascii_param_1,analogi_p->eumin,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_AI_menu;
			analogi_p = analog_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &analogi_p->eumax;
			sprintf_Float(menumachine.ascii_param_1,analogi_p->eumax,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_AI_menu;
			analogi_p = analog_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &analogi_p->setpointLO;
			sprintf_Float(menumachine.ascii_param_1,analogi_p->setpointLO,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='6')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_AI_menu;
			analogi_p = analog_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &analogi_p->setpointHI;
			sprintf_Float(menumachine.ascii_param_1,analogi_p->setpointHI,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='7')){
			menumachine.state    = IO_FLOAT_PARAM_EDITION_menu;
			menumachine.retstate = IO_AI_menu;
			analogi_p = analog_GetPointer(menumachine.param_index);
			menumachine.float_param_p = &analogi_p->deadband;
			sprintf_Float(menumachine.ascii_param_1,analogi_p->deadband,3);
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_AI_menu;
			}
		if(menumachine.timeout > 150){
			menumachine.state = IO_AI_menu;
			}
		break;



	case IO_AO_menu:
		menumachine.state = IO_AO_selection;
		console_IOAOMenu();
		menumachine.timeout = 0;
		break;

	case IO_AO_selection:
		// same state
		menumachine.state = IO_AO_selection;
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_index = atoi(menumachine.strng);
			if(menumachine.param_index < 2){
				menumachine.state = IO_AO_EDITION_menu;
				}
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_menu;
			}
		if(menumachine.timeout > 50){
			menumachine.state = IO_AO_menu;
			}
		break;


	case IO_AO_EDITION_menu:
		menumachine.state = IO_AO_EDITION_selection;
		console_IOAOEditionMenu(menumachine.param_index);
		menumachine.timeout = 0;
		break;

	case IO_AO_EDITION_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = IO_AO_menu;
			analogo_p = ao_GetPointer(menumachine.param_index);
			menumachine.param32_p = (uint32_t *) &analogo_p->Rawmin;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = IO_AO_menu;
			analogo_p = ao_GetPointer(menumachine.param_index);
			menumachine.param32_p = (uint32_t *) &analogo_p->RawMax;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = IO_AO_menu;
			analogo_p = ao_GetPointer(menumachine.param_index);
			menumachine.param32_p = (uint32_t *) &analogo_p->Adj;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = IO_AO_menu;
			}
		if(menumachine.timeout > 100){
			menumachine.state = IO_AO_menu;
			}

		break;

	case IO_PARAM_EDITION_menu:
		menumachine.state = IO_PARAM_EDITION_selection;
		console_IOParamEditionMenu(menumachine.param32_p);
		menumachine.timeout = 0;
		break;

	case IO_PARAM_EDITION_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_value = atoi(menumachine.strng);
			*menumachine.param32_p = menumachine.param_value;
			menumachine.state = menumachine.retstate;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = menumachine.retstate;
			}
		if(menumachine.timeout > 100){
			menumachine.state = menumachine.retstate;
			}

		break;


	case IO_FLOAT_PARAM_EDITION_menu:
		menumachine.state = IO_FLOAT_PARAM_EDITION_selection;
		console_IOFloatParamEditionMenu(menumachine.ascii_param_1);
		menumachine.timeout = 0;
		break;

	case IO_FLOAT_PARAM_EDITION_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.float_param_value = atoff(menumachine.strng);
			sprintf_Float(menumachine.ascii_param_1,menumachine.float_param_value,3);
			*menumachine.float_param_p = menumachine.float_param_value;
			menumachine.state = menumachine.retstate;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = menumachine.retstate;
			}
		if(menumachine.timeout > 150){
			menumachine.state = menumachine.retstate;
			}

		break;


	case IO_INTEGER_EDITION_menu:
		menumachine.state = IO_INTEGER_EDITION_selection;
		console_IOIntegerEditionMenu(menumachine.param16_p);
		menumachine.timeout = 0;
		break;

	case IO_INTEGER_EDITION_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param16_value = atoi(menumachine.strng);
			*menumachine.param16_p = menumachine.param16_value;
			menumachine.state = menumachine.retstate;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = menumachine.retstate;
			}
		if(menumachine.timeout > 100){
			menumachine.state = menumachine.retstate;
			}

		break;


	case DIAGNOSTIC_menu:
		console_DiagnosticMenu();
		menumachine.state = DIAGNOSTIC_selection;
		menumachine.timeout = 0;
		break;

	case DIAGNOSTIC_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = MODBUS_ID_edition;
			// menumachine.param_value = mdbsslv_GetModBusID();
			menumachine.param32_p = (uint32_t *) &menumachine.param_value;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.param_index = 2;
			// short_SetDiagnostic();
			// menumachine.state = SMS_DIAGNOSTIC_selection;
			// mdbsslv_SetDiagnostic(2);
			menumachine.state = MODBUS_DIAGNOSTIC_selection;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			menumachine.param_index = 3;
			// mdbsslv_SetDiagnostic(3);
			menumachine.state = MODBUS_DIAGNOSTIC_selection;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.param_index = 4;
			// mdbsslv_SetDiagnostic(4);
			menumachine.state = MODBUS_DIAGNOSTIC_selection;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
			}
		if(menumachine.timeout > 100){
			menumachine.state = MAIN_menu;
			}

		break;


	case MODBUS_ID_edition:

		// mdbsslv_SetModBusID(menumachine.param_value);
		// SetdBaseInt(ZONA_V,MODBUS_ID_ADD,menumachine.param_value);
		menumachine.state = DIAGNOSTIC_menu;
		menumachine.timeout = 0;
		break;

	case MODBUS_DIAGNOSTIC_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			// mdbsslv_SetDiagnostic(menumachine.param_index);
			menumachine.state = MAIN_menu;
			}
		break;

	case GPRS_DIAGNOSTIC_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			// short_ClearDiagnostic();
			menumachine.state = MAIN_menu;
			}
		break;


	case CONFIGURATION_menu:
		console_ModbusConfigurationMenu();
		menumachine.state = CONFIGURATION_selection;
		menumachine.timeout = 0;
		break;

	case CONFIGURATION_selection:
		// List
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			console_ListConfig();
			menumachine.state = CONFIG_PARAM_EDITION_menu;
			}
		// Save
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			console_SaveConfig();
			menumachine.state = CONFIGURATION_selection;
			}
		// Restore
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			console_RestoreConfig();
			menumachine.state = CONFIGURATION_selection;
			}
		// Factory
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			console_FactoryConfig();
			menumachine.state = CONFIGURATION_selection;
			}
		// ModBus ID
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			menumachine.timeout = 0;
			menumachine.state = CONFIGURATION_MODBUS_ID_menu;
			}

		/*
		// Restore SMS
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			console_RestoreSmsConfig();
			menumachine.state = CONFIGURATION_selection;
			}
		// Save SMS
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='6')){
			console_SaveSmsConfig();
			menumachine.state = CONFIGURATION_selection;
			}
		// List SMS
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='7')){
			console_ListSmsConfig();
			menumachine.state = CONFIGURATION_selection;
			}
		*/

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
			}
		if(menumachine.timeout > 300){
			menumachine.state = MAIN_menu;
			}
		break;

	case CONFIG_PARAM_EDITION_menu:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_value = atoi(menumachine.strng);
			// *menumachine.param32_p = menumachine.param_value;
			menumachine.retstate = CONFIGURATION_menu;
			menumachine.state = CONFIG_PARAM_EDITION_submenu;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state =  CONFIGURATION_menu;
			}
		if(menumachine.timeout > 100){
			menumachine.state =  CONFIGURATION_menu;
			}

		break;

	case CONFIG_PARAM_EDITION_submenu:
		menumachine.state = CONFIG_PARAM_EDITION_selection;
		console_ConfigParamEditionMenu(menumachine.param_value);
		menumachine.timeout = 0;
		break;

	case CONFIG_PARAM_EDITION_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_value_1 = atoi(menumachine.strng);
			// SetdBaseInt(ZONA_V,menumachine.param_value,menumachine.param_value_1);
			// dbasetable_Download();
			menumachine.state = CONFIGURATION_menu;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = CONFIGURATION_menu;
			}
		if(menumachine.timeout > 100){
			menumachine.state = CONFIGURATION_menu;
			}

		break;

	case CONFIGURATION_MODBUS_ID_menu:

		console_ModBusIDMenu();
		menumachine.timeout = 0;
		menumachine.state = CONFIGURATION_MODBUS_ID_selection;
		break;

	case CONFIGURATION_MODBUS_ID_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			console_ModBusIDEditionMenu();
			menumachine.timeout = 0;
			menumachine.state    = CONFIGURATION_MODBUS_ID_edition;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = CONFIGURATION_menu;
			}
		if(menumachine.timeout > 150){
			menumachine.state = CONFIGURATION_menu;
			}
		break;

	case CONFIGURATION_MODBUS_ID_edition:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			menumachine.param_value = atoi(menumachine.strng);

			// mdbsslv_SetModBusID(menumachine.param_value);
			// SetdBaseInt(ZONA_V,MODBUS_ID_ADD,menumachine.param_value);

			menumachine.state   = CONFIGURATION_MODBUS_ID_menu;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.timeout = 0;
			menumachine.state   = CONFIGURATION_menu;
			}
		if(menumachine.timeout > 300){
			menumachine.state = CONFIGURATION_menu;
			}
		break;



	case ASCII_EDITION_menu:
		menumachine.state = ASCII_EDITION_selection;
		console_AsciiEditionMenu(menumachine.ascii_param_p);
		menumachine.timeout = 0;
		break;

	case ASCII_EDITION_selection:

		if(menumachine.rxflag == TRUE){
			strcpy(menumachine.ascii_param_p,menumachine.strng);
			menumachine.state = menumachine.retstate;
			}
		if(menumachine.timeout > 200){
			menumachine.state = menumachine.retstate;
			}

		break;


	case LEVEL_menu:
		console_LevelMenu();
		menumachine.state = LEVEL_selection;
		menumachine.timeout = 0;
		break;

	case LEVEL_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state  = MAIN_menu;
			}
		// Ultrasonic Configuration
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state  = LEVEL_ULTRA_menu;
			}
		// Differential Pressure
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state  = LEVEL_PRESSURE_menu;
			}
		if(menumachine.timeout > 30){
			menumachine.state = LEVEL_menu;
			}

		break;


	case LEVEL_ULTRA_menu:
		console_UltrasonicLevelMenu();
		menumachine.state = LEVEL_ULTRA_selection;
		menumachine.timeout = 0;
		break;

	case LEVEL_ULTRA_selection:

		// Zero
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state    = IO_INTEGER_EDITION_menu;
			menumachine.retstate = LEVEL_ULTRA_menu;

			menumachine.param16_p = level_GetLevelZeroPointer();
			}
		// Save
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			config_SaveLevel();
			console_LevelSavedMenu();
			menumachine.state   = LEVEL_SAVE_selection;
 			menumachine.timeout = 0;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = LEVEL_menu;
			}

		if(menumachine.timeout > 30){
			menumachine.state = LEVEL_ULTRA_menu;
			}

		break;

	case LEVEL_PRESSURE_menu:
		console_DiffPressureLevelMenu();
		menumachine.state = LEVEL_PRESSURE_selection;
		menumachine.timeout = 0;
		break;

	case LEVEL_PRESSURE_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = LEVEL_PRESSURE_menu;
			lvl_p = level_pd_GetLevelPtr();
			menumachine.param32_p = (uint32_t *) &lvl_p->rawmin;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = LEVEL_PRESSURE_menu;
			lvl_p = level_pd_GetLevelPtr();
			menumachine.param32_p = (uint32_t *) &lvl_p->eumin;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = LEVEL_PRESSURE_menu;
			lvl_p = level_pd_GetLevelPtr();
			menumachine.param32_p = (uint32_t *) &lvl_p->rawmax;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = LEVEL_PRESSURE_menu;
			lvl_p = level_pd_GetLevelPtr();
			menumachine.param32_p = (uint32_t *) &lvl_p->eumax;
			}
		// Save
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='5')){
			config_SaveLevel();
			console_LevelSavedMenu();
			menumachine.state   = LEVEL_SAVE_selection;
 			menumachine.timeout = 0;
			}

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = LEVEL_menu;
			}

		if(menumachine.timeout > 30){
			menumachine.state = LEVEL_PRESSURE_menu;
			}

		break;


	case LEVEL_SAVE_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = LEVEL_menu;
 			menumachine.timeout = 0;
			}
		if(menumachine.timeout > 20){
			menumachine.state = LEVEL_menu;
 			menumachine.timeout = 0;
			}
		break;



	case MODEM_menu:
		console_ModemMenu();
		menumachine.state = MODEM_selection;
		menumachine.timeout = 0;
		break;

	case MODEM_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
			}
		// GPS Update
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='8')){
			dosage_GPSUpdateCommand();
			}
		// Send Message
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='9')){
			dosage_SendMessageCommand();
			}
		// Acknowledge
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')&&(menumachine.strng[1]=='0')){
			dosage_AcknowledgeCommand();
			}
		// Metrics
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')&&(menumachine.strng[1]=='1')){
		    dosage_MetricsCommand();
			}
		// Status
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')&&(menumachine.strng[1]=='2')){
		    dosage_ModemRegistrationCommand();
			}

		if(menumachine.timeout > 50){
			menumachine.state = MODEM_menu;
			}
		break;


	case MODEMCFG_menu:
		console_ModemCfgMenu();
		menumachine.state = MODEMCFG_selection;
		menumachine.timeout = 0;
		break;

	case MODEMCFG_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
			}
		// Mode
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = MODEMCFG_menu;

			dosage_cfg_p = dosage_GetCfgPointer();
			menumachine.param32_p = (uint32_t *) &dosage_cfg_p->mode;
			}

		// Period
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='2')){
			menumachine.state    = IO_PARAM_EDITION_menu;
			menumachine.retstate = MODEMCFG_menu;

			dosage_cfg_p = dosage_GetCfgPointer();
			menumachine.param32_p = (uint32_t *) &dosage_cfg_p->period_to_send;
			}

		// Fixed
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='3')){
			console_FixedTimesMenu();
			menumachine.state   = MODEMFIXED_selection;
 			menumachine.timeout = 0;
			}
		// Save
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='4')){
			config_SaveDosageConfiguration();
			console_ModemSavedMenu();
			menumachine.state   = MODEMSAVE_selection;
 			menumachine.timeout = 0;
			}

		if(menumachine.timeout > 100){
			menumachine.state = MAIN_menu;
 			menumachine.timeout = 0;
			}
		break;

	case MODEMFIXED_selection:

		menumachine.state = MODEMFIXED_selection;

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
				menumachine.param_index = atoi(menumachine.strng);
				menumachine.param_index--;
				console_FixedTimesEditionMenu(menumachine.param_index);
				menumachine.state = MODEMFIXED_edition;
	 			menumachine.timeout = 0;
				}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MODEMCFG_menu;
 			menumachine.timeout = 0;
			}
		if(menumachine.timeout > 150){
			menumachine.state = MODEMCFG_menu;
 			menumachine.timeout = 0;
			}
		break;

	case MODEMFIXED_edition:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]!='r')){
			console_StrngToFixedTimes(menumachine.strng,menumachine.param_index);
			console_FixedTimesMenu();
			menumachine.state = MODEMFIXED_selection;
 			menumachine.timeout = 0;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MODEMCFG_menu;
 			menumachine.timeout = 0;
			}
		if(menumachine.timeout > 150){
			menumachine.state = MODEMCFG_menu;
 			menumachine.timeout = 0;
			}
		break;

	case MODEMSAVE_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MODEMCFG_menu;
 			menumachine.timeout = 0;
			}
		if(menumachine.timeout > 20){
			menumachine.state = MODEMCFG_menu;
 			menumachine.timeout = 0;
			}
		break;


	case LOGOUT_selection:

		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='r')){
			menumachine.state = MAIN_menu;
 			menumachine.timeout = 0;
			}
		if((menumachine.rxflag == TRUE)&&(menumachine.strng[0]=='1')){
			console_ByebyeMenu();
		    dosage_LogoutMaintenance();
 			menumachine.timeout = 0;
			}
		if(menumachine.timeout > 100){
			menumachine.state = MAIN_menu;
 			menumachine.timeout = 0;
			}
		break;


	default:
		// reset Console RxD Machine
		console_RxMachineInit();
		menumachine.state = MAIN_menu;
		break;

	}

}


void
console_SatelliteDebug(char * debug_strng)
{
	dosage_SetDebugPrint(_DEBUG_SET_);
	printf("\n\r%s",debug_strng);
	dosage_SetDebugPrint(_DEBUG_CLR_);
}

void
console_DosageDebug(char * debug_strng)
{
	dosage_SetDebugPrint(_DEBUG_SET_);
	printf("\n\r%s",debug_strng);
	dosage_SetDebugPrint(_DEBUG_CLR_);
}


