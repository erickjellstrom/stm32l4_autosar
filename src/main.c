#include "stm32l475xx.h"
#include <stdio.h>
#include <stdint.h>
#include "uart.h"
#include "timer.h"
#include "tx_api.h"

#include "IoHwAb.h"
#include "Port.h"
#include "Dio.h"
#include "Rte.h"

void tx_application_define(void *first_unused_memory)
{
    (void)first_unused_memory;
    Rte_Start();          /* EcuM_StartOS → SchM/RTE start */
}


int main(void)
{
    uart_init();
    tim2_init();

    Port_Init(&Port_Config);

    tx_kernel_enter();
    for (;;) {}

    while(1) {
        printf("main while loop\n");
        IoHwAb_SetStatusLed(1); 
        tim2_delay_ms(500);

        IoHwAb_SetStatusLed(0); 
        tim2_delay_ms(500);

    }
    return 0;
}
