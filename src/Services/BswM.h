#ifndef BSWM_H
#define BSWM_H
#include "Std_Types.h"

typedef enum { BSWM_MODE_NONE = 0, BSWM_MODE_RESET /* later: SLEEP, ... */ } BswM_EcuModeType;

typedef struct {
    BswM_EcuModeType mode;
    void (*action)(void);
} BswM_RuleType;

extern const BswM_RuleType BswM_Rules[];
extern const uint8         BswM_NumRules;

void BswM_Init(void);
void BswM_RequestMode(BswM_EcuModeType mode);
void BswM_MainFunction(void);

#endif