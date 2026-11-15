
/* RTE/Rte.c */
#include "Rte_Swc_Blinker.h"
#include "IoHwAb.h"

Std_ReturnType Rte_Write_Led_State(boolean value)
{
    IoHwAb_SetStatusLed(value);   /* later: copy to buffer, or ComM/Com */
    return E_OK;
}