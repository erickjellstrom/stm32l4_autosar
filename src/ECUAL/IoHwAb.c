/* ECUAL/IoHwAb.c */
#include "IoHwAb.h"
#include "Dio.h"
#define IOHWAB_BUTTON_STATUS  DIO_CHANNEL_C(13)
#define IOHWAB_LED_STATUS  DIO_CHANNEL_B(14)

void IoHwAb_ReadStatusButton(boolean *value)   
{
    *value = Dio_ReadChannel(IOHWAB_BUTTON_STATUS);
}

void IoHwAb_SetStatusLed(boolean on)
{
    Dio_WriteChannel(IOHWAB_LED_STATUS, on ? STD_HIGH : STD_LOW);
}

