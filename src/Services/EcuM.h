#ifndef ECUM_H
#define ECUM_H

typedef enum {
    ECUM_STATE_STARTUP = 0,      /* STARTUP One: pre-OS                         */
    ECUM_STATE_STARTUP_TWO,      /* OS running, BswM drives the rest of startup */
    ECUM_STATE_RUN,
    ECUM_STATE_SHUTDOWN
} EcuM_StateType;

void           EcuM_Init(void);          /* pre-OS init, then starts ThreadX (no return) */
void           EcuM_CreateTasks(void);   /* call from tx_application_define() */
void           EcuM_SetState(EcuM_StateType state);   /* called by BswM actions, indicates back to BswM */
EcuM_StateType EcuM_GetState(void);
void           EcuM_GoDown(void);        /* final shutdown step: drain log, reset (no return) */

#endif
