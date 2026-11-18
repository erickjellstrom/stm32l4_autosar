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
    (void)Rte_Call_BootNv_WriteBlock();

    divider = (uint8)(1u + (cnt % 5u));      /* toggle every 100..500 ms */
    counter = 0u;
}

void Swc_Blinker_Run_100ms(void)
{
    if (++counter >= divider) {
        counter = 0u;
        state = !state;
        (void)Rte_Write_Led_State(state);
    }
}