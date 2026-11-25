/* MCAL/Uart.c */
#include "Uart.h"
#include "stm32l475xx.h"

static const Uart_ConfigType *cfgPtr;

void Uart_Init(const Uart_ConfigType *cfg)
{
    cfgPtr = cfg;

    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;
    (void)RCC->APB2ENR;                                    /* read-back delay */

    USART1->CR1 = 0u;                                      /* UE=0 while configuring */
    USART1->BRR = (cfg->clockHz + (cfg->baudrate / 2u)) / cfg->baudrate;   /* rounded, oversampling 16 */
    USART1->CR1 = USART_CR1_UE | USART_CR1_TE;             /* TX only for now */

    NVIC_SetPriority(USART1_IRQn, 6u);
    NVIC_EnableIRQ(USART1_IRQn);
}

void Uart_TxKick(void)
{
    USART1->CR1 |= USART_CR1_TXEIE;     /* fires at once if TDR is empty */
}

/* The ISR makes no ThreadX calls, so it needs no context-save wrapper on Cortex-M. */
void USART1_IRQHandler(void)
{
    if (((USART1->ISR & USART_ISR_TXE) != 0u) && ((USART1->CR1 & USART_CR1_TXEIE) != 0u)) {
        uint8 b;
        if (cfgPtr->txGetByte(&b) == E_OK) {
            USART1->TDR = b;                               /* writing TDR clears TXE */
        } else {
            USART1->CR1 &= ~USART_CR1_TXEIE;               /* queue empty: stop interrupting */
        }
    }
}
