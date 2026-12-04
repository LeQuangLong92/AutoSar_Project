/* Mô phỏng bộ điều khiển LINFlexD Master tính toán Enhanced Checksum chuẩn LIN 2.x và giả lập phản hồi từ Slave trên bus */

#include <stdio.h>
#include <string.h>
#include "Lin.h"

static uint8 Lin_HwRxBuffer[8];
static Lin_StatusType Lin_ChannelState = LIN_OPERATIONAL;
static uint8 Sim_SlaveCounter = 10u; /* Gia lap du lieu cam bien tu Slave gui ve */

/* Tinh Checksum chuan LIN 2.x (Enhanced Checksum: PID + Data bytes) */
static uint8 Lin_CalcEnhancedChecksum(uint8 pid, const uint8 *data, uint8 len) {
    uint16 sum = pid;
    uint8 i;
    for (i = 0u; i < len; i++) {
        sum += data[i];
        if (sum >= 256u) {
            sum -= 255u;
        }
    }
    return (uint8)(~sum);
}

void Lin_Init(void) {
    Lin_ChannelState = LIN_OPERATIONAL;
    printf("[Lin_MCAL] Khoi tao LIN Master Controller thanh cong.\n");
}

Std_ReturnType Lin_SendFrame(uint8 Channel, const Lin_PduType *PduInfoPtr) {
    uint8 i;
    uint8 cs;
    (void)Channel;

    if (PduInfoPtr->Drc == LIN_FRAMERESPONSE_TX) {
        cs = Lin_CalcEnhancedChecksum(PduInfoPtr->Pid, PduInfoPtr->SduPtr, PduInfoPtr->Dl);
        printf("  [LIN BUS -> TX] Break | Sync 0x55 | PID 0x%02X | Data: ", PduInfoPtr->Pid);
        for (i = 0u; i < PduInfoPtr->Dl; i++) {
            printf("%02X ", PduInfoPtr->SduPtr[i]);
        }
        printf("| CS 0x%02X\n", cs);
        Lin_ChannelState = LIN_TX_OK;
    } 
    else if (PduInfoPtr->Drc == LIN_FRAMERESPONSE_RX) {
        /* Master gui Header, gia lap Slave phan hoi du lieu len Bus */
        Lin_HwRxBuffer[0] = Sim_SlaveCounter++;
        Lin_HwRxBuffer[1] = 0xAAu;
        Lin_HwRxBuffer[2] = 0x55u;
        Lin_HwRxBuffer[3] = 0x01u;
        cs = Lin_CalcEnhancedChecksum(PduInfoPtr->Pid, Lin_HwRxBuffer, PduInfoPtr->Dl);
        
        printf("  [LIN BUS <- RX] Master Header PID 0x%02X -> Slave Data: ", PduInfoPtr->Pid);
        for (i = 0u; i < PduInfoPtr->Dl; i++) {
            printf("%02X ", Lin_HwRxBuffer[i]);
        }
        printf("| CS 0x%02X\n", cs);
        Lin_ChannelState = LIN_RX_OK;
    }
    return E_OK;
}

Lin_StatusType Lin_GetStatus(uint8 Channel, uint8 **Lin_SduPtr) {
    (void)Channel;
    *Lin_SduPtr = Lin_HwRxBuffer;
    return Lin_ChannelState;
}

