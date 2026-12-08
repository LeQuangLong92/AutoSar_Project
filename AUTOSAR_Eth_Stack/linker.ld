/* ============================================================================
 * Linker Script mẫu cho NXP MPC5xxx / ST SPC56 (GCC / Hightec Toolchain)
 * Bao gồm phân vùng SRAM Cacheable và Non-Cacheable cho DMA (Ethernet/SPI)
 * ============================================================================ */

ENTRY(_start)

MEMORY
{
    /* 1. Bộ nhớ Flash nội (Chứa mã lệnh & hằng số) */
    int_flash             (rx)  : ORIGIN = 0x00000000, LENGTH = 0x00100000 /* 1 MB */

    /* 2. Vùng SRAM chính (Có bật dCache để đạt hiệu năng CPU cao nhất) */
    int_sram_cacheable    (rwx) : ORIGIN = 0x40000000, LENGTH = 0x00038000 /* 224 KB */

    /* 3. Vùng SRAM Non-Cacheable (Dành riêng cho DMA: Eth TxBD/RxBD, Buffers) */
    /* Lưu ý: Địa chỉ ORIGIN và LENGTH phải căn chỉnh lũy thừa của 2 (VD: 32KB = 0x8000)
     * để khớp với yêu cầu phân trang của MMU (MPC56) hoặc SMPU (MPC57) */
    int_sram_no_cacheable (rwx) : ORIGIN = 0x40038000, LENGTH = 0x00008000 /* 32 KB */
}

/* Định nghĩa kích thước Stack & Heap */
__STACK_SIZE = 0x2000; /* 8 KB */
__HEAP_SIZE  = 0x1000; /* 4 KB */

SECTIONS
{
    /* -------------------- PHÂN VÙNG FLASH -------------------- */
    .text : ALIGN(16)
    {
        KEEP(*(.boot_header))   /* Bảng RCHW (Reset Configuration Half Word) cho MPC5 */
        KEEP(*(.startup))       /* Mã khởi động _start */
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata.*)
        . = ALIGN(16);
    } > int_flash

    /* Lưu địa chỉ cuối cùng trên Flash để copy dữ liệu khởi tạo (.data) lúc Startup */
    __DATA_ROM_START = .;

    /* -------------------- PHÂN VÙNG SRAM (CACHEABLE) -------------------- */
    .data : AT(__DATA_ROM_START) ALIGN(16)
    {
        __DATA_RAM_START = .;
        *(.data)
        *(.data.*)
        . = ALIGN(16);
        __DATA_RAM_END = .;
    } > int_sram_cacheable

    .bss (NOLOAD) : ALIGN(16)
    {
        __BSS_START = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(16);
        __BSS_END = .;
    } > int_sram_cacheable

    /* Vùng Stack & Heap nằm ở cuối SRAM Cacheable */
    .stack (NOLOAD) : ALIGN(16)
    {
        __HEAP_START = .;
        . += __HEAP_SIZE;
        __HEAP_END = .;

        __STACK_END = .;
        . += __STACK_SIZE;
        __STACK_TOP = .;    /* Con trỏ Stack (r1) khởi tạo từ đỉnh đi xuống */
    } > int_sram_cacheable

    /* -------------------- PHÂN VÙNG SRAM (NON-CACHEABLE) -------------------- */
    /* Toàn bộ Buffer Descriptor (TxBD/RxBD) và Eth/SPI Buffers của MCAL sẽ vào đây */
    .mcal_bss_no_cacheable (NOLOAD) : ALIGN(32)
    {
        /* Xuất 2 Symbol để code Startup cấu hình MMU/SMPU đọc tự động */
        __NON_CACHEABLE_START = .;

        *(.mcal_bss_no_cacheable)
        *(.mcal_bss_no_cacheable.*)
        *(.eth_no_cacheable)

        /* Căn chỉnh 32 bytes (đúng 1 Cache Line của lõi PowerPC e200) */
        . = ALIGN(32);
        __NON_CACHEABLE_END = .;
    } > int_sram_no_cacheable

    /* (Tùy chọn) Nếu có biến Non-Cacheable cần giá trị khởi tạo khác 0 */
    __NON_CACHEABLE_DATA_ROM = __DATA_ROM_START + (__DATA_RAM_END - __DATA_RAM_START);
    .mcal_data_no_cacheable : AT(__NON_CACHEABLE_DATA_ROM) ALIGN(32)
    {
        __NON_CACHEABLE_DATA_START = .;
        *(.mcal_data_no_cacheable)
        *(.mcal_data_no_cacheable.*)
        . = ALIGN(32);
        __NON_CACHEABLE_DATA_END = .;
    } > int_sram_no_cacheable
}