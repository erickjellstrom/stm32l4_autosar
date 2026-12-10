
/* RTE/Rte.c */
#include "Rte_Swc_Switch.h"
#include "Rte_Swc_Blinker.h"
#include "IoHwAb.h"

#include "NvM.h"
#include "NvM_Cfg.h"

Std_ReturnType Rte_Call_Button_Read(boolean *value)
{
    IoHwAb_ReadStatusButton(value);   
    return E_OK;
}

Std_ReturnType Rte_Write_Led_State(boolean value)
{
    IoHwAb_SetStatusLed(value);   /* later: copy to buffer, or ComM/Com */
    return E_OK;
}

Std_ReturnType Rte_Read_BootCnt_Value(uint32 *value)
{
    *value = NvM_BootBlock.bootCount;
    return E_OK;
}

Std_ReturnType Rte_Write_BootCnt_Value(uint32 value)
{
    NvM_BootBlock.bootCount = value;
    NvM_SetRamBlockStatus(NVM_BLOCK_ID_BOOT, TRUE);
    return E_OK;
}

Std_ReturnType Rte_Call_BootNv_WriteBlock(void)
{
    return NvM_WriteBlock(NVM_BLOCK_ID_BOOT);
}