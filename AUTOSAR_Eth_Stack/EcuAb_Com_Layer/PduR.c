/* === PduR.c === */
#include <stdio.h>
#include "PduR.h"
#include "SoAd.h"
#include "Com.h"

Std_ReturnType PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr) {
    printf("[PduR] Dinh tuyen TxPduId=%u -> SoAd_IfTransmit.\n", TxPduId);
    return SoAd_IfTransmit(TxPduId, PduInfoPtr);
}

void PduR_SoAdIfRxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr) {
    printf("[PduR] Dinh tuyen RxPduId=%u -> Com_RxIndication.\n", RxPduId);
    Com_RxIndication(RxPduId, PduInfoPtr);
}