Project mô phỏng đầy đủ các cơ chế cốt lõi của LIN Master:

• Schedule Table (Bảng lịch trình): Chạy theo tick chu kỳ (LinIf_MainFunction() mỗi 10ms) gồm 3 slot:

	1. Slot 0: Unconditional Frame (TX) — Master gửi lệnh điều khiển tới Slave (PID 0x10).
	2. Slot 1: Unconditional Frame (RX) — Master gửi Header (PID 0x20) để thu thập trạng thái từ Slave.
	3. Slot 2: Sporadic Frame (TX) — Master chỉ phát lên bus khi tín hiệu ở tầng Com thực sự có sự thay đổi (kích hoạt cờ TRANSMIT_REQUEST); nếu không có dữ liệu mới, slot này tự động nhường bus (bỏ qua không phát).

• Tách biệt chuẩn Cấu hình & Mã nguồn tĩnh: Đầy đủ các file *_Cfg.h và *_PBcfg.c như code generate từ ISOLAR-A và EB tresos.