/******************** (C) COPYRIGHT 2012 Isingsa *******************************
* File Name          : page.c
* Author             : FRiq
* Version            : Rev 2.0
* Date               : 12/07/2013
* Description        : Non volatile memory page management
*******************************************************************************/

/* Includes ------------------------------------------------------------------*/

#include "stm32f10x.h"
#include "hw_config.h"
#include "hw_pinmap.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>

// #include "i2c_ee.h"
#include "non_volatil.h"


/* Private typedef -----------------------------------------------------------*/

typedef struct{
	uint32_t offset;
	uint32_t index;
	uint32_t bytes_qtty;
	uint32_t rec_qtty;
	char *   buffer;
	}page_st_TypeDef;



void
page_NonVolatileMemoryInitialization(void)
{
	// Peripherals VDD Enable
	// hw_io_PeripheralsPowerPinConfiguration();
	// hw_io_PeripheralsPowerPinAction(PERIPHERALS_ENABLE);

	// main_Delay(10);

	// I2C EEprom Initialization
	// i2cee_Init();
	hw_SpiConfiguration();

	// main_Delay(5);
}


void
page_StoreToNonVolatileMemory(page_st_TypeDef * pPage)
{
uint32_t  record_start_address;
uint32_t  record_start_page;
uint32_t  record_start_page_address_limit;
uint32_t  record_finish_address;
uint32_t  first_quantity_bytes;
uint32_t  second_quantity_bytes;

	#ifdef _RECORD_PRINT_OFF_
		printf("\n\rSTORE TO NONVOLATIL");
	#endif

	// Memory Initialization
	page_NonVolatileMemoryInitialization();

	// record.index is pointing to written records

	// Record Start Address
	record_start_address  = pPage->bytes_qtty * pPage->index;
	// Offset
	record_start_address += pPage->offset;
	// Record Start Page
	record_start_page     = record_start_address / 256;
	// Record Start Page Limit Address
	record_start_page_address_limit = record_start_page * 256 + 256;

	// rest one because of zero
	record_finish_address = record_start_address + pPage->bytes_qtty;

	#ifdef _RECORD_PRINT_OFF_
		printf("\n\rSA%d SP%d",(int)record_start_address,(int)record_start_page);
		printf("\n\rAL%d FA%d",(int)record_start_page_address_limit,(int)record_finish_address);
		printf("\n\rBQ%d ",(int)pPage->bytes_qtty);
		print_WaitForPrintToFinish();
	#endif

	// record size is in the same page
	if(record_finish_address <= record_start_page_address_limit){
		// store byte_qtty bytes into RecordStartAddress
		nonvolatil_ProgramBuffer((unsigned char *)pPage->buffer,record_start_address,pPage->bytes_qtty);
		}else{
		// save data in two different pages
		// quantity bytes
		first_quantity_bytes = record_start_page_address_limit - record_start_address;
		#ifdef _RECORD_PRINT_OFF_
			printf("\n\rFQB%d",(int)first_quantity_bytes);
			print_WaitForPrintToFinish();
		#endif
		// store byte_qtty bytes into RecordStartAddress
		nonvolatil_ProgramBuffer((unsigned char *)pPage->buffer,record_start_address,first_quantity_bytes);
		// rest of bytes
		second_quantity_bytes = pPage->bytes_qtty - first_quantity_bytes;
		#ifdef _RECORD_PRINT_OFF_
			printf("\n\rSQB%d",(int)second_quantity_bytes);
			print_WaitForPrintToFinish();
		#endif
		// store byte_qtty bytes into RecordStartAddress
		nonvolatil_ProgramBuffer((unsigned char *)&pPage->buffer[first_quantity_bytes],record_start_page_address_limit,second_quantity_bytes);
		}

}


void
page_RestoreFromNonVolatileMemory(page_st_TypeDef * pPage)
{
uint32_t  start_address;
uint32_t  size;

	// Memory Initialization
	page_NonVolatileMemoryInitialization();

	// record.index is pointing to desire record

	// Absolute Addresses
	start_address  = pPage->bytes_qtty * pPage->index;
	// offset
	start_address += pPage->offset;
	// rest one because of zero
	size = pPage->bytes_qtty;

	// Read Written Records Page First
	nonvolatil_ReadBuffer((unsigned char *)pPage->buffer,start_address,size);

}


void
page_RestoreSeveralFromNonVolatileMemory(page_st_TypeDef * pPage)
{
uint32_t  start_address;
uint32_t  size;

	// Memory Initialization
	page_NonVolatileMemoryInitialization();

	// record.index is pointing to desire record

	// Absolute Addresses
	start_address  = pPage->bytes_qtty * pPage->index;
	// offset
	start_address += pPage->offset;
	// rest one because of zero
	size  = pPage->bytes_qtty * pPage->rec_qtty;

	// Read Written Records Page First
	nonvolatil_ReadBuffer((unsigned char *)pPage->buffer,start_address,size);

}


void
page_PageErase(uint32_t page)
{
	// Memory Initialization
	page_NonVolatileMemoryInitialization();
	// Clear Page
	nonvolatil_PageErase(page);
}


void
page_ClearHoleMemory(void)
{
	// Memory Initialization
	page_NonVolatileMemoryInitialization();
	// Clear Memory
	nonvolatil_BulkErase();
}
