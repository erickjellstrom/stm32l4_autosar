/* RTE/Rte_Swc_Blinker.h  – the only header the SWC includes */
#include "Std_Types.h"
Std_ReturnType Rte_Write_Led_State(boolean value);

Std_ReturnType Rte_Read_BootCnt_Value(uint32 *value);
Std_ReturnType Rte_Write_BootCnt_Value(uint32 value);
Std_ReturnType Rte_Call_BootNv_WriteBlock(void);