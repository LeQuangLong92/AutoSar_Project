/* === Eth.c === */
#include <stdio.h>
#include <string.h>
#include "Eth.h"
#include "EthIf.h"
#include "EthTrcv.h"

/* Vùng nhớ Non-Cacheable RAM cho TX/RX Ring Buffer của khối FEC */
static uint8 Eth_TxRingBuffer[1522];
static uint8 Eth_RxRingBuffer[1522];
static uint16 Eth_RxPendingLen = 0u;
static const uint8 Ecu_MacAddr[6] = {0x02u, 0x00u, 0x00u, 0x11u, 0x22u, 0x33u};

/* Biến mô phỏng lỗi phần cứng nối nhầm chân MDIO sang SPI (Đặt = FALSE để chạy đúng) */
boolean Sim_HwMdioConnectedToSpiError = FALSE;

void Eth_Init(void) {
    (void)memset(Eth_TxRingBuffer, 0, sizeof(Eth_TxRingBuffer));
    (void)memset(Eth_RxRingBuffer, 0, sizeof(Eth_RxRingBuffer));
    printf("[Eth_MCAL] Khoi tao ENET/FEC Controller & Non-Cacheable DMA Buffers.\n");
}

Std_ReturnType Eth_ReadMii(uint8 CtrlIdx, uint8 TrcvIdx, uint8 RegIdx, uint16 *RegValPtr) {
    (void)CtrlIdx; (void)TrcvIdx; (void)RegIdx;
    if (Sim_HwMdioConnectedToSpiError == TRUE) {
        *RegValPtr = 0xFFFFu; /* Lỗi đấu nhầm chân MDIO sang SPI -> Luôn đọc ra 0xFFFF */
        return E_OK;
    }
    *RegValPtr = 0x0180u; /* Giả lập TJA1101 trả về đúng mã NXP */
    return E_OK;
}

Std_ReturnType Eth_WriteMii(uint8 CtrlIdx, uint8 TrcvIdx, uint8 RegIdx, uint16 RegVal) {
    (void)CtrlIdx; (void)TrcvIdx; (void)RegIdx; (void)RegVal;
    return E_OK;
}

BufReq_ReturnType Eth_ProvideTxBuffer(uint8 CtrlIdx, Eth_BufIdxType *BufIdxPtr, uint8 **BufPtr, uint16 *LenBytePtr) {
    (void)CtrlIdx;
    if (*LenBytePtr > 1500u) {
        return BUFREQ_E_OVFL;
    }
    *BufIdxPtr = 0u;
    /* Trả về con trỏ dịch sau 14 byte Ethernet Header để tầng trên ghi IP/UDP */
    *BufPtr = &Eth_TxRingBuffer[14];
    return BUFREQ_OK;
}

Std_ReturnType Eth_Transmit(uint8 CtrlIdx, Eth_BufIdxType BufIdx, uint16 FrameType, boolean TxConfirmation, uint16 LenByte, const uint8 *PhysAddrPtr) {
    (void)CtrlIdx; (void)BufIdx; (void)TxConfirmation;

    /* Ghi 14 byte Ethernet Header vào đầu TX Buffer */
    (void)memcpy(&Eth_TxRingBuffer[0], PhysAddrPtr, 6u);
    (void)memcpy(&Eth_TxRingBuffer[6], Ecu_MacAddr, 6u);
    Eth_TxRingBuffer[12] = (uint8)(FrameType >> 8u);
    Eth_TxRingBuffer[13] = (uint8)(FrameType & 0xFFu);

    uint16 totalLen = (uint16)(LenByte + 14u);
    if (totalLen < 60u) {
        (void)memset(&Eth_TxRingBuffer[totalLen], 0, 60u - totalLen);
        totalLen = 60u;
    }

    printf("[Eth_MCAL] DMA da nap %u bytes vao TX Buffer & kich hoat FEC.\n", totalLen);

    /* Kiểm tra trạng thái vật lý của TJA1101 */
    if (EthTrcv_GetLinkState(0u) == FALSE) {
        printf("[Eth_MCAL] CANH BAO: Du lieu da vao TX Buffer nhung TJA1101 chua Link Up -> Khong co tin hieu ra day!\n");
        return E_OK;
    }

    /* Giả lập vật lý: Đẩy frame sang bus mạng (ở đây loopback thẳng vào RX Buffer để test) */
    Eth_HwSimulateRxFrame(Eth_TxRingBuffer, totalLen);
    return E_OK;
}

void Eth_HwSimulateRxFrame(const uint8 *rawFrame, uint16 len) {
    (void)memcpy(Eth_RxRingBuffer, rawFrame, len);
    Eth_RxPendingLen = len;
    /* Phần cứng FEC bật cờ ngắt RXF -> Kích hoạt ISR Cat 2 */
    Eth_RxIrqHdlr_0();
}

void Eth_RxIrqHdlr_0(void) {
    printf("[Eth_MCAL_ISR] Ngat RX xay ra! Truyen con tro Zero-Copy len EthIf.\n");
    uint16 frameType = ((uint16)Eth_RxRingBuffer[12] << 8u) | (uint16)Eth_RxRingBuffer[13];
    /* Truyền con trỏ trỏ tới phần Payload sau Ethernet Header (byte thứ 14) */
    EthIf_RxIndication(0u, frameType, FALSE, &Eth_RxRingBuffer[6], &Eth_RxRingBuffer[14], (uint16)(Eth_RxPendingLen - 14u));
}