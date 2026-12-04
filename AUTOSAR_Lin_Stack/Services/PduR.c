#include "PduR.h"
#include "LinIf.h"
#include "Com.h"

Std_ReturnType PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr) {
    return LinIf_Transmit(TxPduId, PduInfoPtr);
}

void PduR_LinIfRxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr) {
    Com_RxIndication(RxPduId, PduInfoPtr);
}
