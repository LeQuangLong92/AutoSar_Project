#include <string.h>
#include "Com.h"
#include "PduR.h"
#include "LinIf_Cfg.h"

static uint8 Com_TxUncondBuf[4]   = {0u};
static uint8 Com_RxUncondBuf[4]   = {0u};
static uint8 Com_TxSporadicBuf[4] = {0u};

Std_ReturnType Com_SendSignal(uint16 SignalId, const void *SignalDataPtr) {
    uint8 val = *(const uint8 *)SignalDataPtr;
    PduInfoType pdu;

    if (SignalId == COM_SIG_TX_MOTOR_CMD) {
        Com_TxUncondBuf[0] = val;
        pdu.SduDataPtr = Com_TxUncondBuf;
        pdu.SduLength  = 4u;
        return PduR_ComTransmit(LINIF_PDU_TX_UNCOND_CTRL, &pdu);
    } 
    else if (SignalId == COM_SIG_TX_SPORADIC_EVENT) {
        Com_TxSporadicBuf[0] = val;
        pdu.SduDataPtr = Com_TxSporadicBuf;
        pdu.SduLength  = 4u;
        /* Kich hoat truyen Sporadic Frame xuong LinIf */
        return PduR_ComTransmit(LINIF_PDU_TX_SPORADIC_DIAG, &pdu);
    }
    return E_NOT_OK;
}

void Com_RxIndication(PduIdType RxPduId, const PduInfoType *PduInfoPtr) {
    if (RxPduId == LINIF_PDU_RX_UNCOND_STAT) {
        (void)memcpy(Com_RxUncondBuf, PduInfoPtr->SduDataPtr, 4u);
    }
}

Std_ReturnType Com_ReceiveSignal(uint16 SignalId, void *SignalDataPtr) {
    if (SignalId == COM_SIG_RX_SLAVE_TEMP) {
        *(uint8 *)SignalDataPtr = Com_RxUncondBuf[0];
        return E_OK;
    }
    return E_NOT_OK;
}
