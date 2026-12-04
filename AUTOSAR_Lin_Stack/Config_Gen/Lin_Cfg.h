#ifndef LIN_CFG_H
#define LIN_CFG_H

#include "ComStack_Types.h"

typedef uint8 Lin_FramePidType;

typedef enum {
    LIN_FRAMERESPONSE_TX = 0,
    LIN_FRAMERESPONSE_RX,
    LIN_FRAMERESPONSE_IGNORE
} Lin_FrameResponseType;

typedef struct {
    Lin_FramePidType      Pid;
    Lin_FrameResponseType Drc;
    uint8                 Dl;
    uint8                *SduPtr;
} Lin_PduType;

typedef enum {
    LIN_NOT_OK = 0,
    LIN_TX_OK,
    LIN_TX_BUSY,
    LIN_RX_OK,
    LIN_RX_NO_RESPONSE,
    LIN_OPERATIONAL
} Lin_StatusType;

#endif
