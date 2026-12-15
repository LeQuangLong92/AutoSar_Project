from collections import deque
from datetime import datetime
import os
import re
import time
import serial

class UartHandler:

    def __init__(
        self,
        port: str,
        baudrate: int,
        timeout: float,
        log_dir: str,
        fatal_patterns: list[str],
        context_lines: int = 10,
    ):
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.ser = None

        # Compile regex cho cac loi nghiem trong
        self.fatal_regex = re.compile("|".join(fatal_patterns), re.IGNORECASE)
        self.context_buffer = deque(maxlen=context_lines)

        # Tao file log cho phien chay hien tai
        os.makedirs(log_dir, exist_ok=True)
        session_ts = datetime.now().strftime("%Y%m%d_%H%M%S")
        self.raw_log_path = os.path.join(log_dir, f"uart_full_{session_ts}.log")
        self.raw_file = None

    def connect(self):
        """Mo cong Serial va file ghi log."""
        self.ser = serial.Serial(self.port, self.baudrate, timeout=self.timeout)
        self.raw_file = open(
            self.raw_log_path, "a", encoding="utf-8", errors="replace"
        )

    def close(self):
        """Dong cong Serial va file log an toan."""
        if self.ser and self.ser.is_open:
            self.ser.close()
        if self.raw_file and not self.raw_file.closed:
            self.raw_file.close()

    def clear_buffer(self):
        """Xoa sach du lieu cu trong bo dem UART truoc moi test case."""
        if self.ser and self.ser.is_open:
            self.ser.reset_input_buffer()
            self.ser.reset_output_buffer()
        self.context_buffer.clear()

    def send_command(self, cmd: str):
        """Gui lenh xuong console TV qua UART (neu TV mo shell)."""
        if self.ser and self.ser.is_open:
            self.ser.write(f"{cmd}\n".encode("utf-8"))
            self.ser.flush()

    def wait_for_pattern(self, expected_regex: str, timeout_sec: float = 20.0):
        """
        Doc log UART lien tuc cho den khi:
        - Bat duoc pattern ky vong -> tra ve (True, elapsed_sec, logs, None)
        - Phat hien loi nghiem trong -> tra ve (False, elapsed_sec, logs, fatal_msg)
        - Het thoi gian timeout -> tra ve (False, elapsed_sec, logs, "TIMEOUT")
        """
        target = re.compile(expected_regex, re.IGNORECASE)
        start_time = time.perf_counter()
        captured_logs = []

        while (time.perf_counter() - start_time) < timeout_sec:
            raw = self.ser.readline()
            if not raw:
                continue

            line = raw.decode("utf-8", errors="replace").rstrip("\r\n")
            pc_time = datetime.now().strftime("%H:%M:%S.%f")[:-3]
            elapsed = time.perf_counter() - start_time
            formatted = f"[{pc_time} | +{elapsed:5.2f}s] {line}"

            # Luu vao file raw log tong
            if self.raw_file:
                self.raw_file.write(formatted + "\n")
                self.raw_file.flush()

            captured_logs.append(formatted)
            self.context_buffer.append(formatted)

            # 1. Kiem tra loi nghiem trong (Kernel panic, Oops, mt7921 timeout...)
            if self.fatal_regex.search(line):
                context_dump = "\n".join(self.context_buffer)
                return False, elapsed, captured_logs, f"FATAL_ERROR: {line}\n--- Context ---\n{context_dump}"

            # 2. Kiem tra dieu kien Pass
            if target.search(line):
                return True, elapsed, captured_logs, None

        return False, time.perf_counter() - start_time, captured_logs, "TIMEOUT"