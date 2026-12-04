/* Services/BswM.c - generic rule engine; all policy lives in Config/BswM_Cfg.c */
#include "BswM.h"
#include "Log.h"
#include "tx_api.h"

static volatile uint8   portValue[BSWM_NUM_PORTS];
static volatile boolean portChanged;
static BswM_RuleStateType ruleState[BSWM_MAX_RULES];        /* last result per rule (triggered rules) */
static boolean            initialized;

/* Exclusive area (SchM_Enter/Exit_BswM) */
static void SetPort(BswM_PortType port, uint8 value)
{
    UINT ps = tx_interrupt_control(TX_INT_DISABLE);
    portValue[port] = value;
    portChanged     = TRUE;
    tx_interrupt_control(ps);
}

static void ExecuteList(const BswM_ActionListType *list)
{
    if (list == NULL) return;
    LOG_INFO("BswM", "ActionList %s", list->name);
    for (uint8 i = 0u; i < list->numItems; i++) {
        if (list->items[i].fn() != E_OK) {
            LOG_ERROR("BswM", "%s: %s failed", list->name, list->items[i].name);
            if (list->abortOnFail) return;
        }
    }
}

void BswM_Init(void)
{
    for (uint8 p = 0u; p < BSWM_NUM_PORTS; p++) portValue[p] = BswM_PortInitValue[p];
    for (uint8 r = 0u; r < BswM_NumRules; r++)   ruleState[r] = BSWM_UNDEFINED;
    portChanged = TRUE;                          /* evaluate all rules once after init */
    initialized = TRUE;
}

void BswM_MainFunction(void)
{
    uint8 snap[BSWM_NUM_PORTS];

    if (!initialized) return;

    /* Take a consistent snapshot of all deferred requests */
    UINT ps = tx_interrupt_control(TX_INT_DISABLE);
    boolean changed = portChanged;
    portChanged = FALSE;
    for (uint8 p = 0u; p < BSWM_NUM_PORTS; p++) snap[p] = portValue[p];
    tx_interrupt_control(ps);

    if (!changed) return;

    /* Requests raised by actions below (e.g. EcuM_SetState) are handled next cycle */
    for (uint8 r = 0u; r < BswM_NumRules; r++) {
        const BswM_RuleType *rule = &BswM_Rules[r];
        BswM_RuleStateType   res  = rule->expr(snap) ? BSWM_TRUE : BSWM_FALSE;

        if (rule->triggered && (res == ruleState[r])) continue;
        ruleState[r] = res;
        ExecuteList((res == BSWM_TRUE) ? rule->trueList : rule->falseList);
    }
}

void BswM_EcuM_CurrentState(EcuM_StateType state)
{
    SetPort(BSWM_PORT_ECUM_STATE, (uint8)state);
}

void BswM_NvM_CurrentJobMode(uint8 serviceId, NvM_RequestResultType result)
{
    if      (serviceId == NVM_SID_READ_ALL)  SetPort(BSWM_PORT_NVM_READALL,  (uint8)result);
    else if (serviceId == NVM_SID_WRITE_ALL) SetPort(BSWM_PORT_NVM_WRITEALL, (uint8)result);
}

void BswM_RequestMode(BswM_UserType user, BswM_ModeType mode)
{
    if (user == BSWM_USER_ECU_MODE) SetPort(BSWM_PORT_ECU_MODE, mode);
}
