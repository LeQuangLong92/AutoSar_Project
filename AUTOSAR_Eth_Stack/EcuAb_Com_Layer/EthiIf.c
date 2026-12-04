/* === EthIf.c === */
#include <stdio.h>
#include "EthIf.h"
#include "TcpIp.h"

BufReq_ReturnType EthIf_ProvideTxBuffer(uint8 CtrlIdx, uint16 FrameType, uint8 Priority, Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr) {
    (void)FrameType; (void)Priority;
    return Eth_ProvideTxBuffer(CtrlIdx, BufIdxPtr, BufPtr, LenBytePtr);
}

Std_ReturnType EthIf_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx, uint16 FrameType, boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr) {
    printf("[EthIf] Chuyen tiep TX Buffer xuong Eth_Transmit (EtherType=0x%04X).\n", FrameType);
    return Eth_Transmit(CtrlIdx, BufIdx, FrameType, TxConfirmation, LenByte, PhysAddrPtr);
}

void EthIf_RxIndication(uint8 CtrlIdx, uint16 FrameType, boolean IsBroadcast, const uint8 *PhysAddrPtr, const uint8 *DataPtr, uint16 LenByte) {
    (void)IsBroadcast;
    if (FrameType == 0x0800u) { /* IPv4 */
        printf("[EthIf] Nhan frame IPv4 -> Day con tro len TcpIp_RxIndication.\n");
        TcpIp_RxIndication(CtrlIdx, FrameType, IsBroadcast, PhysAddrPtr, DataPtr, LenByte);
    }
}