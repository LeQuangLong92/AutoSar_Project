/* === SoAd.h === */
#ifndef SOAD_H
#define SOAD_H
#include "ComStack_Types.h"
#include "TcpIp.h"

Std_ReturnType SoAd_IfTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr);
void SoAd_RxIndication(TcpIp_SocketIdType SocketId, const TcpIp_SockAddrInetType *RemoteAddrPtr, const uint8 *BufPtr, uint16 Length);
#endif