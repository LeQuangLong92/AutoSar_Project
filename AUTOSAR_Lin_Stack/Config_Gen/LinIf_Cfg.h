#ifndef LINIF_CFG_H
#define LINIF_CFG_H
#include "Lin_Cfg.h"

#define LINIF_PDU_TX_UNCOND_CTRL    0u  /* Unconditional Frame TX */
#define LINIF_PDU_RX_UNCOND_STAT    1u  /* Unconditional Frame RX */
#define LINIF_PDU_TX_SPORADIC_DIAG  2u  /* Sporadic Frame TX */
#define LINIF_TOTAL_FRAMES          3u

typedef enum {
    LINIF_UNCONDITIONAL = 0,
    LINIF_SPORADIC
} LinIf_FrameTypeType;

typedef struct {
    PduIdType             PduId;
    LinIf_FrameTypeType   FrameType;
    Lin_FramePidType      Pid;
    Lin_FrameResponseType Direction;
    uint8                 Length;
} LinIf_FrameConfigType;

typedef struct {
    uint8     SlotIndex;
    PduIdType FramePduId;
    uint8     DelayTicks;
} LinIf_ScheduleEntryType;

typedef struct {
    uint8                          NumEntries;
    const LinIf_ScheduleEntryType *Entries;
} LinIf_ScheduleTableType;

typedef struct {
    const LinIf_FrameConfigType   *Frames;
    const LinIf_ScheduleTableType *ScheduleTable;
} LinIf_ConfigType;

extern const LinIf_ConfigType LinIf_ConfigSet_0;
#endif
