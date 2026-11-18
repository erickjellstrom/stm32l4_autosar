#ifndef ECUM_H
#define ECUM_H

typedef enum { ECUM_STATE_STARTUP, ECUM_STATE_RUN, ECUM_STATE_SHUTDOWN } EcuM_StateType;

void           EcuM_Init(void);          /* pre-OS init, then starts ThreadX (no return) */
void           EcuM_CreateTasks(void);   /* call from tx_application_define() */
void           EcuM_PerformReset(void);  /* NvM_WriteAll + system reset */
EcuM_StateType EcuM_GetState(void);

#endif