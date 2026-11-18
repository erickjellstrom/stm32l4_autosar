#include "tx_api.h"
#include "EcuM.h"

void tx_application_define(void *first_unused_memory)
{
    (void)first_unused_memory;
    EcuM_CreateTasks();
}

int main(void)
{
    EcuM_Init();       /* does not return */
    for (;;) {}
}