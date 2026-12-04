#ifndef NVM_H
#define NVM_H
#include "Std_Types.h"

/* Job result, reported to BswM via BswM_NvM_CurrentJobMode() */
typedef enum { NVM_REQ_OK = 0, NVM_REQ_NOT_OK = 1, NVM_REQ_PENDING = 2 } NvM_RequestResultType;

/* Service ids (as in the AUTOSAR NvM SWS) */
#define NVM_SID_READ_ALL   0x0Cu
#define NVM_SID_WRITE_ALL  0x0Du

Std_ReturnType NvM_Init(void);
Std_ReturnType NvM_ReadAll(void);                       /* flash -> RAM mirrors (or ROM defaults) */
Std_ReturnType NvM_WriteAll(void);                      /* all dirty blocks -> flash */
Std_ReturnType NvM_WriteBlock(uint8 blockId);           /* one block -> flash */
void           NvM_SetRamBlockStatus(uint8 blockId, boolean changed);

#endif