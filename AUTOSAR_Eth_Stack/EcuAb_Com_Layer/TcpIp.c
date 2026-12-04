/* === TcpIp.c === */
#include <stdio.h>
#include <string.h>
#include "TcpIp.h"
#include "EthIf.h"
#include "SoAd.h"

#pragma pack(push, 1)
typedef struct {
    uint8  ver_ihl;
    uint8  tos;
    uint16 total_len;
    uint16 id;
    uint16 flags_offset;
    uint8  ttl;
    uint8  protocol;
    uint16 checksum;
    uint32 src_ip;
    uint32 dest_ip;
} TcpIp_Ipv4HdrType;

typedef struct {
    uint16 src_port;
    uint16 dest_port;
    uint16 length;
    uint16 checksum;
} TcpIp_UdpHdrType;
#pragma pack(pop)

static const uint32 Local_IpAddr = MAKE_IPV4(192u, 168u, 1u, 10u);
static const uint16 Local_UdpPort = 30490u;
static const uint8  Remote_MacAddr[6] = {0xAAu, 0xBBu, 0xCCu, 0xDDu, 0xEEu, 0xFFu}; /* Giả lập bảng ARP */

static uint16 TcpIp_CalcChecksum(const uint8 *buf, uint16 len) {
    uint32 sum = 0u;
    uint16 i = 0u;
    while (len > 1u) {
        sum += ((uint16)buf[i] << 8u) | (uint16)buf[i + 1u];
        i += 2u; len -= 2u;
    }
    while ((sum >> 16u) != 0u) {
        sum = (sum & 0xFFFFu) + (sum >> 16u);
    }
    return HTONS((uint16)(~sum));
}

Std_ReturnType TcpIp_UdpTransmit(TcpIp_SocketIdType SocketId, const uint8 *DataPtr, const TcpIp_SockAddrInetType *RemoteAddrPtr, uint16 TotalLength) {
    (void)SocketId;
    Eth_BufIdxType bufIdx = 0u;
    uint8 *ethBufPtr = NULL;
    uint16 ipTotalLen = (uint16)(sizeof(TcpIp_Ipv4HdrType) + sizeof(TcpIp_UdpHdrType) + TotalLength);
    uint16 reqLen = ipTotalLen;

    /* 1. Xin cấp phát TX Buffer trực tiếp từ MCAL (Zero-Copy) */
    if (EthIf_ProvideTxBuffer(0u, 0x0800u, 0u, &bufIdx, &ethBufPtr, &reqLen) != BUFREQ_OK) {
        return E_NOT_OK;
    }

    /* 2. Điền IPv4 Header & UDP Header trực tiếp vào TX Buffer */
    TcpIp_Ipv4HdrType *ipHdr  = (TcpIp_Ipv4HdrType *)ethBufPtr;
    TcpIp_UdpHdrType  *udpHdr = (TcpIp_UdpHdrType *)(ethBufPtr + sizeof(TcpIp_Ipv4HdrType));
    uint8             *payPtr = ethBufPtr + sizeof(TcpIp_Ipv4HdrType) + sizeof(TcpIp_UdpHdrType);

    ipHdr->ver_ihl      = 0x45u;
    ipHdr->tos          = 0u;
    ipHdr->total_len    = HTONS(ipTotalLen);
    ipHdr->id           = HTONS(1u);
    ipHdr->flags_offset = HTONS(0x4000u);
    ipHdr->ttl          = 64u;
    ipHdr->protocol     = 17u; /* UDP */
    ipHdr->checksum     = 0u;
    ipHdr->src_ip       = Local_IpAddr;
    ipHdr->dest_ip      = RemoteAddrPtr->addr;
    ipHdr->checksum     = TcpIp_CalcChecksum((const uint8 *)ipHdr, (uint16)sizeof(TcpIp_Ipv4HdrType));

    udpHdr->src_port    = HTONS(Local_UdpPort);
    udpHdr->dest_port   = HTONS(RemoteAddrPtr->port);
    udpHdr->length      = HTONS((uint16)(sizeof(TcpIp_UdpHdrType) + TotalLength));
    udpHdr->checksum    = 0u;

    (void)memcpy(payPtr, DataPtr, TotalLength);

    printf("[TcpIp] Da dong goi IPv4 + UDP Header (Len=%u) -> Goi EthIf_Transmit.\n", ipTotalLen);
    return EthIf_Transmit(0u, bufIdx, 0x0800u, TRUE, ipTotalLen, Remote_MacAddr);
}

void TcpIp_RxIndication(uint8 CtrlIdx, uint16 FrameType, boolean IsBroadcast, const uint8 *PhysAddrPtr, const uint8 *DataPtr, uint16 LenByte) {
    (void)CtrlIdx; (void)FrameType; (void)IsBroadcast; (void)PhysAddrPtr;
    if (LenByte < (sizeof(TcpIp_Ipv4HdrType) + sizeof(TcpIp_UdpHdrType))) return;

    const TcpIp_Ipv4HdrType *ipHdr  = (const TcpIp_Ipv4HdrType *)DataPtr;
    const TcpIp_UdpHdrType  *udpHdr = (const TcpIp_UdpHdrType *)(DataPtr + sizeof(TcpIp_Ipv4HdrType));
    const uint8             *udpPayload = DataPtr + sizeof(TcpIp_Ipv4HdrType) + sizeof(TcpIp_UdpHdrType);

    if (ipHdr->protocol == 17u) {
        uint16 payloadLen = (uint16)(NTOHS(udpHdr->length) - sizeof(TcpIp_UdpHdrType));
        TcpIp_SockAddrInetType remoteAddr;
        remoteAddr.addr = ipHdr->src_ip;
        remoteAddr.port = NTOHS(udpHdr->src_port);

        printf("[TcpIp] Boc tach UDP thanh cong (Port %u -> %u) -> Goi SoAd_RxIndication.\n",
               NTOHS(udpHdr->src_port), NTOHS(udpHdr->dest_port));
        SoAd_RxIndication(0u, &remoteAddr, udpPayload, payloadLen);
    }
}