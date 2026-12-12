    .section .startup, "ax"
    .global _app_reset_handler
    .extern Startup_C_Init      /* Hàm viết bằng C ở Bước 2 */
    .extern __STACK_TOP         /* Symbol lấy từ file Linker Script (.ld) */

_app_reset_handler:
    wrteei  0                   /* 1. Tắt ngắt toàn cục (PowerPC instruction) */

    /* 2. Nạp địa chỉ đỉnh Stack (__STACK_TOP) vào thanh ghi R1 (Stack Pointer) */
    lis     r1, __STACK_TOP@h
    ori     r1, r1, __STACK_TOP@l

    /* (Trên SPC56: Chạy vòng lặp xóa SRAM 64-bit để khởi tạo bit kiểm tra lỗi ECC) */

    /* 3. Đã có Stack hợp lệ -> Gọi thẳng sang hàm C để xử lý phần còn lại */
    bl      Startup_C_Init