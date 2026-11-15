/* ECUAL/IoHwAb.c */
#include "IoHwAb.h"
#include "Dio.h"
#define IOHWAB_LED_STATUS  DIO_CHANNEL_B(14)

void IoHwAb_SetStatusLed(boolean on)
{
    Dio_WriteChannel(IOHWAB_LED_STATUS, on ? STD_HIGH : STD_LOW);
}
