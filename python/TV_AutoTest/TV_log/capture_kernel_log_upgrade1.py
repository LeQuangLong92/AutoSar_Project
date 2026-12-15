from collections import deque
from datetime import datetime
import os
import re
import serial

PORT = "COM6"
BAUDRATE = 115200

# Tạo thư mục chứa log theo từng phiên chạy
session_id = datetime.now().strftime("%Y%m%d_%H%M%S")
log_dir = f"log_{session_id}"
os.makedirs(log_dir, exist_ok=True)

RAW_LOG_FILE = os.path.join(log_dir, f"full_kernel_{session_id}.log")
ERROR_LOG_FILE = os.path.join(log_dir, f"ERROR_summary_{session_id}.log")

# Danh sách từ khóa lỗi (không phân biệt hoa thường)
ERROR_PATTERNS = [
    r"kernel panic",
    r"internal error:\s*oops",
    r"\boops:",
    r"call trace:",
    r"unable to handle kernel",
    r"segfault",
    r"oom-killer",
    r"out of memory",
    r"watchdog:\s*bug",
    r"rcu_sched self-detected stall",
    r"hardware error",
    r"i/o error",
    r"failed to mount",
]
error_regex = re.compile("|".join(ERROR_PATTERNS), re.IGNORECASE)

# Bộ đệm lưu 10 dòng gần nhất trước khi xảy ra lỗi
context_buffer = deque(maxlen=10)
post_error_lines = 0  # Số dòng cần ghi thêm sau khi phát hiện lỗi

print(f"Đang kết nối {PORT} @ {BAUDRATE}...")
print(f"- Full log : {RAW_LOG_FILE}")
print(f"- Error log: {ERROR_LOG_FILE}")
print("Nhấn Ctrl+C để dừng.\n")

try:
    with (
        serial.Serial(PORT, BAUDRATE, timeout=1) as ser,
        open(RAW_LOG_FILE, "a", encoding="utf-8", errors="replace") as f_raw,
        open(ERROR_LOG_FILE, "a", encoding="utf-8", errors="replace") as f_err,
    ):
        while True:
            raw_bytes = ser.readline()
            if not raw_bytes:
                continue

            line = raw_bytes.decode("utf-8", errors="replace").rstrip("\r\n")
            pc_time = datetime.now().strftime("%Y-%m-%d %H:%M:%S.%f")[:-3]
            formatted_line = f"[{pc_time}] {line}"

            # 1. In ra màn hình và ghi vào file Full Log
            print(formatted_line)
            f_raw.write(formatted_line + "\n")
            f_raw.flush()

            # 2. Kiểm tra từ khóa lỗi
            if error_regex.search(line):
                print(
                    f"\n>>> [CẢNH BÁO LỖI] Đã ghi vào {ERROR_LOG_FILE} <<<\n"
                )
                f_err.write("\n" + "=" * 60 + "\n")
                f_err.write(f"PHÁT HIỆN LỖI LÚC: {pc_time}\n")
                f_err.write("--- 10 dòng trước khi lỗi ---\n")
                for prev in context_buffer:
                    f_err.write(prev + "\n")
                f_err.write("--- Dòng lỗi & log tiếp theo ---\n")
                f_err.write(formatted_line + "\n")
                f_err.flush()

                # Ghi tiếp thêm 20 dòng sau lỗi (để lấy trọn vẹn Call Trace / thanh ghi CPU)
                post_error_lines = 20
                context_buffer.clear()

            elif post_error_lines > 0:
                f_err.write(formatted_line + "\n")
                f_err.flush()
                post_error_lines -= 1
            else:
                context_buffer.append(formatted_line)

except KeyboardInterrupt:
    print("\nĐã dừng thu log an toàn và đóng cổng COM.")