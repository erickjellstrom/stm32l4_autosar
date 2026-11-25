/* MCAL/Uart.h - USART1 (ST-Link virtual COM port), interrupt driven TX */
#ifndef UART_H
#define UART_H
#include "Std_Types.h"

typedef struct {
    uint32 clockHz;                              /* USART kernel clock (PCLK2) */
    uint32 baudrate;
    Std_ReturnType (*txGetByte)(uint8 *byte);    /* called from the ISR; E_NOT_OK = nothing to send */
} Uart_ConfigType;

extern const Uart_ConfigType Uart_Config;        /* defined in Config/Uart_Cfg.c */

void Uart_Init(const Uart_ConfigType *cfg);      /* pins must already be set up by Port_Init */
void Uart_TxKick(void);                          /* "data is available": enables the TXE interrupt.
                                                    Call with interrupts disabled or from a thread. */
#endif
