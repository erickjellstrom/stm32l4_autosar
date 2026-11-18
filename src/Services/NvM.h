#ifndef NVM_H
#define NVM_H
#include "Std_Types.h"

Std_ReturnType NvM_Init(void);
Std_ReturnType NvM_ReadAll(void);                       /* flash -> RAM mirrors (or ROM defaults) */
Std_ReturnType NvM_WriteAll(void);                      /* all dirty blocks -> flash */
Std_ReturnType NvM_WriteBlock(uint8 blockId);           /* one block -> flash */
void           NvM_SetRamBlockStatus(uint8 blockId, boolean changed);

#endif