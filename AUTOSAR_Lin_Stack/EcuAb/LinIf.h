#ifndef LINIF_H
#define LINIF_H

#include "LinIf_Cfg.h"

void LinIf_Init(const LinIf_ConfigType *ConfigPtr);
Std_ReturnType LinIf_Transmit(PduIdType LinTxPduId, const PduInfoType *PduInfoPtr);
void LinIf_MainFunction(void);

#endif
