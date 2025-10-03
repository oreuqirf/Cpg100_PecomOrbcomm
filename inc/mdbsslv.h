

/**
  * @brief  Maquina modbus slave sobre puerto UART2
  * @param  none
  * @retval none
  */
void mdbsslv_ModbusOverUART2Init(void);
void mdbsslv_ModbusOverUART3Init(void);
void mdbsslv_ModbusOverUART4Init(void);


/**
  * @brief  Maquina modbus slave sobre puerto UART2
  * @param  none
  * @retval none
  */
void mdbsslv_ModbusOverUART2(void);
void mdbsslv_ModbusOverUART3(void);
void mdbsslv_ModbusOverUART4(void);


 void mdbsslv_SetModBusID(uint32_t ID);
uint32_t mdbsslv_GetModBusID(void);
void mdbsslv_SetDiagnostic(uint32_t comm);

void mdbsslv_ShowPerformance4(void);
void mdbsslv_ShowPerformance4(void);
