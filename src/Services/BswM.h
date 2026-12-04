/* Services/BswM.h - BSW Mode Manager: mode request ports -> rules -> action lists */
#ifndef BSWM_H
#define BSWM_H
#include <stddef.h>
#include "Std_Types.h"
#include "EcuM.h"
#include "NvM.h"

/* ---- Mode request ports (BswMModeRequestPort). All are deferred: latched by the
 *      indication/request API, evaluated in BswM_MainFunction(). ---- */
typedef enum {
    BSWM_PORT_ECUM_STATE = 0,   /* BswMEcuMIndication        <- BswM_EcuM_CurrentState()  */
    BSWM_PORT_NVM_READALL,      /* BswMNvMJobModeIndication  <- BswM_NvM_CurrentJobMode() */
    BSWM_PORT_NVM_WRITEALL,     /* BswMNvMJobModeIndication  <- BswM_NvM_CurrentJobMode() */
    BSWM_PORT_ECU_MODE,         /* BswMGenericRequest        <- BswM_RequestMode()        */
    BSWM_NUM_PORTS
} BswM_PortType;

/* Generic requesters (BswMGenericRequest user ids) and their modes */
typedef enum { BSWM_USER_ECU_MODE = 0 } BswM_UserType;
typedef enum { BSWM_ECUMODE_RUN = 0, BSWM_ECUMODE_RESET } BswM_EcuModeType;
typedef uint8 BswM_ModeType;

/* ---- Action lists (BswMActionList): ordered items, each returns E_OK / E_NOT_OK ---- */
typedef struct {
    const char     *name;
    Std_ReturnType (*fn)(void);
} BswM_ActionType;

typedef struct {
    const char            *name;
    const BswM_ActionType *items;
    uint8                  numItems;
    boolean                abortOnFail;    /* BswMAbortOnFail: stop at first E_NOT_OK */
} BswM_ActionListType;

/* ---- Rules (BswMRule): expression over the port values -> true/false action list ---- */
typedef enum { BSWM_UNDEFINED = 0, BSWM_FALSE, BSWM_TRUE } BswM_RuleStateType;

typedef struct {
    const char                *name;
    boolean                  (*expr)(const uint8 port[]);   /* BswMLogicalExpression */
    const BswM_ActionListType *trueList;                     /* NULL = nothing to do   */
    const BswM_ActionListType *falseList;
    boolean                    triggered;  /* TRUE: run list only when result changes
                                              FALSE (conditional): run on every evaluation */
} BswM_RuleType;

#define BSWM_MAX_RULES  16u

/* ---- Configuration (Config/BswM_Cfg.c) ---- */
extern const uint8         BswM_PortInitValue[BSWM_NUM_PORTS];
extern const BswM_RuleType BswM_Rules[];
extern const uint8         BswM_NumRules;

/* ---- API ---- */
void BswM_Init(void);
void BswM_MainFunction(void);

/* Indications / requests from other modules (any thread context) */
void BswM_EcuM_CurrentState(EcuM_StateType state);
void BswM_NvM_CurrentJobMode(uint8 serviceId, NvM_RequestResultType result);
void BswM_RequestMode(BswM_UserType user, BswM_ModeType mode);

#endif
