/* === Com.c === */
#include <stdio.h>
#include <string.h>
#include "Com.h"
#include "PduR.h"

/* I-PDU Buffer nội bộ của tầng COM */
static uint8 Com_TxIpduBuffer[8];
static uint8 Com_RxIpduBuffer[8];

Std_ReturnType Com_SendSignal(Com_SignalIdType SignalId, const void *SignalDataPtr) {
    (void)SignalId;
    const uint16 *speedPtr = (const uint16 *)SignalDataPtr; /* Ép kiểu con trỏ về uint16 */
    uint16 vehicleSpeed = *speedPtr;                       /* Đọc giá trị uint16 tại địa chỉ đó */

    /* Đóng gói tín hiệu 16-bit vào Com Buffer theo chuẩn Big-Endian */
    Com_TxIpduBuffer[0] = (uint8)(vehicleSpeed >> 8u);
    Com_TxIpduBuffer[1] = (uint8)(vehicleSpeed & 0xFFu);

    PduInfoType pduInfo = { .SduDataPtr = Com_TxIpduBuffer, .SduLength = 8u };
    printf("[Com] Dong goi Signal Speed=%u km/h vao TX I-PDU -> Goi PduR_ComTransmit.\n", vehicleSpeed);
    return PduR_ComTransmit(0u, &pduInfo);
}

void Com_RxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr) {
    (void)RxPduId;
    /* Copy dữ liệu từ RX Ring Buffer (thông qua con trỏ Zero-Copy) vào Com Buffer */
    (void)memcpy(Com_RxIpduBuffer, PduInfoPtr->SduDataPtr, 8u);
    printf("[Com] Da copy PDU (%u bytes) vao RX I-PDU Buffer.\n", PduInfoPtr->SduLength);
}

Std_ReturnType Com_ReceiveSignal(Com_SignalIdType SignalId, void *SignalDataPtr) {
    (void)SignalId;
    /* Giải mã tín hiệu 16-bit từ Com RX Buffer */
    uint16 decodedSpeed = ((uint16)Com_RxIpduBuffer[0] << 8u) | (uint16)Com_RxIpduBuffer[1];
    *(uint16 *)SignalDataPtr = decodedSpeed;
    return E_OK;
}