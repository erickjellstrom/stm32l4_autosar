/* Services/Dbg.h - minimal ITM/SWO trace markers
 *
 * Writes one byte to an ITM stimulus port. A trace tool (e.g. MCUViewer Trace Viewer)
 * enables ITM/SWO and plots each port as a digital signal:
 *   0xAA -> high (enter), 0xBB -> low (exit)
 * Without a tool attached, ITM is disabled and the calls are no-ops.
 */
#ifndef DBG_H
#define DBG_H

#include "stm32l4xx.h"

#define DBG_PORT_RUNNABLE  1u      /* stimulus port used for runnable execution markers */

#define DBG_ENTER          0xAAu   /* signal goes high */
#define DBG_EXIT           0xBBu   /* signal goes low  */

static inline void Dbg_Mark(uint32_t port, uint8_t value)
{
    if (((ITM->TCR & ITM_TCR_ITMENA_Msk) != 0u) &&   /* ITM enabled  */
        ((ITM->TER & (1UL << port)) != 0u)) {         /* port enabled */
        while (ITM->PORT[port].u32 == 0u) { }        /* wait until FIFO ready */
        ITM->PORT[port].u8 = value;
    }
}

#endif /* DBG_H */
