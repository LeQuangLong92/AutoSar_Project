from datetime import datetime
import serial

PORT = "COM6"      # Đổi thành cổng COM thực tế trên máy bạn
BAUDRATE = 115200
log_file = f"kernel_{datetime.now().strftime('%Y%m%d_%H%M%S')}.log"

print(f"Đang kết nối {PORT} @ {BAUDRATE}... Nhấn Ctrl+C để dừng.")
with serial.Serial(PORT, BAUDRATE, timeout=1) as ser, open(log_file, "a", encoding="utf-8", errors="replace") as f:
    while True:
        line = ser.readline().decode("utf-8", errors="replace")
        if line:
            print(line, end="")  # In trực tiếp lên màn hình để theo dõi
            f.write(line)
            f.flush()