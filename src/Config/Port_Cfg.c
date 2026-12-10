/* Config/Port_Cfg.c */
#include "Port.h"
#include "Dio.h"      /* <-- needed for DIO_CHANNEL_B() */

static const Port_PinConfigType pins[] = {
    { DIO_CHANNEL_B(14), 1u, STD_LOW, 0u },   /* LED2 */
    { DIO_CHANNEL_B(6),  2u, STD_LOW, 7u },   /* USART1_TX (ST-Link VCP) */
    { DIO_CHANNEL_B(7),  2u, STD_LOW, 7u },   /* USART1_RX */
    { DIO_CHANNEL_C(13), 0u, STD_LOW, 0u },   /* BLUE BUTTON */
};
const Port_ConfigType Port_Config = { pins, sizeof(pins)/sizeof(pins[0]) };

