/* === Rte.h === */
#ifndef RTE_H
#define RTE_H
#include "ComStack_Types.h"

Std_ReturnType Rte_Write_PpVehicleSpeed_Speed(uint16 Speed);
Std_ReturnType Rte_Read_RpVehicleSpeed_Speed(uint16 *Speed);
#endif