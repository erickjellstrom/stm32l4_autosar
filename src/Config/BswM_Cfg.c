
#include "BswM.h"
#include "EcuM.h"

const BswM_RuleType BswM_Rules[] = {
    { BSWM_MODE_RESET, EcuM_PerformReset },
};
const uint8 BswM_NumRules = sizeof(BswM_Rules) / sizeof(BswM_Rules[0]);