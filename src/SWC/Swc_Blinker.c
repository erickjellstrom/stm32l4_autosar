/* SWC/Swc_Blinker.c */

#include "Swc_Blinker.h"
#include "Rte_Swc_Blinker.h"

static boolean state;
static uint8   divider, counter;

void Swc_Blinker_Init(void)
{
    uint32 cnt = 0u;

    state = FALSE;
    (void)Rte_Read_BootCnt_Value(&cnt);
    cnt++;
    (void)Rte_Write_BootCnt_Value(cnt);
    if (Rte_Call_BootNv_WriteBlock() != E_OK) {
        LOG_ERROR("Blink", "boot counter NvM write failed");
    }

    divider = (uint8)(1u + (cnt % 5u));      /* toggle every 100..500 ms */
    counter = 0u;
    LOG_INFO("Blink", "boot #%lu, toggle every %u x 100 ms", (unsigned long)cnt, (unsigned)divider);
}

void Swc_Blinker_Run_100ms(void)
{
    if (++counter >= divider) {
        counter = 0u;
        state = !state;
        (void)Rte_Write_Led_State(state);
    }
    LOG_ERROR("Blinker 100ms", "run");
}