/* === EthIf.h === */
#ifndef ETHIF_H
#define ETHIF_H
#include "Eth.h"

BufReq_ReturnType EthIf_ProvideTxBuffer(uint8 CtrlIdx, uint16 FrameType, uint8 Priority, Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr);
Std_ReturnType EthIf_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx, uint16 FrameType, boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr);
void EthIf_RxIndication(uint8 CtrlIdx, uint16 FrameType, boolean IsBroadcast, const uint8 *PhysAddrPtr, const uint8 *DataPtr, uint16 LenByte);
#endif