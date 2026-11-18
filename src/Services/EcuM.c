#include "EcuM.h"
#include "tx_api.h"
#include "Port.h"
#include "NvM.h"
#include "BswM.h"
#include "Rte.h"
#include "stm32l475xx.h"

//extern void SystemClock_Config(void);          /* your existing clock setup */

#define MS2TICKS(ms)  ((((ms) * TX_TIMER_TICKS_PER_SECOND) + 999u) / 1000u)

static TX_THREAD bswThread;
static ULONG     bswStack[2048 / 4];
static volatile EcuM_StateType state = ECUM_STATE_STARTUP;

static void EcuM_StartupTwo(void)
{
    (void)NvM_Init();          /* later: report failures to Det/Dem */
    (void)NvM_ReadAll();
    BswM_Init();
    Rte_Start();               /* SWC init + application threads */
    state = ECUM_STATE_RUN;
}

static void Task_Bsw(ULONG arg)
{
    (void)arg;
    EcuM_StartupTwo();
    for (;;) {
        BswM_MainFunction();
        tx_thread_sleep(MS2TICKS(10u));
    }
}

void EcuM_Init(void)
{
//    SystemClock_Config();
    Port_Init(&Port_Config);
    tx_kernel_enter();
}

void EcuM_CreateTasks(void)
{
    tx_thread_create(&bswThread, "BSW", Task_Bsw, 0,
                     bswStack, sizeof bswStack, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
}

void EcuM_PerformReset(void)
{
    state = ECUM_STATE_SHUTDOWN;
    (void)NvM_WriteAll();
    NVIC_SystemReset();
}

EcuM_StateType EcuM_GetState(void) { return state; }