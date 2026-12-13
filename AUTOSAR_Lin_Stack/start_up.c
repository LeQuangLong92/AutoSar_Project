#include <stdint.h>

/* ============================================================================
 * KHAI BÁO CÁC HÀM & SYMBOL TỪ LINKER / MCAL / BSW / OS
 * ============================================================================ */
extern uint32_t __DATA_ROM_START[], __DATA_START[], __DATA_END[];
extern uint32_t __BSS_START[], __BSS_END[];
extern uint32_t __APP_INTC_VECTOR_BASE[];

#define INTC_IACKR_REG      (*(volatile uint32_t *)0xFFF48010UL)
#define OSDEFAULTAPPMODE    (0U)

/* Các hàm nội bộ của EcuM (sinh ra trong EcuM_Cfg.c / EcuM_Callout_Stubs.c) */
void EcuM_AL_DriverInitZero(void);
void EcuM_AL_DriverInitOne(const void *ConfigPtr);
void EcuM_AL_DriverInitTwo(const void *ConfigPtr);
void EcuM_StartupTwo(void);

/* Các hàm của OS */
void StartOS(uint8_t AppMode);
void Os_StartupHook(void);
void Os_Task_Init(void);

/* ============================================================================
 * BƯỚC 0: C RUNTIME STARTUP (Được gọi từ _app_reset_handler trong startup.s)
 * ============================================================================ */
void Startup_C_Init(void)
{
    uint32_t *pSrc = __DATA_ROM_START;
    uint32_t *pDst = __DATA_START;

    /* 1. Nạp giá trị khởi tạo từ Flash sang vùng .data trên SRAM */
    while (pDst < __DATA_END) { *pDst++ = *pSrc++; }

    /* 2. Xóa sạch vùng .bss trên SRAM về 0 */
    pDst = __BSS_START;
    while (pDst < __BSS_END)  { *pDst++ = 0U; }

    /* 3. Chuyển bảng Vector ngắt phần cứng (INTC) sang bảng ngắt của App */
    INTC_IACKR_REG = (uint32_t)__APP_INTC_VECTOR_BASE; /* Vector Table Offset Register (VECBASE) ghi địa chỉ base address của app vào thanh ghi INTC_IACK_REG */

    /* 4. Nhảy vào hàm main() */
    (void)main();
}

/* ============================================================================
 * BƯỚC 1: HÀM MAIN() -> STARTUP ONE -> STARTOS
 * ============================================================================ */
int main(void)
{
    /* Chạy toàn bộ giai đoạn tiền hệ điều hành (Pre-OS, đơn luồng, chưa có ngắt) */
    EcuM_Init();

    /* Khởi động hệ điều hành AUTOSAR OS (Hàm này KHÔNG BAO GIỜ TRẢ VỀ) */
    StartOS(OSDEFAULTAPPMODE);

    return 0;
}

/* ============================================================================
 * CHI TIẾT BÊN TRONG EcuM_Init() (STARTUP ONE)
 * Nhiệm vụ: Đánh thức phần cứng (Clock, Pin, Timer, Transceiver) trước khi OS chạy
 * ============================================================================ */
void EcuM_Init(void)
{
    /* 1. DriverInitZero: Khởi tạo các module không cần Post-Build Config */
    EcuM_AL_DriverInitZero();

    /* 2. Kiểm tra tính toàn vẹn của cấu hình Post-Build (EcuM_Config) */
    /* EcuM_DeterminePbConfiguration(); */

    /* 3. DriverInitOne: Khởi tạo toàn bộ MCAL cơ bản */
    EcuM_AL_DriverInitOne(NULL);

    /* 4. Đọc nguồn đánh thức ECU (Wakeup Source: bật chìa khóa KL15 hay có gói tin CAN đánh thức?) */
    /* EcuM_CheckWakeupSources(); */

    /* 5. Chọn chế độ khởi động mặc định cho OS (OSDEFAULTAPPMODE) */
    /* EcuM_SelectBootTarget(); */
}

void EcuM_AL_DriverInitZero(void)
{
    /* Khởi tạo bộ phát hiện lỗi phát triển (Development Error Tracer) để bắt lỗi sớm */
    Det_Init(NULL);
}

void EcuM_AL_DriverInitOne(const void *ConfigPtr)
{
    /* THỨ TỰ KHỞI TẠO MCAL BẮT BUỘC PHẢI ĐÚNG: */
    Mcu_Init(&Mcu_Config);          /* 1. Bật thạch anh ngoài, nhân xung PLL lên 80MHz/120MHz */
    Mcu_InitClock(0U);              /*    Cấp xung clock cho các ngoại vi (FlexCAN, LINFlex, PIT) */
    Port_Init(&Port_Config);        /* 2. Cấu hình chức năng chân vật lý (TX/RX cho CAN/LIN, GPIO) */
    Gpt_Init(&Gpt_Config);          /* 3. Khởi tạo Timer phần cứng (PIT) để chuẩn bị tạo Tick cho OS */
    Can_Init(&Can_Config);          /* 4. Khởi tạo thanh ghi ngoại vi FlexCAN (chưa bật ngắt) */
    Lin_Init(&Lin_Config);          /* 5. Khởi tạo thanh ghi ngoại vi LINFlex */
    Spi_Init(&Spi_Config);          /* 6. Khởi tạo SPI (nếu cần điều khiển SBC / CAN Transceiver ngoài) */
}

/* ============================================================================
 * CHI TIẾT BÊN TRONG StartOS() & AI LÀ NGƯỜI GỌI Os_Task_Init()?
 * ============================================================================ */
