
#ifndef FLS_H
#define FLS_H
#include "Std_Types.h"

#define FLS_BASE       0x08000000u
#define FLS_PAGE_SIZE  2048u

Std_ReturnType Fls_Erase(uint32 addr, uint32 length);                    /* page aligned   */
Std_ReturnType Fls_Write(uint32 addr, const uint8 *src, uint32 length);  /* 8-byte aligned */
void           Fls_Read (uint32 addr, uint8 *dst, uint32 length);

#endif