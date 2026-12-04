#include <stdio.h>
#include "Rte.h"

void Swc_Runnable_Tx_10ms(void) {
    uint16 currentSpeed = 125u; /* 125 km/h */
    printf("\n=== [SWC_TX] Gui tin hieu toc do xe: %u km/h ===\n", currentSpeed);
    (void)Rte_Write_PpVehicleSpeed_Speed(currentSpeed);
}

void Swc_Runnable_Rx_10ms(void) {
    uint16 receivedSpeed = 0u;
    (void)Rte_Read_RpVehicleSpeed_Speed(&receivedSpeed);
    printf("=== [SWC_RX] Ung dung doc duoc toc do xe: %u km/h ===\n\n", receivedSpeed);
}