void StartOS(uint8_t AppMode)
{
    /* 1. OS Kernel khởi tạo cấu trúc dữ liệu nội bộ (Task Control Block, Ready Queue, Resource) */
    /* Os_InitKernel(AppMode); */

    /* 2. OS kích hoạt các Task được cấu hình thuộc tính "AUTOSTART = TRUE" trong EB tresos / ISOLAR-A.
     *    -> Chính tại đây, OS đưa Task khởi tạo (ví dụ: Os_Task_Init) vào trạng thái READY! */
    /* Os_ActivateAutostartTasks(AppMode); */

    /* 3. OS gọi hàm Hook trước khi bật ngắt (nơi cấu hình timer tick phần cứng cho OS) */
    Os_StartupHook();

    /* 4. OS bật ngắt toàn cục (Enable Interrupts) và kích hoạt bộ lập lịch (Scheduler) */
    /* Os_EnableInterrupts(); */

    /* 5. BỘ LẬP LỊCH (SCHEDULER) BẮT ĐẦU CHẠY:
     *    Vì Os_Task_Init đang ở trạng thái READY và có độ ưu tiên cao nhất,
     *    chính OS Scheduler sẽ nhảy vào gọi hàm Os_Task_Init()! */
    Os_Task_Init();

    /* Vòng lặp Idle của OS khi không có Task nào chạy */
    while (1) { /* Os_IdleLoop(); */ }
}

void Os_StartupHook(void)
{
    /* Khởi động bộ đếm phần cứng (GPT/PIT) phát ngắt định kỳ mỗi 1ms để nuôi OsCounter */
    Gpt_StartTimer(GPT_CHANNEL_OS_TICK, 1000U);
    Gpt_EnableNotification(GPT_CHANNEL_OS_TICK);
}

/* ============================================================================
 * CHI TIẾT BÊN TRONG Os_Task_Init() -> EcuM_StartupTwo() (STARTUP TWO)
 * Nhiệm vụ: Khởi tạo tầng giao tiếp (Com Stack), bộ nhớ (NvM) và kích hoạt mạng
 * ============================================================================ */
void Os_Task_Init(void)
{
    /* Gọi EcuM_StartupTwo() để hoàn tất phần khởi tạo trong môi trường đa nhiệm (Post-OS) */
    EcuM_StartupTwo();

    /* Kích hoạt các Alarm định kỳ (Cyclic Alarms) cho các MainFunction (5ms, 10ms, 20ms) */
    SetRelAlarm(OsAlarm_5ms,  1U, 5U);
    SetRelAlarm(OsAlarm_10ms, 2U, 10U);

    /* Kết thúc Task khởi tạo một lần duy nhất (Basic Task) và nhả CPU cho các Task định kỳ */
    TerminateTask();
}

void EcuM_StartupTwo(void)
{
    /* 1. Khởi tạo BSW Scheduler (quản lý vùng găng ExclusiveArea và gọi các MainFunction) */
    SchM_Init();

    /* 2. Khởi tạo BSW Mode Manager (quản lý trạng thái ECU bằng các luật Rule/Action) */
    BswM_Init(&BswM_Config);

    /* 3. DriverInitTwo: Khởi tạo toàn bộ các module BSW tầng trên (Com Stack, Memory Stack, Diag) */
    EcuM_AL_DriverInitTwo(NULL);

    /* 4. Đọc dữ liệu từ Data Flash (EEPROM ảo) lên RAM (cấu hình VIN, mã lỗi DTC cũ...)
     *    Quá trình này chạy bất đồng bộ qua nhiều chu kỳ của NvM_MainFunction() */
    NvM_ReadAll();

    /* 5. Thông báo cho BswM biết StartupTwo đã xong -> BswM sẽ kích hoạt ComM_RequestComMode(FULL_COM)
     *    để mở thông luồng truyền/nhận CAN và LIN */
    BswM_EcuM_CurrentState(ECUM_STATE_STARTUP_TWO);
}

void EcuM_AL_DriverInitTwo(const void *ConfigPtr)
{
    /* --- Communication Stack (Tầng giao tiếp) --- */
    CanIf_Init(&CanIf_Config);      /* Ánh xạ Hardware Object xuống Can Driver */
    CanTp_Init(&CanTp_Config);      /* Giao thức truyền đa khung ISO-TP cho UDS */
    CanSM_Init(&CanSM_Config);      /* Quản lý trạng thái CAN và phục hồi Bus-off */

    LinIf_Init(&LinIf_Config);      /* Nạp bảng Schedule Table cho LIN Master */
    LinSM_Init(&LinSM_Config);      /* Quản lý trạng thái mạng LIN */

    PduR_Init(&PduR_Config);        /* Nạp bảng định tuyến gói tin (Routing Table) */
    Com_Init(&Com_Config);          /* Khởi tạo buffer cho các Signal và I-PDU */
    ComM_Init(&ComM_Config);        /* Quản lý yêu cầu bật/tắt mạng từ các SW-C */

    /* --- Diagnostics & Memory Stack --- */
    Dem_Init(&Dem_Config);          /* Quản lý lưu trữ mã lỗi DTC */
    Dcm_Init(&Dcm_Config);          /* Khởi tạo bộ xử lý dịch vụ chẩn đoán UDS */
    Fee_Init(&Fee_Config);          /* Flash EEPROM Emulation */
    NvM_Init(&NvM_Config);          /* Non-Volatile Memory Manager */
}