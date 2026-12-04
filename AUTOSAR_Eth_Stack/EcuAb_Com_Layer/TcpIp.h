/* === TcpIp.h === */
#ifndef TCPIP_H
#define TCPIP_H
#include "ComStack_Types.h"

typedef uint16 TcpIp_SocketIdType;
typedef struct {
    uint32 addr;
    uint16 port;
} TcpIp_SockAddrInetType;

Std_ReturnType TcpIp_UdpTransmit(TcpIp_SocketIdType SocketId, const uint8 *DataPtr, const TcpIp_SockAddrInetType *RemoteAddrPtr, uint16 TotalLength);
void TcpIp_RxIndication(uint8 CtrlIdx, uint16 FrameType, boolean IsBroadcast, const uint8 *PhysAddrPtr, const uint8 *DataPtr, uint16 LenByte);
#endif