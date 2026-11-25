
/* Port.c */
#include "Port.h"
#include "Dio.h"
#include "stm32l475xx.h"

void Port_Init(const Port_ConfigType *cfg)
{
    static GPIO_TypeDef * const ports[] = { GPIOA, GPIOB, GPIOC, GPIOD, GPIOE };
    /* enable GPIO clocks A..E */
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN |
                    RCC_AHB2ENR_GPIOCEN | RCC_AHB2ENR_GPIODEN | RCC_AHB2ENR_GPIOEEN;
    (void)RCC->AHB2ENR; /* read-back delay */

    for (uint8 i = 0; i < cfg->numPins; i++) {
        const Port_PinConfigType *c = &cfg->pins[i];
        GPIO_TypeDef *p = ports[c->channel >> 4];
        uint32 pin = c->channel & 0x0Fu;

        if (c->mode == 1u) Dio_WriteChannel(c->channel, c->initLevel);
        if (c->mode == 2u) {
            uint32 sh = (pin & 7u) * 4u;
            p->AFR[pin >> 3] = (p->AFR[pin >> 3] & ~(0xFu << sh)) | ((uint32)c->af << sh);
        }
        p->MODER = (p->MODER & ~(3u << (pin * 2u))) | ((uint32)c->mode << (pin * 2u));
    }
}