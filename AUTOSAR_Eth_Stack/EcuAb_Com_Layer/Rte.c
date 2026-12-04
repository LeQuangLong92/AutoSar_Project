/* === Rte.c === */
#include "Rte.h"
#include "Com.h"

Std_ReturnType Rte_Write_PpVehicleSpeed_Speed(uint16 Speed) {
    return Com_SendSignal(0u, &Speed);
}

Std_ReturnType Rte_Read_RpVehicleSpeed_Speed(uint16 *Speed) {
    return Com_ReceiveSignal(1u, Speed);
}