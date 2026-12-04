#include <stdio.h>
#include "Eth.h"
#include "EthTrcv.h"

/* Khai báo các Runnable của SWC */
extern void Swc_Runnable_Tx_10ms(void);
extern void Swc_Runnable_Rx_10ms(void);
extern boolean Sim_HwMdioConnectedToSpiError;

int main(void) {
    printf("--- 1. KHOI TAO ECU (BSW & MCAL) ---\n");
    Eth_Init();
    EthTrcv_Init(); /* Kiểm tra giao tiếp MDIO với TJA1101 */

    printf("\n--- 2. CHAY TASK CHU KY 10ms (TRUYEN & NHAN) ---\n");
    Swc_Runnable_Tx_10ms();
    Swc_Runnable_Rx_10ms();

    printf("--- 3. MO PHONG LAI LOI PHAN CUNG DAU NHAM CHAN MDIO SANG SPI ---\n");
    Sim_HwMdioConnectedToSpiError = TRUE;
    Eth_Init();
    EthTrcv_Init(); /* Sẽ báo lỗi PHY ID = 0xFFFF và không Link Up */
    Swc_Runnable_Tx_10ms(); /* Dữ liệu vẫn vào TX Buffer nhưng bị chặn ở TJA1101! */

    return 0;
}