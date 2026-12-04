#ifndef LIN_H
#define LIN_H

#include "Lin_Cfg.h"

void Lin_Init(void);
Std_ReturnType Lin_SendFrame(uint8 Channel, const Lin_PduType *PduInfoPtr);
Lin_StatusType Lin_GetStatus(uint8 Channel, uint8 **Lin_SduPtr);

#endif
