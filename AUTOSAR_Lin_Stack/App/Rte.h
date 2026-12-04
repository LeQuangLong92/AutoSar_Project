#ifndef RTE_H
#define RTE_H

#include "ComStack_Types.h"

Std_ReturnType Rte_Write_PpMotorCmd_Speed(uint8 Speed);
Std_ReturnType Rte_Write_PpSporadicEvent_AlertCode(uint8 Code);
Std_ReturnType Rte_Read_RpSlaveStatus_Temp(uint8 *Temp);

#endif
