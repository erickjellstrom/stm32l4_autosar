/* Config/BswM_Cfg.c - BswM configuration: initial port values, action lists, rules.
 * In a real stack this file is generated from the ECUC (ARXML) configuration.
 *
 * Startup / shutdown sequence driven by the rules below:
 *
 *   EcuM_StartupTwo: BswM_Init, EcuM_SetState(STARTUP_TWO)
 *     -> R_StartupTwoA  NvM_Init, NvM_ReadAll        (NvM indicates READALL = OK/NOT_OK)
 *     -> R_StartupTwoB  Rte_Start, EcuM_SetState(RUN)
 *     -> R_Run          (place for: request FULL_COM, enable PDU groups, ...)
 *
 *   BswM_RequestMode(BSWM_USER_ECU_MODE, BSWM_ECUMODE_RESET)
 *     -> R_GoReset      EcuM_SetState(SHUTDOWN), NvM_WriteAll, EcuM_GoDown
 */
#include "BswM.h"
#include "EcuM.h"
#include "NvM.h"
#include "Rte.h"
#include "Log.h"

/* ---------------- Initial values of the mode request ports ---------------- */
const uint8 BswM_PortInitValue[BSWM_NUM_PORTS] = {
    [BSWM_PORT_ECUM_STATE]   = ECUM_STATE_STARTUP,
    [BSWM_PORT_NVM_READALL]  = NVM_REQ_PENDING,
    [BSWM_PORT_NVM_WRITEALL] = NVM_REQ_PENDING,
    [BSWM_PORT_ECU_MODE]     = BSWM_ECUMODE_RUN,
};

/* ---------------- Action wrappers / user callouts ----------------
 * Every action item has the signature Std_ReturnType (*)(void). APIs that
 * take arguments or return void get a small wrapper here. */
static Std_ReturnType A_EcuM_SetRun(void)        { EcuM_SetState(ECUM_STATE_RUN);         return E_OK; }
static Std_ReturnType A_EcuM_SetShutdown(void)   { EcuM_SetState(ECUM_STATE_SHUTDOWN);    return E_OK; }
static Std_ReturnType A_EcuM_GoDown(void)        { EcuM_GoDown();                         return E_OK; }
static Std_ReturnType A_Rte_Start(void)          { Rte_Start();                           return E_OK; }
static Std_ReturnType A_UserCallout_Run(void)    { LOG_INFO("BswM", "ECU is up");         return E_OK; }

#define ITEMS(a)  (a), (uint8)(sizeof(a) / sizeof((a)[0]))

/* ---------------- Action lists ---------------- */
static const BswM_ActionType AL_StartupTwoA_Items[] = {
    { "NvM_Init",    NvM_Init    },
    { "NvM_ReadAll", NvM_ReadAll },   /* result arrives on BSWM_PORT_NVM_READALL */
};
static const BswM_ActionListType AL_StartupTwoA = { "AL_StartupTwoA", ITEMS(AL_StartupTwoA_Items), FALSE };

static const BswM_ActionType AL_StartupTwoB_Items[] = {
    { "Rte_Start",     A_Rte_Start   },  /* SWC init + application threads */
    { "EcuM_SetState", A_EcuM_SetRun },
};
static const BswM_ActionListType AL_StartupTwoB = { "AL_StartupTwoB", ITEMS(AL_StartupTwoB_Items), TRUE };

static const BswM_ActionType AL_Run_Items[] = {
    { "UserCallout_Run", A_UserCallout_Run },
};
static const BswM_ActionListType AL_Run = { "AL_Run", ITEMS(AL_Run_Items), FALSE };

static const BswM_ActionType AL_GoReset_Items[] = {
    { "EcuM_SetState", A_EcuM_SetShutdown },
    { "NvM_WriteAll",  NvM_WriteAll       },  /* failure is logged, reset anyway */
    { "EcuM_GoDown",   A_EcuM_GoDown      },  /* does not return */
};
static const BswM_ActionListType AL_GoReset = { "AL_GoReset", ITEMS(AL_GoReset_Items), FALSE };

/* ---------------- Logical expressions ---------------- */
static boolean E_StartupTwo(const uint8 p[])
{
    return p[BSWM_PORT_ECUM_STATE] == ECUM_STATE_STARTUP_TWO;
}

static boolean E_NvMReadAllDone(const uint8 p[])   /* start the application with or without valid NV data */
{
    return (p[BSWM_PORT_ECUM_STATE] == ECUM_STATE_STARTUP_TWO) &&
           (p[BSWM_PORT_NVM_READALL] != NVM_REQ_PENDING);
}

static boolean E_Run(const uint8 p[])
{
    return p[BSWM_PORT_ECUM_STATE] == ECUM_STATE_RUN;
}

static boolean E_ResetRequested(const uint8 p[])   /* a request during startup waits until RUN */
{
    return (p[BSWM_PORT_ECUM_STATE] == ECUM_STATE_RUN) &&
           (p[BSWM_PORT_ECU_MODE]   == BSWM_ECUMODE_RESET);
}

/* ---------------- Rules (evaluated in this order) ---------------- */
const BswM_RuleType BswM_Rules[] = {
    /* name            expression         true list        false list  triggered */
    { "R_StartupTwoA", E_StartupTwo,      &AL_StartupTwoA, NULL,       TRUE },
    { "R_StartupTwoB", E_NvMReadAllDone,  &AL_StartupTwoB, NULL,       TRUE },
    { "R_Run",         E_Run,             &AL_Run,         NULL,       TRUE },
    { "R_GoReset",     E_ResetRequested,  &AL_GoReset,     NULL,       TRUE },
};
const uint8 BswM_NumRules = sizeof(BswM_Rules) / sizeof(BswM_Rules[0]);
_Static_assert(sizeof(BswM_Rules) / sizeof(BswM_Rules[0]) <= BSWM_MAX_RULES, "raise BSWM_MAX_RULES");
