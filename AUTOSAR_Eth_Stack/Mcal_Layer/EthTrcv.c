/* === EthTrcv.c === */
#include <stdio.h>
#include "EthTrcv.h"
#include "Eth.h"

static boolean Trcv_LinkUp = FALSE;

void EthTrcv_Init(void) {
    uint16 phyId = 0u;
    /* Đọc thanh ghi ID (0x02) của TJA1101 qua giao tiếp SMI (MDC/MDIO) */
    if (Eth_ReadMii(0u, 0u, 0x02u, &phyId) == E_OK) {
        if (phyId == 0x0180u) { /* Mã định danh chuẩn của NXP TJA1101 */
            /* Ghi thanh ghi điều khiển bật NORMAL mode & LINK_CONTROL = 1 */
            (void)Eth_WriteMii(0u, 0u, 0x11u, 0x0001u);
            Trcv_LinkUp = TRUE;
            printf("[EthTrcv] TJA1101 Init OK (ID=0x%04X) -> LINK UP!\n", phyId);
        } else {
            printf("[EthTrcv] ERROR: Sai PHY ID (0x%04X) - Kiem tra lai chan MDC/MDIO!\n", phyId);
        }
    }
}

boolean EthTrcv_GetLinkState(uint8 TrcvIdx) {
    (void)TrcvIdx;
    return Trcv_LinkUp;
}