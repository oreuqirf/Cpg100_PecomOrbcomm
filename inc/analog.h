/**
  ******************************************************************************
  * @file    analog.h
  * @author  FRiq
  * @version Rev1.0
  * @date    2013/07/10
  * @brief   Analog Function Prototypes
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

typedef struct {
   uint32_t   raw;
   uint32_t   mean_value;
   uint32_t   rawmin;
   uint32_t   rawmax;
   uint32_t   buffer[128];
   uint32_t   channeltype;
   uint32_t   magnitude;
   char       engunit[8];
   uint32_t   index;
   float      eumin;
   float      eumax;
   float      eu_value;
   float      setpointHI;
   float      setpointLO;
   float      deadband;
   int32_t    adj_value;
   }AI_TypeDef;

typedef struct {
  	uint32_t   rawmin;
   	uint32_t   rawmax;
   	float      eumin;
   	float      eumax;
   }AI_cfg_TypeDef;



/* Function prototypes -----------------------------------------------*/

AI_TypeDef * analog_GetPointer(uint32_t channel);

void analog_AnalogInputsRawUpdate(void);

uint32_t analog_InterquatileMeanValue(uint32_t ch);

float analog_EngineeringUnits(uint32_t ch);

int32_t analog_AdjustValue(uint32_t ch);

float analog_GetEUValue(uint32_t ch);
int32_t analog_GetEUValueFixedPoint(uint32_t ch);

uint32_t analog_GetMeanValue(uint32_t ch);

int32_t analog_GetAdjValue(uint32_t ch);

void analog_PrintValues(void);


/* Function prototypes for analog config -----------------------------------------------*/

void analog_SaveCfgValues(void);
void analog_RestoreCfgValues(void);
AI_cfg_TypeDef * analog_GetCfgPointer(uint32_t channel);
void analog_ManufacturerCfgValues(void);

