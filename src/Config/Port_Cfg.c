/* Config/Port_Cfg.c */
#include "Port.h"
#include "Dio.h"      /* <-- needed for DIO_CHANNEL_B() */

static const Port_PinConfigType pins[] = {
    { DIO_CHANNEL_B(14), 1u, STD_LOW },   /* LED2 */
};
const Port_ConfigType Port_Config = { pins, sizeof(pins)/sizeof(pins[0]) };

