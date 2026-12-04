/* === Eth.h === */
#ifndef ETH_H
#define ETH_H
#include "ComStack_Types.h"

typedef uint8 Eth_BufIdxType;

void Eth_Init(void);
Std_ReturnType Eth_ReadMii(uint8 CtrlIdx, uint8 TrcvIdx, uint8 RegIdx, uint16 *RegValPtr);
Std_ReturnType Eth_WriteMii(uint8 CtrlIdx, uint8 TrcvIdx, uint8 RegIdx, uint16 RegVal);
BufReq_ReturnType Eth_ProvideTxBuffer(uint8 CtrlIdx, Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr);
Std_ReturnType Eth_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx, uint16 FrameType, boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr);

/* Hàm giả lập phần cứng FEC nhận frame từ dây vật lý và kích hoạt ngắt RX */
void Eth_HwSimulateRxFrame(const uint8 *rawFrame, uint16 len);
void Eth_RxIrqHdlr_0(void);
#endif