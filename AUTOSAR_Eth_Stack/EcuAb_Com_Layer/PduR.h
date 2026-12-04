/* === PduR.h === */
#ifndef PDUR_H
#define PDUR_H
#include "ComStack_Types.h"

Std_ReturnType PduR_ComTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
void PduR_SoAdIfRxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr);
#endif