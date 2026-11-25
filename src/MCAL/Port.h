/* Port.h */
#ifndef PORT_H
#define PORT_H
#include "Std_Types.h"

typedef struct {
    uint16 channel;   /* same encoding as Dio */
    uint8  mode;      /* 0=in, 1=out, 2=AF, 3=analog */
    uint8  initLevel;
    uint8  af;        /* alternate function number, used when mode==2 */
} Port_PinConfigType;

typedef struct {
    const Port_PinConfigType *pins;
    uint8 numPins;
} Port_ConfigType;

void Port_Init(const Port_ConfigType *cfg);
extern const Port_ConfigType Port_Config;

#endif