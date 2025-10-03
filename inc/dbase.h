/************************/
/* dBase.h              */
/* Function Prototypes  */
/* and definitions      */
/* FR - 02/12/2005      */
/************************/


union mem_u{
		unsigned char   c[4];
		unsigned short  i[2];
		unsigned long   l;
		float           f;
		};

#define ZONA_Q 0
#define ZONA_I 1
#define ZONA_V 2
#define ZONA_M 3
#define ZONA_F 4


/******************************************************
 Lee un bit de la zona de memoria especificada
******************************************************/
unsigned char GetdBaseBit(unsigned char zona,unsigned short address);


/******************************************************
 Escribe un bit de la zona de memoria especificada, en
 la direccion especificada
******************************************************/
void SetdBaseBit(unsigned char zona,unsigned short address,unsigned char value);


/******************************************************
	  Lee un byte de la zona de memoria especificada
******************************************************/
unsigned char GetdBaseByte(unsigned char zona,unsigned short address);


/******************************************************
  Escribe un byte en la zona de memoria especificada,
  en la direccion especificada
******************************************************/
void SetdBaseByte(unsigned char zona,unsigned short address, unsigned char value);


/******************************************************
	Lee un Entero de la zona de memoria especificada
******************************************************/
unsigned short GetdBaseInt(unsigned char zona,unsigned short address);


/*******************************************************
  Escribe un Entero en la zona de memoria especificada,
  en la direccion especificada
********************************************************/
void SetdBaseInt(unsigned char zona,unsigned short address,unsigned short value);


/******************************************************
	Lee un Long de la zona de memoria especificada
******************************************************/
unsigned long GetdBaseLong(unsigned char zona,unsigned short address);


/*******************************************************
  Escribe un Long en la zona de memoria especificada,
  en la direccion especificada
********************************************************/
void SetdBaseLong(unsigned char zona,unsigned short address,unsigned long value);


/******************************************************
	Lee un Float de la zona de memoria especificada
******************************************************/
float GetdBaseFloat(unsigned char zona,unsigned short address);


/*******************************************************
  Escribe un Float en la zona de memoria especificada,
  en la direccion especificada
********************************************************/
void SetdBaseFloat(unsigned char zona,unsigned short address,float value);


/******************************************************
	Lee un Floatante Invertido de la zona de memoria especificada
******************************************************/
float GetdBaseInvFloat(unsigned char zona,unsigned short address);


/*******************************************************
  Escribe un Floatante Invertido en la zona de memoria especificada,
  en la direccion especificada
********************************************************/
void SetdBaseInvFloat(unsigned char zona,unsigned short address,float value);


/*******************************************************
  Devuelve el tama�o de una zona de memoria
********************************************************/
short GetSize(unsigned char zona);

