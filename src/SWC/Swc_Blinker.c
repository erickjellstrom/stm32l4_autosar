/* SWC/Swc_Blinker.c */
#include "Swc_Blinker.h"
#include "Rte_Swc_Blinker.h"   /* NOTHING else */

static boolean state;

void Swc_Blinker_Init(void) { state = FALSE; }

void Swc_Blinker_Run_100ms(void)
{
    state = !state;
    (void)Rte_Write_Led_State(state);
}