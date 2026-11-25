/* RTE/Rte_Swc_Blinker.h - the only header the SWC includes */
#ifndef RTE_SWC_BLINKER_H
#define RTE_SWC_BLINKER_H

#include "Std_Types.h"
#include "Log.h"          /* LOG_xxx(): the RTE exposes the logging service to the SWC (like a Dlt port) */

Std_ReturnType Rte_Write_Led_State(boolean value);

Std_ReturnType Rte_Read_BootCnt_Value(uint32 *value);
Std_ReturnType Rte_Write_BootCnt_Value(uint32 value);
Std_ReturnType Rte_Call_BootNv_WriteBlock(void);

#endif
