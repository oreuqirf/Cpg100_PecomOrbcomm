
/* Private typedef -----------------------------------------------------------*/

typedef struct {
	uint32_t Raw;
	uint32_t Adj;
	uint32_t AdjwDamp;
	uint32_t Damping;
	uint32_t Rawmin;
	uint32_t RawMax;
	float    Eumin;
	float    Eumax;
	float    Eu_value;
	char     Engunit[5];
   }AO_TypeDef;

void     ao_Adjust(u32 ch);
uint32_t ao_GetRaw(u32 channel);
uint32_t ao_GetAdj(uint32_t ch);
void     ao_SetAdj(uint32_t channel, uint32_t value);
void     ao_SetRaw(uint32_t channel, uint32_t value);
AO_TypeDef * ao_GetPointer(uint32_t channel);
void     ao_PrintValues(void);
void     ao_EngUnitAdjust(u32 ch);
