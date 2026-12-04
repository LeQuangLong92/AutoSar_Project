#include "Rte.h"
#include "Com.h"

Std_ReturnType Rte_Write_PpMotorCmd_Speed(uint8 Speed) {
    return Com_SendSignal(COM_SIG_TX_MOTOR_CMD, &Speed);
}

Std_ReturnType Rte_Write_PpSporadicEvent_AlertCode(uint8 Code) {
    return Com_SendSignal(COM_SIG_TX_SPORADIC_EVENT, &Code);
}

Std_ReturnType Rte_Read_RpSlaveStatus_Temp(uint8 *Temp) {
    return Com_ReceiveSignal(COM_SIG_RX_SLAVE_TEMP, Temp);
}
