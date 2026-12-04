#include <stdio.h>
#include "Rte.h"

void Swc_Run_10ms(uint8 tick) {
    /* 1. Cap nhat du lieu dinh ky cho Unconditional TX */
    uint8 motorCmd = (uint8)(50u + tick);
    (void)Rte_Write_PpMotorCmd_Speed(motorCmd);

    /* 2. Chi kich hoat Sporadic Frame tai Tick = 4 (khi co su kien bat thuong) */
    if (tick == 4u) {
        printf("\n>>> [SWC_APP] Phat hien su kien! Goi Rte_Write cho Sporadic Frame (Code=0x99) <<<\n");
        (void)Rte_Write_PpSporadicEvent_AlertCode(0x99u);
    }

    /* 3. Doc du lieu nhan duoc tu Slave (Unconditional RX) */
    uint8 slaveTemp = 0u;
    (void)Rte_Read_RpSlaveStatus_Temp(&slaveTemp);
    if ((tick == 2u) || (tick == 5u)) {
        printf(">>> [SWC_APP] Doc duoc nhiet do Slave tu Com Buffer: %u C <<<\n", slaveTemp);
    }
}
