# C theo phong cách AUTOSAR: module SigMon

Bạn viết một module AUTOSAR Classic nhỏ: giám sát thời gian nhận (timeout) của tín hiệu, giống
cơ chế "Rx deadline monitoring" mà tầng Com làm với tín hiệu CAN. Phần bạn quen trong test
hằng ngày: tín hiệu không đến đúng hạn thì xuất hiện trạng thái timeout.

## Những thứ bạn học qua bài này

- Kiểu nền tảng và `Std_ReturnType` (E_OK, E_NOT_OK) trong `Std_Types.h`
- Macro trừu tượng hóa compiler (`FUNC`, `P2VAR`, `P2CONST`, `VAR`, `P2FUNC`) trong `Compiler.h`
- Lớp bộ nhớ của module trong `Compiler_Cfg.h` (liên hệ bài map file)
- Cấu trúc module: `Xxx.h` (API, kiểu), `Xxx_Cfg.h` (cấu hình biên dịch), `Xxx.c`
- Cấu hình truyền vào lúc Init bằng con trỏ tới struct (dữ liệu cấu hình, không phải code)
- Báo lỗi phát triển qua Det, bật tắt bằng `SIGMON_DEV_ERROR_DETECT`
- Hàm `MainFunction` gọi định kỳ và callback thông báo (con trỏ hàm)
- Kiểm tra tham số, thứ tự kiểm tra, trạng thái chưa khởi tạo

## Cách làm

Chỉ sửa `SigMon.c`. Đọc kỹ phần "Quy ước hành vi" trong `SigMon.h` trước khi viết.

    gcc -std=c11 -Wall -Wextra -Wconversion -Wpedantic -o test_sigmon SigMon.c Det.c test_sigmon.c
    test_sigmon.exe

Mục tiêu: 0 FAIL và 0 cảnh báo của trình biên dịch.

## Sau khi test đạt

1. Chạy `cppcheck --enable=all --inconclusive --std=c11 SigMon.c` và xử lý cảnh báo.
2. Dùng script coverage (gcov) trong dự án của bạn để đo phủ nhánh của `SigMon.c`. Nhánh nào
   chưa được test chạm tới? Viết thêm test cho các nhánh đó.
3. Đổi `SIGMON_DEV_ERROR_DETECT` sang `STD_OFF` và biên dịch lại. Code còn dùng đúng không?
   Test nào sẽ thất bại, và vì sao điều đó là đúng?
4. Viết lại phần cộng bộ đếm sao cho chu kỳ gọi MainFunction là một tham số cấu hình thay vì
   hằng số, rồi sửa test cho khớp.
5. Thêm bản test bằng pytest và ctypes (hoặc một wrapper nhỏ) để gọi `SigMon_GetStatus` từ Python,
   luyện kỹ năng nối Python với code C của ECU.

## Quy tắc tự đặt ra (tập tư duy MISRA)

- Không malloc, không đệ quy, không biến toàn cục có thể tránh (dùng `static` trong file)
- Mỗi hàm một điểm `return`
- Hậu tố `U` cho hằng số không dấu, không trộn kiểu có dấu và không dấu
- Kiểm tra mọi con trỏ nhận từ bên ngoài trước khi dùng
- Biến khai báo ở đầu khối, mỗi biến một dòng
