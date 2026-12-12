/* 1. Điểm bắt đầu thực thi chương trình (Entry Point) */
ENTRY(_reset_handler)

/* 2. Định nghĩa các vùng nhớ vật lý trên chip SPC56EC74 (theo RM0070) */
MEMORY
{
    /* Vùng Boot Header chứa RCW (Reset Configuration Word) và địa chỉ Reset tại 0x00000000 */
    BOOT_FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 0x00000010

    /* Code Flash chính (ví dụ cấu hình 1.5MB = 0x180000, trừ đi 16 byte đầu của Boot Header) */
    CODE_FLASH (rx)  : ORIGIN = 0x00000010, LENGTH = 0x0017FFF0

    /* Data Flash dùng để giả lập EEPROM (64 KB) */
    DATA_FLASH (r)   : ORIGIN = 0x00800000, LENGTH = 0x00010000

    /* SRAM nội bộ trên dòng PowerPC SPC56 bắt đầu tại 0x40000000 (192 KB = 0x30000) */
    SRAM       (rwx) : ORIGIN = 0x40000000, LENGTH = 0x00030000
}

/* Định nghĩa kích thước Stack (ví dụ 8 KB) */
__STACK_SIZE = 0x2000;

/* 3. Phân bổ các section từ file object (.o) vào vùng nhớ vật lý */
SECTIONS
{
    /* --- VÙNG FLASH --- */

    /* Boot Header bắt buộc nằm ngay byte đầu tiên 0x00000000 để BAM (Boot Assist Module) đọc khi Reset */
    .boot_header :
    {
        KEEP(*(.boot_header))
    } > BOOT_FLASH

    /* Bảng Vector ngắt phần mềm (INTC Vector Table) - Bắt buộc căn lề 4KB (4096 bytes) trên SPC56 */
    .isr_vector ALIGN(4096) :
    {
        __INTC_VECTOR_BASE = .;
        KEEP(*(.isr_vector))
    } > CODE_FLASH

    /* Mã lệnh chương trình (.text) và code khởi động (.startup) */
    .text ALIGN(16) :
    {
        *(.startup)
        *(.text)
        *(.text.*)
    } > CODE_FLASH

    /* Dữ liệu hằng số chỉ đọc (.rodata: biến const, bảng cấu hình CAN/LIN...) */
    .rodata ALIGN(16) :
    {
        *(.rodata)
        *(.rodata.*)
    } > CODE_FLASH

    /* --- VÙNG SRAM --- */

    /* Biến toàn cục/static có giá trị khởi tạo khác 0 (.data) */
    /* VMA nằm ở SRAM, nhưng LMA (giá trị gốc) được lưu nối tiếp trong CODE_FLASH nhờ 'AT > CODE_FLASH' */
    .data ALIGN(16) :
    {
        __DATA_START = .;
        *(.data)
        *(.data.*)
        __DATA_END = .;
    } > SRAM AT > CODE_FLASH

    /* Lấy địa chỉ gốc của .data trong Flash để Startup code copy sang RAM lúc khởi động */
    __DATA_ROM_START = LOADADDR(.data);

    /* Biến toàn cục/static chưa khởi tạo hoặc bằng 0 (.bss) - Chỉ chiếm SRAM, không tốn Flash */
    .bss ALIGN(16) (NOLOAD) :
    {
        __BSS_START = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        __BSS_END = .;
    } > SRAM

    /* Cấp phát vùng Stack ở cuối SRAM (tăng trưởng từ địa chỉ cao xuống thấp) */
    .stack ALIGN(16) (NOLOAD) :
    {
        __STACK_END = .;
        . += __STACK_SIZE;
        __STACK_TOP = .; /* Thanh ghi R1 (Stack Pointer của PowerPC) sẽ trỏ vào đây lúc startup */
    } > SRAM
}