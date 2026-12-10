
/* RTE/Rte_Start.c */
#include "tx_api.h"
#include "Swc_Blinker.h"
#include "Swc_Msg.h"
#include "Swc_Switch.h"

#define STACK_SZ 2048   /* LOG_x() formats on the caller's stack */
static TX_THREAD t10, t100;
static ULONG stk10[STACK_SZ/4], stk100[STACK_SZ/4];

/* 10ms task: runnables go here */
static void Task_10ms(ULONG arg)
{
    (void)arg;
    ULONG next = tx_time_get();
    for (;;) {
        /* Swc_xxx_Run_10ms(); */
        next += TX_TIMER_TICKS_PER_SECOND / 100;     /* assumes 1 kHz tick -> 10 ticks */
        tx_thread_sleep(next - tx_time_get());       /* drift-free */
    }
}

static void Task_100ms(ULONG arg)
{
    (void)arg;
    ULONG next = tx_time_get();
    for (;;) {
        Swc_Switch_Run_100ms();
        Swc_Blinker_Run_100ms();
        Swc_Msg_Run_100ms();
        next += TX_TIMER_TICKS_PER_SECOND / 10;
        tx_thread_sleep(next - tx_time_get());
    }
}

void Rte_Start(void)
{
    Swc_Switch_Init();
    Swc_Blinker_Init();
    tx_thread_create(&t10,  "10ms",  Task_10ms,  0, stk10,  sizeof(stk10),  5, 5, TX_NO_TIME_SLICE, TX_AUTO_START);
    tx_thread_create(&t100, "100ms", Task_100ms, 0, stk100, sizeof(stk100), 6, 6, TX_NO_TIME_SLICE, TX_AUTO_START);
}