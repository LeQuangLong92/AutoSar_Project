#include "LinIf_Cfg.h"

/* Dinh nghia 3 Frame LIN (PID da kem 2 bit Parity) */
static const LinIf_FrameConfigType LinIf_FrameList[LINIF_TOTAL_FRAMES] = {
    [LINIF_PDU_TX_UNCOND_CTRL]   = { .PduId = 0u, .FrameType = LINIF_UNCONDITIONAL, .Pid = 0x50u, .Direction = LIN_FRAMERESPONSE_TX, .Length = 4u },
    [LINIF_PDU_RX_UNCOND_STAT]   = { .PduId = 1u, .FrameType = LINIF_UNCONDITIONAL, .Pid = 0x21u, .Direction = LIN_FRAMERESPONSE_RX, .Length = 4u },
    [LINIF_PDU_TX_SPORADIC_DIAG] = { .PduId = 2u, .FrameType = LINIF_SPORADIC,      .Pid = 0xE2u, .Direction = LIN_FRAMERESPONSE_TX, .Length = 4u }
};

/* Bang Schedule Table gom 3 Slot chay tuan tu */
static const LinIf_ScheduleEntryType LinIf_SchedEntries[] = {
    { .SlotIndex = 0u, .FramePduId = LINIF_PDU_TX_UNCOND_CTRL,   .DelayTicks = 1u },
    { .SlotIndex = 1u, .FramePduId = LINIF_PDU_RX_UNCOND_STAT,   .DelayTicks = 1u },
    { .SlotIndex = 2u, .FramePduId = LINIF_PDU_TX_SPORADIC_DIAG, .DelayTicks = 1u }
};

static const LinIf_ScheduleTableType LinIf_MainSchedule = {
    .NumEntries = 3u,
    .Entries    = LinIf_SchedEntries
};

const LinIf_ConfigType LinIf_ConfigSet_0 = {
    .Frames        = LinIf_FrameList,
    .ScheduleTable = &LinIf_MainSchedule
};
