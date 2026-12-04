/* === SoAd.c === */
#include <stdio.h>
#include "SoAd.h"
#include "PduR.h"

/* Bảng ánh xạ Socket Connection (IP đích + Port đích) */
static const TcpIp_SockAddrInetType SoAd_SocketConfig = {
    .addr = MAKE_IPV4(192u, 168u, 1u, 20u),
    .port = 30491u
};

Std_ReturnType SoAd_IfTransmit(PduIdType TxPduId, const PduInfoType *PduInfoPtr) {
    (void)TxPduId;
    printf("[SoAd] Anh xa PduId=%u sang Socket 192.168.1.20:30491 -> Goi TcpIp_UdpTransmit.\n", TxPduId);
    return TcpIp_UdpTransmit(0u, PduInfoPtr->SduDataPtr, &SoAd_SocketConfig, PduInfoPtr->SduLength);
}

void SoAd_RxIndication(TcpIp_SocketIdType SocketId, const TcpIp_SockAddrInetType *RemoteAddrPtr, const uint8 *BufPtr, uint16 Length) {
    (void)SocketId; (void)RemoteAddrPtr;
    PduInfoType pduInfo;
    pduInfo.SduDataPtr = (uint8 *)BufPtr;
    pduInfo.SduLength  = Length;

    printf("[SoAd] Anh xa Socket sang RxPduId=0 -> Goi PduR_SoAdIfRxIndication.\n");
    PduR_SoAdIfRxIndication(0u, &pduInfo);
}