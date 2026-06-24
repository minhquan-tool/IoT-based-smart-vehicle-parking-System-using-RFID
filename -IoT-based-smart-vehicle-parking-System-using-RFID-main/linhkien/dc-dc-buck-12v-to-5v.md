# Module giảm áp DC-DC Buck (12V → 5V) - Cấp nguồn ESP32

> Module: DC-DC Buck Converter (LM2596 / Mini360 / MP1584)
> Chức năng: Hạ áp từ Adapter 12V xuống 5V cấp nguồn cho ESP32 + linh kiện
> Ngày lưu: 2026-06-10

---

## 1. Bảng tra cứu sơ đồ chân (Pinout Mapping)

Module giảm áp DC-DC Buck thường có 4 chân (2 đầu vào, 2 đầu ra):

| Tên chân | Loại | Mức điện áp | Mô tả chức năng |
| --- | --- | --- | --- |
| **IN+** | Power Input (+) | 7V ~ 24V DC | Đầu vào điện áp cao từ Adapter/nguồn tổng (12V) |
| **IN-** | Power Input (-) | 0V (GND) | Cực âm đầu vào, nối chung GND với Adapter |
| **OUT+** | Power Output (+) | 5V DC (đã giảm áp) | Đầu ra 5V ổn định → cấp vào chân **VIN/5V** của ESP32 |
| **OUT-** | Power Output (-) | 0V (GND) | Cực âm đầu ra, nối chung GND với ESP32 |

---

## 2. Thông số kỹ thuật (tùy module, phổ biến nhất)

### LM2596 (Module xanh, to)

| Thông số | Giá trị |
| --- | --- |
| **Điện áp đầu vào** | 4.5V – 40V DC |
| **Điện áp đầu ra** | 1.25V – 37V (chỉnh bằng biến trở) |
| **Dòng ra tối đa** | 2A – 3A (có tản nhiệt) |
| **Hiệu suất** | ~85% – 92% |
| **Kích thước** | 43mm x 21mm x 14mm |

### Mini360 (Module nhỏ, đen/xanh)

| Thông số | Giá trị |
| --- | --- |
| **Điện áp đầu vào** | 4.75V – 23V DC |
| **Điện áp đầu ra** | 1.0V – 17V (chỉnh bằng biến trở) |
| **Dòng ra tối đa** | 1.8A (đỉnh 3A) |
| **Hiệu suất** | ~90% – 96% |
| **Kích thước** | 17mm x 11mm x 4mm |

---

## 3. Sơ đồ kết nối tổng thể hệ thống nguồn

```text
   🔌 Adapter 12V           📐 DC-DC Buck           🎯 ESP32 + Linh kiện
   ┌──────────┐          ┌──────────────┐          ┌──────────────────┐
   │          │          │              │          │                  │
   │  (+) ────┼──────────┼──→ IN+      │          │                  │
   │          │          │              │          │                  │
   │  (-) ────┼──────────┼──→ IN-      │          │                  │
   │          │          │              │          │                  │
   └──────────┘          │    OUT+ ────┼──────────┼→ VIN/5V (ESP32)  │
                         │              │          │                  │
                         │    OUT- ────┼──────────┼→ GND (ESP32)     │
                         │              │          │                  │
                         └──────────────┘          └──────────────────┘

   🔴 QUAN TRỌNG: Tất cả GND phải nối chung với nhau!
      (Adapter GND ↔ Buck IN- ↔ Buck OUT- ↔ ESP32 GND ↔ Linh kiện GND)
```

---

## 4. Các bước thiết lập (Setup Steps)

### Bước 1: Chỉnh điện áp đầu ra trước khi đấu nối

> ⚠️ **TUYỆT ĐỐI LÀM BƯỚC NÀY TRƯỚC KHI NỐI VÀO ESP32!**

1. Cấp 12V từ Adapter vào **IN+** và **IN-** của module Buck.
2. Dùng **đồng hồ vạn năng (VOM)** đo giữa **OUT+** và **OUT-**.
3. Xoay **biến trở xanh** (trên module) cho đến khi VOM hiện **5.0V**.
4. Ngắt nguồn, sau đó mới đấu nối OUT+ và OUT- vào ESP32.

### Bước 2: Đấu nối vào ESP32

| Chân Buck | Nối vào | Ghi chú |
| --- | --- | --- |
| **IN+** | Dây (+) Adapter 12V | Đầu vào từ nguồn tổng |
| **IN-** | Dây (-) Adapter 12V | GND nguồn tổng |
| **OUT+** | **VIN** hoặc chân **5V** của ESP32 | Cấp nguồn 5V cho ESP32 |
| **OUT-** | **GND** của ESP32 | GND chung toàn hệ thống |

---

## 5. Lưu ý quan trọng (Critical Notes)

> * **Chỉnh áp trước khi nối:** Phải dùng đồng hồ đo và chỉnh biến trở về đúng **5.0V** trước khi cấp vào ESP32. Nếu vô tình để >6V sẽ **cháy ESP32**.
> * **Dòng tải:** Module LM2596 (3A) dư sức cấp cho ESP32 + LCD + RFID + Servo + IR. Nếu dùng Mini360 (1.8A), vẫn đủ cho hầu hết ứng dụng nhỏ.
> * **GND chung:** Tất cả GND trong hệ thống (Adapter, Buck, ESP32, linh kiện) phải được **nối chung** với nhau.
> * **Tụ lọc (khuyên dùng):** Nếu nguồn bị nhiễu (servo giật gây sụt áp), thêm tụ điện 100µF~470µF / 16V vào đầu ra OUT+↔OUT- để lọc nhiễu.
> * **Adapter:** Dùng adapter 12V / 1A trở lên là đủ cho toàn bộ hệ thống 5 linh kiện.
