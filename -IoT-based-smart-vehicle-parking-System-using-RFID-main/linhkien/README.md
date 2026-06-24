# Thư viện Linh Kiện IoT

> Ngày lưu: 2026-06-10

---

## Danh sách linh kiện

| # | Linh kiện | SL | File | Giao tiếp | Ghi chú |
| --- | --- | --- | --- | --- | --- |
| 1 | 🎯 ESP32 (ESP-WROOM-32) | 1 | [esp32-pinout.md](esp32-pinout.md) | WiFi, BLE, SPI, I2C, UART | Board chính điều khiển trung tâm |
| 2 | 📡 RFID-RC522 | 1 | [rfid-rc522.md](rfid-rc522.md) | SPI | Đầu đọc thẻ RFID/NFC 13.56MHz |
| 3 | 🖥️ LCD2004 I2C | 1 | [lcd2004-i2c.md](lcd2004-i2c.md) | I2C | Màn hình LCD 20x4 + module I2C PCF8574 |
| 4 | 👁️ IR Obstacle Sensor | **6** | [ir-obstacle-sensor.md](ir-obstacle-sensor.md) | Digital (Active-Low) | Cảm biến tránh vật cản hồng ngoại LM393 |
| 5 | ⚙️ Servo SG90 | 1 | [servo-sg90.md](servo-sg90.md) | PWM (50Hz) | Động cơ servo micro 180°, 2.5kg·cm |
| 6 | ⚡ DC-DC Buck Converter | 1 | [dc-dc-buck-12v-to-5v.md](dc-dc-buck-12v-to-5v.md) | Power | Giảm áp 12V→5V cấp nguồn toàn hệ thống |

---

## Sơ đồ hệ thống nguồn (Power Architecture)

```text
🔌 Adapter 12V          ⚡ DC-DC Buck            🎯 ESP32 + Linh kiện
┌──────────┐         ┌──────────────┐         ┌──────────────────────┐
│          │         │              │         │                      │
│  12V (+)─┼─────────┼→ IN+    OUT+┼─────────┼→ VIN/5V (ESP32)     │
│          │         │              │         │                      │
│  12V (-)─┼─────────┼→ IN-    OUT-┼─────────┼→ GND (ESP32)        │
│          │         │              │         │                      │
└──────────┘         └──────────────┘         │  ┌─────────────────┐ │
                                               │  │ LCD VCC  ← 5V   │ │
🔴 Mọi GND phải nối chung!                    │  │ Servo Đỏ ← 5V   │ │
                                               │  │ IR1~6 VCC←3.3V  │ │
                                               │  │ RC522 VCC←3.3V  │ │
                                               │  └─────────────────┘ │
                                               └──────────────────────┘
```

---

## Sơ đồ kết nối dữ liệu ESP32 ↔ Các linh kiện

```text
                   ┌─────────────────────────────────────┐
                   │            ESP32 DevKit              │
                   │                                      │
                   │  I2C Bus:                            │
                   │    GPIO21 (SDA) ──→ LCD SDA          │
                   │    GPIO22 (SCL) ──→ LCD SCL          │
                   │    5V (VIN)     ──→ LCD VCC          │
                   │    GND          ──→ LCD GND          │
                   │                                      │
                   │  VSPI Bus:                           │
                   │    GPIO23 (MOSI)──→ RC522 MOSI       │
                   │    GPIO19 (MISO)──→ RC522 MISO       │
                   │    GPIO18 (SCK) ──→ RC522 SCK        │
                   │    GPIO5  (CS)   ──→ RC522 SDA       │
                   │    GPIO4  (RST)  ──→ RC522 RST       │
                   │    3.3V          ──→ RC522 VCC       │
                   │    GND           ──→ RC522 GND       │
                   │                                      │
                   │  PWM Output:                         │
                   │    GPIO13 (PWM)  ──→ Servo Cam       │
                   │    5V (VIN)      ──→ Servo Đỏ        │
                   │    GND           ──→ Servo Nâu       │
                   │                                      │
                   │  6x IR Sensors (Digital Input):     │
                   │    GPIO15 ←── IR1 OUT                │
                   │    GPIO16 ←── IR2 OUT                │
                   │    GPIO17 ←── IR3 OUT                │
                   │    GPIO25 ←── IR4 OUT                │
                   │    GPIO26 ←── IR5 OUT                │
                   │    GPIO27 ←── IR6 OUT                │
                   │    3.3V  ──→ IR1~6 VCC (chung)      │
                   │    GND   ──→ IR1~6 GND (chung)      │
                   └─────────────────────────────────────┘
```

---

## Bảng phân chân ESP32 đã dùng

| GPIO | Linh kiện | Chức năng | Loại |
| --- | --- | --- | --- |
| GPIO4 | RFID-RC522 | RST | Digital Output |
| GPIO5 | RFID-RC522 | CS (SS) | Digital Output |
| GPIO13 | Servo SG90 | PWM Signal | PWM Output (50Hz) |
| GPIO15 | IR #1 | OUT | Digital Input |
| GPIO16 | IR #2 | OUT | Digital Input |
| GPIO17 | IR #3 | OUT | Digital Input |
| GPIO18 | RFID-RC522 | SCK | VSPI Clock |
| GPIO19 | RFID-RC522 | MISO | VSPI MISO |
| GPIO21 | LCD I2C | SDA | I2C Data |
| GPIO22 | LCD I2C | SCL | I2C Clock |
| GPIO23 | RFID-RC522 | MOSI | VSPI MOSI |
| GPIO25 | IR #4 | OUT | Digital Input |
| GPIO26 | IR #5 | OUT | Digital Input |
| GPIO27 | IR #6 | OUT | Digital Input |

> **Tổng:** 14 GPIO đã dùng / còn trống ~10 GPIO — vẫn dư để mở rộng thêm!
