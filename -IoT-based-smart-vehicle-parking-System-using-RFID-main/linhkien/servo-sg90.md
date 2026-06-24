# Servo SG90 (Tower Pro) - Sơ đồ chân & Điều khiển

> Model: SG90 Micro Servo (Tower Pro)
> Giao thức: PWM (50Hz, 1~2ms)
> Ngày lưu: 2026-06-10

---

## 1. Bảng tra cứu sơ đồ chân (Pinout Mapping)

Động cơ Servo SG90 sử dụng cụm dây kết nối gồm 3 màu phân biệt với các chức năng cụ thể như sau:

| Màu dây | Ký hiệu chân | Loại chân | Điện áp | Mô tả chức năng |
| --- | --- | --- | --- | --- |
| **Cam (Orange)** | **PWM** | Signal | 1~2 ms (PWM) | Chân nhận tín hiệu điều khiển xung băm (PWM) từ vi điều khiển |
| **Đỏ (Red)** | **VCC** | Power (+) | 4.8V – 6.0V | Chân cấp nguồn dương cho động cơ hoạt động |
| **Nâu (Brown)** | **GND** | Ground (-) | 0V | Chân nối đất (Cực âm của nguồn điện) |

---

## 2. Thông số kỹ thuật chi tiết (Technical Specifications)

### Kích thước vật lý

| Ký hiệu | Mô tả | Giá trị |
| --- | --- | --- |
| **A** | Tổng chiều cao | 32 mm |
| **B** | Chiều dài thân | 23 mm |
| **C** | Chiều cao thân (không tính trục) | 28.5 mm |
| **D** | Chiều rộng thân | 12 mm |
| **E** | Tổng chiều dài (bao gồm tai bắt vít) | 32 mm |
| **F** | Chiều cao từ đáy đến tai bắt vít | 19.5 mm |

### Thông số vận hành

| Thông số | Giá trị |
| --- | --- |
| **Góc quay** | ~180° (90° mỗi hướng từ vị trí giữa) |
| **Tốc độ phản hồi** | 0.1 giây / 60° |
| **Lực kéo (Torque)** | 2.5 kg·cm |
| **Trọng lượng** | 14.7 g |
| **Điện áp hoạt động** | 4.8V – 6.0V DC |

---

## 3. Nguyên lý điều khiển PWM (PWM Control Logic)

Động cơ Servo SG90 hoạt động dựa trên việc giải mã độ rộng xung (Pulse Width) nhận được từ chân tín hiệu:

- **Chu kỳ xung (PWM Period):** **20 ms** (tần số **50 Hz**)
- **Độ rộng xung điều khiển:** Dao động từ **1 ms đến 2 ms**

| Độ rộng xung | Góc quay | Vị trí |
| --- | --- | --- |
| **~1.0 ms** | -90° | Trục xoay hết cỡ sang trái |
| **1.5 ms** | 0° | Vị trí chính giữa (mặc định) |
| **~2.0 ms** | +90° | Trục xoay hết cỡ sang phải |

```
Tín hiệu PWM (50Hz, Chu kỳ 20ms):

  1.0ms →  Góc -90°
  ┌─┐____________________
  │█│                    │
  └─┘____________________

  1.5ms →  Góc 0°
  ┌──┐___________________
  │██│                    │
  └──┘___________________

  2.0ms →  Góc +90°
  ┌───┐__________________
  │███│                   │
  └───┘__________________
```

---

## 4. Kết nối với ESP32

| Dây Servo | Chân ESP32 | Ghi chú |
| --- | --- | --- |
| **Cam (PWM)** | GPIO bất kỳ có PWM (VD: GPIO13) | Tín hiệu điều khiển |
| **Đỏ (VCC)** | Nguồn ngoài 5V (KHÔNG cấp từ 3.3V) | Cần dòng đủ mạnh, tránh sụt áp |
| **Nâu (GND)** | GND (chung với ESP32) | Nối đất chung giữa nguồn ngoài và ESP32 |

---

## 5. Code mẫu (Arduino/ESP32)

```cpp
#include <Servo.h>

#define SERVO_PIN 13

Servo myservo;

void setup() {
  myservo.attach(SERVO_PIN);
}

void loop() {
  myservo.write(0);     // Góc -90° (trái)
  delay(1000);
  myservo.write(90);    // Góc 0° (giữa)
  delay(1000);
  myservo.write(180);   // Góc +90° (phải)
  delay(1000);
}
```

---

## 6. Lưu ý quan trọng khi lập trình (Critical Notes)

> * **Tương thích thư viện:** Động cơ hoàn toàn tương thích với thư viện `<Servo.h>` trên Arduino/ESP32, không cần tự xây dựng bộ điều khiển phản hồi phức tạp.
> * **Nguồn cấp dòng điện:** Dòng khởi động và giữ tải của servo có thể gây **sụt áp** trên vi điều khiển nếu cấp nguồn trực tiếp từ chân 5V/3.3V của board. Nên sử dụng **nguồn ngoài riêng** (pin hoặc adapter 5V-6V) và **nối chung GND** với mạch điều khiển.
> * **ESP32 PWM:** ESP32 hỗ trợ PWM trên hầu hết các chân GPIO (trừ chân input-only). Có thể dùng `ledcWrite()` thay cho `Servo.h` nếu cần điều khiển nhiều servo chính xác hơn.
