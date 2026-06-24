# RFID-RC522 - Sơ đồ chân & Kết nối

> Module: RFID-RC522 (Chip MFRC522)
> Giao thức: SPI (mặc định), hỗ trợ I2C, UART
> Ngày lưu: 2026-06-10

---

## 1. Bảng tra cứu sơ đồ chân RFID-RC522 (Pinout)

Module RC522 hỗ trợ nhiều giao thức giao tiếp khác nhau (SPI, I2C, UART). Chức năng của từng chân được cấu hình tùy theo giao thức, cụ thể như sau:

| Tên chân trên mạch | Chức năng mặc định (SPI) | Chức năng I2C | Chức năng UART | Mô tả chức năng |
| --- | --- | --- | --- | --- |
| **SDA** | **SS** (Slave Select / Chip Enable) | SDA | RX | Chân chọn chip / Đường dữ liệu I2C / Nhận tín hiệu UART |
| **SCK** | **SCK** (Serial Clock) | SCL | - | Chân tạo xung giữ nhịp cho giao tiếp SPI / I2C |
| **MOSI** | **MOSI** (Master Out Slave In) | - | - | Đường truyền dữ liệu từ MCU sang RC522 |
| **MISO** | **MISO** (Master In Slave Out) | - | TX | Đường truyền dữ liệu từ RC522 về MCU / Gửi tín hiệu UART |
| **IRQ** | **IRQ** (Interrupt Request) | IRQ | IRQ | Chân ngắt tín hiệu (Báo hiệu khi có thẻ RFID xuất hiện) |
| **GND** | **GND** (Ground) | GND | GND | Chân nối đất (Cực âm) |
| **RST** | **RST** (Reset) | RST | RST | Chân Reset module |
| **3.3V / VCC** | **VCC** (Nguồn vào 3.3V) | VCC | VCC | **Chỉ cấp nguồn 3.3V** (Cấp 5V sẽ làm hỏng mạch) |

---

## 2. Sơ đồ kết nối với Arduino Uno R3 (Wiring Diagram - SPI)

| Chân trên RFID-RC522 | Màu dây trên sơ đồ | Chân trên Arduino Uno R3 | Ghi chú quan trọng |
| --- | --- | --- | --- |
| **SDA (SS)** | Tím | **Pin 10** | Chân chọn thiết bị SPI (Có thể thay đổi trong code) |
| **SCK** | Xanh lá | **Pin 13** | Chân SCK cố định phần cứng của Arduino Uno |
| **MOSI** | Vàng | **Pin 11** | Chân MOSI cố định phần cứng của Arduino Uno |
| **MISO** | Xanh dương | **Pin 12** | Chân MISO cố định phần cứng của Arduino Uno |
| **IRQ** | *Không kết nối* | *Để trống* | Không nhất thiết phải nối trong các code cơ bản |
| **GND** | Đen | **GND** | Chân đất chung |
| **RST** | Trắng | **Pin 9** | Chân Reset điều khiển bằng số (Có thể thay đổi trong code) |
| **VCC (3.3V)** | Xám | **3.3V** | **Bắt buộc nối vào chân 3.3V của Arduino** |

---

## 3. Lưu ý quan trọng khi lập trình (Critical Notes)

> * **Mức điện áp hoạt động:** Module RC522 hoạt động ở điện áp **3.3V**. Việc kết nối nhầm chân VCC vào cổng 5V của Arduino Uno sẽ gây cháy hoặc hỏng chip MFRC522.
> * **Cấu hình Thư viện (MFRC522.h):** Khi khởi tạo thư viện trong code Arduino, cần khai báo đúng hai chân định nghĩa lại là:
>   ```cpp
>   #define SS_PIN 10
>   #define RST_PIN 9
>   ```
> * **Chân SPI phần cứng:** Các chân `11`, `12`, `13` trên Arduino Uno R3 là các chân SPI cố định của vi điều khiển ATmega328P, không được thay đổi sang chân khác khi dùng thư viện SPI tiêu chuẩn.
