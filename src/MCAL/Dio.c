#include "Dio.h"
#include "stm32l475xx.h"

static GPIO_TypeDef *Dio_GetPort(Dio_ChannelType ch)
{
    static GPIO_TypeDef * const ports[] = { GPIOA, GPIOB, GPIOC, GPIOD, GPIOE };
    return ports[ch >> 4];
}

void Dio_WriteChannel(Dio_ChannelType ch, Dio_LevelType level)
{
    GPIO_TypeDef *p = Dio_GetPort(ch);
    uint32 pin = ch & 0x0Fu;
    p->BSRR = (level == STD_HIGH) ? (1u << pin) : (1u << (pin + 16u));
}

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ch)
{
    return (Dio_GetPort(ch)->IDR >> (ch & 0x0Fu)) & 1u;
}

Dio_LevelType Dio_FlipChannel(Dio_ChannelType ch)
{
    Dio_LevelType l = (Dio_LevelType)!Dio_ReadChannel(ch);
    Dio_WriteChannel(ch, l);
    return l;
}
