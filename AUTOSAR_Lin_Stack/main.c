#include <stdio.h>
#include "Lin.h"
#include "LinIf.h"

extern void Swc_Run_10ms(uint8 tick);

int main(void) {
    uint8 tick;

    printf("=== KHOI TAO AUTOSAR LIN MASTER STACK ===\n");
    Lin_Init();
    LinIf_Init(&LinIf_ConfigSet_0);

    printf("\n=== MO PHONG 6 CHU KY SCHEDULE TABLE (MOI TICK = 10ms) ===\n");
    for (tick = 0u; tick < 6u; tick++) {
        printf("\n--- Tick %u (%u ms) ---\n", tick, tick * 10u);
        Swc_Run_10ms(tick);
        LinIf_MainFunction();
    }
    return 0;
}
