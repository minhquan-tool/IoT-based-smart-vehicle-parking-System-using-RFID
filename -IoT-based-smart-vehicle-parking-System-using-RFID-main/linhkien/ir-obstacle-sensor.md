# Cảm biến tránh vật cản hồng ngoại (IR Obstacle Avoidance Sensor) x6

> IC chính: LM393 (Bộ so sánh kép)
> Giao thức: Digital Output (3 chân)
> Số lượng: **6 con**
> Ngày lưu: 2026-06-10

---

## 1. Bảng tra cứu sơ đồ chân (Pinout Mapping)

Cảm biến này sử dụng giao tiếp digital đơn giản với cấu trúc gồm 3 chân kết nối đầu ra (từ trên xuống dưới theo hướng nhìn trực diện vào header):

| Tên chân trên mạch | Loại chân | Mức tín hiệu / Điện áp | Mô tả chức năng |
| --- | --- | --- | --- |
| **VCC** | Power | 3.3V ~ 6V DC | Chân cấp nguồn dương cho cảm biến hoạt động. |
| **GND** | Ground | 0V | Chân nối đất (Cực âm của nguồn điện). |
| **OUT** | Output (Digital) | Mức Thấp (0V) / Mức Cao (VCC) | Ngõ ra tín hiệu số báo trạng thái có/không có vật cản. |

---

## 2. Thông số kỹ thuật chi tiết (Technical Specifications)

| Thông số | Giá trị |
| --- | --- |
| **IC so sánh chính** | LM393 |
| **Điện áp hoạt động** | 3.3V – 6V DC |
| **Dòng tiêu thụ (3.3V)** | 23 mA |
| **Dòng tiêu thụ (5.0V)** | 43 mA |
| **Góc hoạt động hiệu quả** | 35° |
| **Khoảng cách phát hiện** | 2 cm → 30 cm (có thể điều chỉnh) |
| **Kích thước board** | 3.2cm x 1.4cm |

---

## 3. Hệ thống đèn LED chỉ báo

| LED | Màu | Ý nghĩa |
| --- | --- | --- |
| **Power LED** | Đỏ | Sáng khi cảm biến được cấp nguồn đầy đủ |
| **Obstacle LED** | Xanh/Vàng | Sáng khi phát hiện thấy vật cản trong phạm vi cấu hình |

---

## 4. Thành phần phần cứng trên bo mạch

* **IR Emitter LED (Màu trắng/trong suốt):** Đèn LED phát ra chùm tia hồng ngoại liên tục hướng về phía trước.
* **IR Receiver (Màu đen):** Mắt thu hồng ngoại, nhận lại tia sáng phản xạ ngược từ vật cản.
* **Distance Adjust (Biến trở):** Núm xoay tinh chỉnh độ nhạy (điều chỉnh khoảng cách xa hay gần để kích hoạt cảm biến).

---

## 5. Nguyên lý logic ngõ ra (Control Logic for AI)

Cảm biến hoạt động theo cơ chế vật lý phản xạ ánh sáng và xuất tín hiệu logic đảo (**Active-Low**):

| Trạng thái | Obstacle LED | Chân OUT | Mức logic |
| --- | --- | --- | --- |
| **CÓ vật cản** (tia IR bị phản xạ ngược) | 🔴 Sáng | **LOW** | `0V` / `digitalRead() == LOW` |
| **KHÔNG có vật cản** (tia IR không phản xạ) | ⚫ Tắt | **HIGH** | `VCC` / `digitalRead() == HIGH` |

---

## 6. Cách đấu nối 6 cảm biến IR với ESP32

Mỗi cảm biến dùng chung nguồn 3.3V và GND, mỗi con ra 1 chân OUT riêng:

| Cảm biến # | OUT → GPIO ESP32 | Ghi chú |
| --- | --- | --- |
| **IR #1** | GPIO15 | Cảm biến bên phải |
| **IR #2** | GPIO16 | RX2, dùng làm input OK |
| **IR #3** | GPIO17 | TX2, dùng làm input OK |
| **IR #4** | GPIO25 | ADC2_8, DAC1 |
| **IR #5** | GPIO26 | ADC2_9, DAC2 |
| **IR #6** | GPIO27 | ADC2_7, Touch7 |

> Tất cả 6 con dùng chung: **VCC → 3.3V ESP32** và **GND → GND ESP32**

---

## 7. Code mẫu cho 6 cảm biến (Arduino/ESP32)

```cpp
#define IR_COUNT 6
const int irPins[IR_COUNT] = {15, 16, 17, 25, 26, 27};

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < IR_COUNT; i++) {
    pinMode(irPins[i], INPUT);
  }
}

void loop() {
  for (int i = 0; i < IR_COUNT; i++) {
    if (digitalRead(irPins[i]) == LOW) {
      Serial.printf("⚠️ IR #%d: Có vật cản!\n", i + 1);
    }
  }
  delay(200);
}
```

> **Quan trọng:** Khi lập trình đọc chân OUT, cần cấu hình chân GPIO ở chế độ `INPUT` hoặc `INPUT_PULLUP` và bắt điều kiện `if (digitalRead(pin) == LOW)` để xác định thời điểm có vật cản xuất hiện (Active-Low).
