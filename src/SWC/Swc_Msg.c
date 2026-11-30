
// msg.c
#include "Rte_Swc_Msg.h"
#include "Rte_Swc_Msg.h"

void Swc_Msg_Run_100ms(void)
{
    Dbg_Mark(DBG_PORT_RUNNABLE, DBG_ENTER);   /* trace signal high */
    LOG_DEBUG("Msg", "running2");
    Dbg_Mark(DBG_PORT_RUNNABLE, DBG_EXIT);    /* trace signal low  */
    LOG_DEBUG("Msg", "running and closing");
}