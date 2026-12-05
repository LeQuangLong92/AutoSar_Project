#ifndef COMSTACK_TYPES_H
#define COMSTACK_TYPES_H

#include "Platform_Types.h"

typedef uint8   Std_ReturnType;
#define E_OK        (0u)
#define E_NOT_OK    (1u)

typedef uint16  PduIdType;
typedef uint16  PduLengthType;

typedef struct {
    uint8         *SduDataPtr;
    PduLengthType  SduLength;
} PduInfoType;

typedef enum {
    BUFREQ_OK = 0,
    BUFREQ_E_NOT_OK,
    BUFREQ_E_BUSY,
    BUFREQ_E_OVFL
} BufReq_ReturnType;

#endif /* COMSTACK_TYPES_H */