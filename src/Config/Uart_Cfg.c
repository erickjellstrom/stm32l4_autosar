/* Config/Uart_Cfg.c */
#include "Uart.h"
#include "Log.h"

const Uart_ConfigType Uart_Config = {
    4000000u,              /* MSI 4 MHz, as in tx_initialize_low_level.S - change with your clock setup */
    115200u,
    Log_GetNextTxByte,
};
