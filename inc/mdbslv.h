/*
 *
 *   ModBus Functions Prototypes and Structures Definitions
 *
 */

#include "unions.h"

#define HINIBBLE 0
#define LONIBBLE 1

#define CR 13
#define LF 10

#define ASCII 0
#define BINARY 1

#define TRUE 1
#define FALSE 0

/*
 Cantidad de mensajes que se pueden procesar en forma
 simultanea, cada mensaje esta asociado a un puerto 
 de comunicaciones diferente
*/

struct MdBusMessage_st{
	unsigned char  QueryVisible;	/* Interrogacion exitosa */
	unsigned char  ResponseVisible;  /* Repuesta preparada */
	unsigned char  Byte;		/* nuevo byte recibido */
	unsigned char  State;		/* estado maquina decodificadora */	 
	unsigned char  Lcr;		/* checksum ascii */
	union uint_or_uchar Crc;	/* checksum binario */
	unsigned char  GlobalAddressFlag;/* bandera global address */
	unsigned char  * Pointer;
	unsigned short * RegPointer;
	unsigned char  Buff[256];	/* buffer mensaje rx tx */
	unsigned char  * BuffPointer;	/* puntero al buffer */
	unsigned char  ImpLength;	/* longitud implicita */
	unsigned char  ExpLength;	/* longitud explicita */
	unsigned char  ExpLengthFlag;	/* bandera longitud explicita */
	union uint_or_uchar Tmp;	/* variable auxiliar */
	unsigned char  TmpByte[3];	/* char auxiliar */
	unsigned char  Qtty;		/* Cantidad de Bytes a tx */
	};


/*
 Configuracion del protocolo asociado al
 puerto, cada puerto puede tener una 
 configuracion diferente
*/

struct MdBusCnfg_st{
	unsigned char CpuAddress;	/* direccion dispositivo */
	unsigned char GlobalAddress;	/* direccion global */
	unsigned char ConfigAddress;	/* direccion de config */
	unsigned char Type;		/* ascii o binario */
	unsigned char Mode;		/* modos de operacion */
	unsigned char Lom;		/* Modo solo escucha */
	unsigned char Port;             /* Puerto Serie Asociado  */
	unsigned char Crc;	        /* Trabaja con Crc ?      */	
	unsigned char Enron;	        /* ModBus Enron ?        */	
	unsigned short  CoilOffset;	/* Offset dir Coil y Status Bits */
	unsigned short  RegOffset;	/* Offset dir Mant Reg e Input Reg */
	unsigned short  (*PtrTxFunction)(unsigned short, char);
	unsigned short  (*PtrRxFunction)(unsigned short);
	};

/*
 Contadores de Diagnostico, necesarios para
 evaluar las comunicaciones en tiempo real,
 cada puerto tiene asociado un set de
 contadores
*/

struct MdBusPerformance_st{
	unsigned short OurFrames;	 /* Mensajes Propios */
	unsigned short GlobalFrames; /* Mensajes Glogales */
	unsigned short DigErrors;	 /* Errores de digitos asciis */
	unsigned short FuncErrors;	 /* Funciones no implementadas */
	unsigned short CheckErrors;	 /* Errores de checksum */
	unsigned short TailErrors;	 /* Final de mensaje ascii erroneo */
	unsigned short RangeErrors;	 /* Mensaje fuera de rango */
	};

/* Maquina Reconocedora de Mensajes ModBus */
extern unsigned char ModBusFrameDecoder(struct MdBusMessage_st * Msg, 
  struct MdBusCnfg_st * Cfg, struct MdBusPerformance_st * Prf, unsigned char dato);
extern void ModBusFrameDecoderInit(struct MdBusMessage_st * Msg);

/* Ejecucion de Mensaje ModBus y Mensaje de Respuesta */
extern unsigned char ModBusfunctions(struct MdBusMessage_st * Msg,
  struct MdBusCnfg_st * Cfg, struct MdBusPerformance_st * Prf);
extern unsigned char SendModBusResponse (struct MdBusMessage_st * Msg,
  struct MdBusCnfg_st * Cfg);

/* CRC y LCR */
extern unsigned char LCRf(unsigned char * dato, unsigned char qtty);
extern unsigned short CRCf(unsigned char * dato,unsigned char qtty);

char HextoAscii(unsigned char Hex,char nibble);

/* Avisa si ha llegado un nuevo frame, solo una vez */
unsigned char IsQueryVisible(struct MdBusMessage_st * Msg);

void mdbsslv_ShowPerformance2(void);
void mdbsslv_ShowPerformance4(void);
