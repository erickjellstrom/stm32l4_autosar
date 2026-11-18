#include "BswM.h"
#include "tx_api.h"

static volatile BswM_EcuModeType requested = BSWM_MODE_NONE;

void BswM_Init(void) { requested = BSWM_MODE_NONE; }

void BswM_RequestMode(BswM_EcuModeType mode) { requested = mode; }

void BswM_MainFunction(void)
{
    UINT ps = tx_interrupt_control(TX_INT_DISABLE);
    BswM_EcuModeType m = requested;
    requested = BSWM_MODE_NONE;
    tx_interrupt_control(ps);

    if (m == BSWM_MODE_NONE) return;

    for (uint8 i = 0; i < BswM_NumRules; i++)
        if (BswM_Rules[i].mode == m) BswM_Rules[i].action();
}