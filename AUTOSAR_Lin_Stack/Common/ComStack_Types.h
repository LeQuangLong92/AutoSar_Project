#ifndef COMSTACK_TYPES_H
#define COMSTACK_TYPES_H

typedef unsigned char       uint8;
typedef unsigned short      uint16;
typedef unsigned long       uint32;
typedef unsigned char       boolean;
typedef uint8               Std_ReturnType;
typedef uint16              PduIdType;
typedef uint16              PduLengthType;

#define TRUE        1u
#define FALSE       0u
#define E_OK        0u
#define E_NOT_OK    1u

typedef struct {
    uint8         *SduDataPtr;
    PduLengthType  SduLength;
} PduInfoType;

#endif
