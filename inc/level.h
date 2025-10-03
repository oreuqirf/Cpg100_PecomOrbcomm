/**
  ******************************************************************************
  * @file    level.h
  * @author  FRiq
  * @version Rev1.0
  * @date    2022/09/20
  * @brief   Level Functions Prototypes
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/

/* Private typedef -----------------------------------------------------------*/

typedef struct {
    int16_t level;
    int16_t level_zero;
    int16_t temperature;
	calendar_date_time_TypeDef time_stamp;
	}level_typeDef;

typedef struct {
    int32_t raw;
	int32_t eu;
    int32_t rawmin;
    int32_t rawmax;
    int32_t eumin;
    int32_t eumax;
 	}level_pd_typeDef;

typedef struct {
	int32_t raw;
	int32_t eu;
	}temp_pd_typeDef;


/* Function prototypes -------------------------------------------------------*/

    void level_Machine(void);
// uint32_t level_GetAverageLevel(void);
// uint32_t level_GetRawLevel(uint32_t ch);
// level_typeDef * level_GetLevelPtr(void);

  int16_t level_GetLevel(void);
  int16_t level_GetLevelOffset(void);
  int16_t level_GetZero(void);
     void level_SetLevelOffset(int16_t offset);
int16_t * level_GetLevelOffsetPointer(void);
     void level_SetLevelZero(int16_t offset);
int16_t * level_GetLevelZeroPointer(void);
  int16_t level_GetAverage(void);
  int16_t level_GetTemperature(void);
     void level_GetTimeStamp(calendar_date_time_TypeDef * time_stamp);

 temp_pd_typeDef * temp_pd_GetTempPtr(void);
              void temp_pd_EU(void);
           int16_t temp_pd_GetTemp(void);
level_pd_typeDef * level_pd_GetLevelPtr(void);
              void level_pd_EU(void);
           int16_t level_GetDPLevel(void);
              void level_pd_ManufacturerConfiguration(void);

