#include "EcuM.h"
#include "tx_api.h"
#include "Port.h"
#include "BswM.h"
#include "Uart.h"
#include "Log.h"
#include "stm32l475xx.h"

//extern void SystemClock_Config(void);          /* your existing clock setup */

#define MS2TICKS(ms)  ((((ms) * TX_TIMER_TICKS_PER_SECOND) + 999u) / 1000u)

static TX_THREAD bswThread;
static ULONG     bswStack[2048 / 4];
static volatile EcuM_StateType state = ECUM_STATE_STARTUP;

/* STARTUP Two: only hand over to BswM. The rest of the startup (NvM, RTE, RUN)
 * is done by BswM action lists, see Config/BswM_Cfg.c. */
static void EcuM_StartupTwo(void)
{
    LOG_INFO("EcuM", "StartupTwo, reset cause RCC_CSR=0x%08lx", (unsigned long)RCC->CSR);
    BswM_Init();
    EcuM_SetState(ECUM_STATE_STARTUP_TWO);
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
    Log_Init();
    Uart_Init(&Uart_Config);
    LOG_INFO("EcuM", "Init done, starting ThreadX");
    tx_kernel_enter();
}

void EcuM_CreateTasks(void)
{
    tx_thread_create(&bswThread, "BSW", Task_Bsw, 0,
                     bswStack, sizeof bswStack, 2, 2, TX_NO_TIME_SLICE, TX_AUTO_START);
}

void EcuM_SetState(EcuM_StateType newState)
{
    static const char *const names[] = { "STARTUP", "STARTUP_TWO", "RUN", "SHUTDOWN" };
    state = newState;
    LOG_INFO("EcuM", "State %s", names[newState]);
    BswM_EcuM_CurrentState(newState);
}

EcuM_StateType EcuM_GetState(void) { return state; }

void EcuM_GoDown(void)
{
    LOG_INFO("EcuM", "GoDown: reset");
    for (uint8 i = 0u; (i < 50u) && Log_Pending(); i++) {   /* let the UART drain, max ~500 ms */
        tx_thread_sleep(1u);
    }
    NVIC_SystemReset();
}
