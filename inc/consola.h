/* Consola.h       */
/* 2010/12/28 Rev1 */
/* FRiq            */

/******************************************************************************
  * @brief  Inicializacion maquina de decodificacion de comandos ascii
  * @param  None
  * @retval None
  */
void ascii_CommandDecoderInit(void);

/**
  * @brief  
  * @param  None
  * @retval None
  */
void ascii_CommandDecoder(void);

void console_MenuMachineInit(void);
void console_MenuMachine(void);

void console_SatelliteDebug(char * debug_strng);
void console_DebugDebug(char * debug_strng);
