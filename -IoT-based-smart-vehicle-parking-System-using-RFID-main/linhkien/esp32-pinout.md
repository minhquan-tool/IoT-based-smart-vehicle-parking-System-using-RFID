# ESP32 (ESP-WROOM-32) - Sơ đồ chân (Pinout)

> Board: ESP32 DevKit V1 / ESP-WROOM-32 (38 chân)
> Ngày lưu: 2026-06-10

---

## 1. Bảng tra cứu chi tiết các chân (Pin Mapping Table)

Bảng này liệt kê từ dưới lên trên theo thứ tự các chân vật lý trên mạch (tương ứng với vị trí từ dưới cổng USB đi lên anten).

### Cạnh bên trái (Left Side - Từ dưới lên trên)

| Tên chân trên mạch | Loại chân chính | Chức năng ADC | Chức năng Touch / DAC / Khác | Chức năng Giao tiếp (SPI/UART) | Chức năng PWM |
| --- | --- | --- | --- | --- | --- |
| **VIN** | Power (Nguồn vào) | - | - | - | Không |
| **GND** | GND (Đất) | - | - | - | Không |
| **D13** | GPIO13 | ADC2_4 | Touch4 | HSPI_MOSI | Có |
| **D12** | GPIO12 | ADC2_5 | Touch5 | HSPI_MISO | Có |
| **D14** | GPIO14 | ADC2_6 | Touch6 | HSPI_CLK | Có |
| **D27** | GPIO27 | ADC2_7 | Touch7 | - | Có |
| **D26** | GPIO26 | ADC2_9 | DAC2 | - | Có |
| **D25** | GPIO25 | ADC2_8 | DAC1 | - | Có |
| **D33** | GPIO33 | ADC1_5 | Touch8 | XTAL32 | Có |
| **D32** | GPIO32 | ADC1_4 | Touch9 | XTAL32 | Có |
| **D35** | GPIO35 | ADC1_7 | - | Input Only | Không |
| **D34** | GPIO34 | ADC1_6 | - | Input Only | Không |
| **VN** | GPIO39 | ADC1_3 | SensVN | Input Only | Không |
| **VP** | GPIO36 | ADC1_0 | SensVP | Input Only | Không |
| **EN** | Control (Reset) | - | - | - | Không |

### Cạnh bên phải (Right Side - Từ dưới lên trên)

| Tên chân trên mạch | Loại chân chính | Chức năng ADC | Chức năng Touch / Khác | Chức năng Giao tiếp (I2C/SPI/UART) | Chức năng PWM |
| --- | --- | --- | --- | --- | --- |
| **3V3** | Power (Nguồn ra) | - | - | - | Không |
| **GND** | GND (Đất) | - | - | - | Không |
| **D15** | GPIO15 | ADC2_3 | Touch3 | HSPI_CS | Có |
| **D2** | GPIO2 | ADC2_2 | Touch2 | CS | Có |
| **D4** | GPIO4 | ADC2_0 | Touch0 | - | Có |
| **RX2** | GPIO16 | - | - | U2_RXD (UART 2) | Có |
| **TX2** | GPIO17 | - | - | U2_TXD (UART 2) | Có |
| **D5** | GPIO5 | - | - | VSPI_CS | Có |
| **D18** | GPIO18 | - | - | VSPI_CLK (SPI) | Có |
| **D19** | GPIO19 | - | - | VSPI_MISO (SPI) | Có |
| **D21** | GPIO21 | - | - | SDA (I2C) | Có |
| **RX0** | GPIO3 | - | CLK2 | U0_RXD (UART 0) | Có |
| **TX0** | GPIO1 | - | CLK3 | U0_TXD (UART 0) | Có |
| **D22** | GPIO22 | - | - | SCL (I2C) | Có |
| **D23** | GPIO23 | - | - | VSPI_MOSI (SPI) | Có |

---

## 2. Phân loại chức năng hệ thống (System Functional Groups)

### Nguồn & Điều khiển (Power & Control)

* **VIN**: Chân cấp nguồn ngoại vi (5V).
* **3V3**: Đầu ra nguồn 3.3V ổn áp (hoặc đầu vào 3.3V ổn định).
* **GND**: Chân nối đất (Ground) - Có 2 chân trên mạch.
* **EN (Enable)**: Chân Reset của chip (Kéo xuống GND để reset).

### Giao tiếp ngoại vi (Communication Interfaces)

* **I2C (Mặc định)**:
  * SDA -> `GPIO21`
  * SCL -> `GPIO22`

* **UART 0 (Dùng nạp code/Debug)**:
  * TX0 -> `GPIO1`
  * RX0 -> `GPIO3`

* **UART 2 (Dự phòng cho người dùng)**:
  * TX2 -> `GPIO17`
  * RX2 -> `GPIO16`

* **VSPI (Bộ SPI chính thường dùng)**:
  * MOSI -> `GPIO23`
  * MISO -> `GPIO19`
  * CLK -> `GPIO18`
  * CS -> `GPIO5`

* **HSPI (Bộ SPI phụ)**:
  * MOSI -> `GPIO13`
  * MISO -> `GPIO12`
  * CLK -> `GPIO14`
  * CS -> `GPIO15`

### Bộ chuyển đổi Analog & Digital

* **ADC1 (An toàn khi dùng WiFi)**: `GPIO36`, `GPIO39`, `GPIO34`, `GPIO35`, `GPIO32`, `GPIO33`.
* **ADC2 (Bị giới hạn/Không nên dùng khi bật WiFi)**: `GPIO25`, `GPIO26`, `GPIO27`, `GPIO14`, `GPIO12`, `GPIO13`, `GPIO4`, `GPIO2`, `GPIO15`.
* **DAC (Xuất tín hiệu Analog thật)**:
  * DAC1 -> `GPIO25`
  * DAC2 -> `GPIO26`

### Cảm ứng điện dung (Capacitive Touch Pins)

* Gồm 10 chân: `Touch0` (GPIO4), `Touch2` (GPIO2), `Touch3` (GPIO15), `Touch4` (GPIO13), `Touch5` (GPIO12), `Touch6` (GPIO14), `Touch7` (GPIO27), `Touch8` (GPIO33), `Touch9` (GPIO32).

---

## 3. Lưu ý quan trọng khi lập trình (Critical Notes)

> * **Chân chỉ Input (Input Only Pins):** Các chân `GPIO36 (VP)`, `GPIO39 (VN)`, `GPIO34`, `GPIO35` **không** có điện trở kéo lên/kéo xuống nội vi (internal pull-up/pull-down) và **không** thể cấu hình làm `OUTPUT`.
> * **Chân có PWM:** Hầu hết các chân GPIO đều hỗ trợ băm xung PWM (ký hiệu hình sóng lượn `~` trong sơ đồ), ngoại trừ các chân chỉ Input nêu trên.
> * **WiFi & ADC2:** Khi bật WiFi, bộ ADC2 bị giới hạn — nên ưu tiên dùng ADC1 cho các phép đo analog.
> * **Boot strapping pins:** Một số chân (GPIO0, GPIO2, GPIO5, GPIO12, GPIO15) ảnh hưởng đến chế độ boot, cần cẩn thận khi đấu nối.
