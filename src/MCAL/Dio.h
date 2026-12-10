/* Dio.h */
#ifndef DIO_H
#define DIO_H
#include "Std_Types.h"

typedef uint8 Dio_LevelType;
typedef uint16 Dio_ChannelType;   /* (port << 4) | pin, port A=0, B=1, ... */

#define DIO_CHANNEL_A(n)  ((Dio_ChannelType)(0x00u | (n)))
#define DIO_CHANNEL_B(n)  ((Dio_ChannelType)(0x10u | (n)))
#define DIO_CHANNEL_C(n)  ((Dio_ChannelType)(0x20u | (n)))

void          Dio_WriteChannel(Dio_ChannelType ch, Dio_LevelType level);
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ch);
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ch);

#endif

