/* Quản lý Schedule Table, kiểm tra cờ Sporadic Pending và thu thập dữ liệu RX từ Lin_GetStatus đẩy lên PduR*/
#include <stdio.h>
#include <string.h>
#include "LinIf.h"
#include "Lin.h"
#include "PduR.h"

static const LinIf_ConfigType *LinIf_CfgPtr = NULL;
static uint8 LinIf_TxBuffer[LINIF_TOTAL_FRAMES][8];
static boolean LinIf_SporadicPending[LINIF_TOTAL_FRAMES]; /* Co danh dau Sporadic co du lieu moi */
static uint8 CurrentSlotIdx = 0u;
static boolean PendingRxFlag = FALSE;
static PduIdType PendingRxPduId = 0u;

void LinIf_Init(const LinIf_ConfigType *ConfigPtr) {
    LinIf_CfgPtr = ConfigPtr;
    (void)memset(LinIf_TxBuffer, 0, sizeof(LinIf_TxBuffer));
    (void)memset(LinIf_SporadicPending, FALSE, sizeof(LinIf_SporadicPending));
    CurrentSlotIdx = 0u;
    PendingRxFlag = FALSE;
    printf("[LinIf] Khoi tao Schedule Table (%u slots).\n", ConfigPtr->ScheduleTable->NumEntries);
}

/* Tang tren (PduR/Com) goi ham nay khi co du lieu TX moi */
Std_ReturnType LinIf_Transmit(PduIdType LinTxPduId, const PduInfoType *PduInfoPtr) {
    if (LinTxPduId >= LINIF_TOTAL_FRAMES) {
        return E_NOT_OK;
    }
    (void)memcpy(LinIf_TxBuffer[LinTxPduId], PduInfoPtr->SduDataPtr, PduInfoPtr->SduLength);

    /* Neu la Sporadic Frame -> Bat co Pending de Slot tiep theo phat len bus */
    if (LinIf_CfgPtr->Frames[LinTxPduId].FrameType == LINIF_SPORADIC) {
        LinIf_SporadicPending[LinTxPduId] = TRUE;
        printf("[LinIf] Da nhan yeu cau phat Sporadic Frame (PduId=%u) -> Cho toi Slot Sporadic.\n", LinTxPduId);
    }
    return E_OK;
}

/* Ham chu ky 10ms dieu phoi Schedule Table */
void LinIf_MainFunction(void) {
    const LinIf_ScheduleEntryType *entry;
    const LinIf_FrameConfigType *frame;

    /* Buoc 1: Kiem tra xem Slot truoc do co phai la RX Frame dang cho nhan du lieu khong */
    if (PendingRxFlag == TRUE) {
        uint8 *rxSduPtr = NULL;
        if (Lin_GetStatus(0u, &rxSduPtr) == LIN_RX_OK) {
            PduInfoType rxInfo;
            rxInfo.SduDataPtr = rxSduPtr;
            rxInfo.SduLength  = LinIf_CfgPtr->Frames[PendingRxPduId].Length;
            PduR_LinIfRxIndication(PendingRxPduId, &rxInfo);
        }
        PendingRxFlag = FALSE;
    }

    /* Buoc 2: Lay thong tin Slot hien tai trong Schedule Table */
    entry = &LinIf_CfgPtr->ScheduleTable->Entries[CurrentSlotIdx];
    frame = &LinIf_CfgPtr->Frames[entry->FramePduId];

    printf("[LinIf_Sched] Slot %u | ", entry->SlotIndex);

    /* Xu ly logic Sporadic Frame: Neu khong co yeu cau truyen moi -> Bo qua Slot (Bus ranh) */
    if ((frame->FrameType == LINIF_SPORADIC) && (LinIf_SporadicPending[frame->PduId] == FALSE)) {
        printf("Sporadic Frame (PID 0x%02X): Khong co du lieu moi -> BO QUA SLOT.\n", frame->Pid);
    } else {
        Lin_PduType linPdu;
        linPdu.Pid    = frame->Pid;
        linPdu.Drc    = frame->Direction;
        linPdu.Dl     = frame->Length;
        linPdu.SduPtr = LinIf_TxBuffer[frame->PduId];

        if (frame->FrameType == LINIF_SPORADIC) {
            printf("Sporadic Frame (PID 0x%02X): CO DU LIEU MOI -> PHAT LEN BUS!\n", frame->Pid);
            LinIf_SporadicPending[frame->PduId] = FALSE; /* Xoa co sau khi da phat */
        } else {
            printf("Unconditional %s (PID 0x%02X):\n", (frame->Direction == LIN_FRAMERESPONSE_TX) ? "TX" : "RX", frame->Pid);
        }

        (void)Lin_SendFrame(0u, &linPdu);

        if (frame->Direction == LIN_FRAMERESPONSE_RX) {
            PendingRxFlag = TRUE;
            PendingRxPduId = frame->PduId;
        }
    }

    /* Buoc 3: Chuyen sang Slot ke tiep (quay vong) */
    CurrentSlotIdx = (uint8)((CurrentSlotIdx + 1u) % LinIf_CfgPtr->ScheduleTable->NumEntries);
}
