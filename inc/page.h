
typedef struct{
	uint32_t offset;
	uint32_t index;
	uint32_t bytes_qtty;
	uint32_t rec_qtty;
	char *   buffer;
	}page_st_TypeDef;


void page_NonVolatileMemoryInitialization(void);
void page_StoreToNonVolatileMemory(page_st_TypeDef * pPage);
void page_RestoreFromNonVolatileMemory(page_st_TypeDef * pPage);
void page_RestoreSeveralFromNonVolatileMemory(page_st_TypeDef * pPage);
void page_PageErase(uint32_t page);
void page_ClearHoleMemory(void);
