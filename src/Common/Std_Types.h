#ifndef STD_TYPES_H
#define STD_TYPES_H
#include <stdint.h>

typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint8_t  Std_ReturnType;
typedef uint8_t  boolean;

#define E_OK      ((Std_ReturnType)0u)
#define E_NOT_OK  ((Std_ReturnType)1u)
#define STD_HIGH  1u
#define STD_LOW   0u
#define TRUE      1u
#define FALSE     0u
#endif