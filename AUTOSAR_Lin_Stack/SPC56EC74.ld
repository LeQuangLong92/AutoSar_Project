/* 1. Điểm bắt đầu của chương trình Application (nơi Bootloader sẽ nhảy tới) */
ENTRY(_app_reset_handler)

/* 2. Bản đồ phân vùng bộ nhớ vật lý trên SPC56EC74 (1.5 MB Flash, 192 KB SRAM) */
MEMORY
{
    /* --- VÙNG DÀNH RIÊNG CHO BOOTLOADER (App tuyệt đối không đè vào vùng này) --- */
    /* 0x00000000 - 0x0000000F : Boot Header (RCW + địa chỉ khởi động Bootloader)  */
    /* 0x00000010 - 0x0001FFFF : Chương trình Flash Bootloader (128 KB)            */
    BOOT_RESERVED (rx) : ORIGIN = 0x00000000, LENGTH = 0x00020000

    /* --- VÙNG DÀNH CHO APPLICATION (Bắt đầu từ 0x00020000) --- */
    /* App Header (256 bytes): Chứa cờ App Valid Flag, phiên bản SW và mã CRC32 */
    APP_HEADER    (rx) : ORIGIN = 0x00020000, LENGTH = 0x00000100

    /* Vùng chứa code và hằng số của Application (từ 0x00020100 đến hết 1.5 MB Flash) */
    APP_FLASH     (rx) : ORIGIN = 0x00020100, LENGTH = 0x0015FF00

    /* Data Flash dùng để giả lập EEPROM (lưu DTC, DID cấu hình - 64 KB) */
    DATA_FLASH    (r)  : ORIGIN = 0x00800000, LENGTH = 0x00010000

    /* --- VÙNG SRAM (192 KB bắt đầu tại 0x40000000) --- */
    /* Vùng RAM dùng chung (Shared RAM) 64 bytes để Bootloader và App giao tiếp */
    /* Ví dụ: App ghi cờ "Programming Session Request" vào đây trước khi Reset sang Boot */
    SHARED_RAM   (rwx) : ORIGIN = 0x40000000, LENGTH = 0x00000040

    /* SRAM chính dành cho Application (biến toàn cục, Stack) */
    APP_SRAM     (rwx) : ORIGIN = 0x40000040, LENGTH = 0x0002FFC0
}

/* Khai báo kích thước Stack cho App (8 KB) */
__STACK_SIZE = 0x2000;

/* 3. Phân bổ các section từ file object (.o) của App vào vùng nhớ */
SECTIONS
{
    /* --- PHÂN BỔ TRÊN FLASH --- */

    /* Header của App tại 0x00020000 để Bootloader kiểm tra trước khi nhảy vào App */
    .app_header :
    {
        KEEP(*(.app_header))
    } > APP_HEADER

    /* Bảng Vector ngắt riêng của App (INTC Vector Table) - Căn lề 4KB (0x00021000) */
    .isr_vector ALIGN(4096) :
    {
        __APP_INTC_VECTOR_BASE = .;
        KEEP(*(.isr_vector))
    } > APP_FLASH

    /* Toàn bộ mã lệnh chương trình AUTOSAR (SWC, RTE, BSW, MCAL, OS) */
    .text ALIGN(16) :
    {
        __APP_CODE_START = .;
        *(.startup)
        *(.text)
        *(.text.*)
        __APP_CODE_END = .;
    } > APP_FLASH

    /* Dữ liệu hằng số chỉ đọc (bảng cấu hình CanIf_Cfg, LinIf_Cfg, biến const...) */
    .rodata ALIGN(16) :
    {
        *(.rodata)
        *(.rodata.*)
    } > APP_FLASH

    /* --- PHÂN BỔ TRÊN SRAM --- */

    /* Vùng Shared RAM giữa Boot và App (NOLOAD để không bị xóa mất cờ khi Reset mềm) */
    .shared_ram (NOLOAD) :
    {
        KEEP(*(.shared_ram))
    } > SHARED_RAM

    /* Biến toàn cục/static có giá trị khởi tạo khác 0 (.data) */
    .data ALIGN(16) :
    {
        __DATA_START = .;
        *(.data)
        *(.data.*)
        __DATA_END = .;
    } > APP_SRAM AT > APP_FLASH

    /* Địa chỉ gốc trong Flash của vùng .data để Startup code của App copy sang SRAM */
    __DATA_ROM_START = LOADADDR(.data);

    /* Biến toàn cục/static chưa khởi tạo hoặc bằng 0 (.bss) */
    .bss ALIGN(16) (NOLOAD) :
    {
        __BSS_START = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        __BSS_END = .;
    } > APP_SRAM

    /* Vùng Stack của Application nằm ở cuối SRAM */
    .stack ALIGN(16) (NOLOAD) :
    {
        __STACK_END = .;
        . += __STACK_SIZE;
        __STACK_TOP = .; /* Nạp vào thanh ghi R1 (Stack Pointer) khi App khởi động */
    } > APP_SRAM
}