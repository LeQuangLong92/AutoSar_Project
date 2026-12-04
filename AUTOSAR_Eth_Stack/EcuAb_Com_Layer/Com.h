/* === Com.h === */
#ifndef COM_H
#define COM_H
#include "ComStack_Types.h"

typedef uint16 Com_SignalIdType;

Std_ReturnType Com_SendSignal(Com_SignalIdType SignalId, const void *SignalDataPtr);
Std_ReturnType Com_ReceiveSignal(Com_SignalIdType SignalId, void *SignalDataPtr);
void Com_RxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr);
#endif