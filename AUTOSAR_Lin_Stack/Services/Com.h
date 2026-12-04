#ifndef COM_H
#define COM_H

#include "ComStack_Types.h"

#define COM_SIG_TX_MOTOR_CMD        0u  /* Gan vao Unconditional TX */
#define COM_SIG_RX_SLAVE_TEMP       1u  /* Gan vao Unconditional RX */
#define COM_SIG_TX_SPORADIC_EVENT   2u  /* Gan vao Sporadic TX */

Std_ReturnType Com_SendSignal(uint16 SignalId, const void *SignalDataPtr);
Std_ReturnType Com_ReceiveSignal(uint16 SignalId, void *SignalDataPtr);
void Com_RxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr);

#endif
