/* RTE/Rte.h */
#ifndef RTE_H
#define RTE_H

#include "Std_Types.h"

/* Creates the ThreadX threads that run the runnables and initialises the SWCs.
 * Call it from tx_application_define(). */
void Rte_Start(void);

#endif