                                                                                                        # Hướng dẫn đấu nối toàn bộ hệ thống IoT

> Ngày: 2026-06-10
> Board chính: ESP32 (ESP-WROOM-32)

---

## ⚠️ CẢNH BÁO TRƯỚC KHI ĐẤU NỐI

1. **Rút nguồn hoàn toàn** trước khi đấu/dây lại bất kỳ thứ gì.
2. **Chỉnh buck về 5V trước** khi nối vào ESP32 (dùng đồng hồ VOM đo).
3. **Không cắm nhầm VCC 5V vào chân 3.3V** của ESP32 → cháy board.
4. **RFID-RC522 chỉ chịu 3.3V** — tuyệt đối không cấp 5V.

---

## BƯỚC 1: Hệ thống nguồn (Làm đầu tiên!)

```
Adapter 12V ──→ Buck IN+ / IN- ──→ Buck OUT+ (5V) / OUT- (GND) ──→ ESP32 VIN / GND
```

| Thứ tự | Thao tác |
| --- | --- |
| 1.1 | **Chỉnh biến trở trên module Buck về 5.0V:** Cắm adapter 12V vào ổ điện → nối 12V vào IN+/IN- của Buck → dùng VOM đo OUT+/OUT- → xoay biến trở đến khi VOM hiện **5.0V** → rút adapter ra. |
| 1.2 | Nối **OUT+** (Buck) → chân **VIN** (ESP32) |
| 1.3 | Nối **OUT-** (Buck) → chân **GND** (ESP32) |

> Sau bước này, cắm adapter vào là ESP32 có nguồn. Đèn LED trên ESP32 sẽ sáng.

---

## BƯỚC 2: Màn hình LCD I2C (4 dây)

| Dây LCD I2C | Nối vào ESP32 | Màu dây gợi ý |
| --- | --- | --- |
| **VCC** | **VIN (5V)** | Đỏ |
| **GND** | **GND** | Đen |
| **SDA** | **GPIO21** | Xanh dương |
| **SCL** | **GPIO22** | Vàng |

```
LCD I2C                    ESP32
┌──────┐                ┌─────────┐
│ VCC  ├─── Đỏ ───────→│ VIN     │
│ GND  ├─── Đen ──────→│ GND     │
│ SDA  ├─── Xanh ─────→│ GPIO21  │
│ SCL  ├─── Vàng ─────→│ GPIO22  │
└──────┘                └─────────┘
```

---

## BƯỚC 3: RFID-RC522 (7 dây) - SPI

| Dây RC522 | Nối vào ESP32 | Màu dây trên sơ đồ |
| --- | --- | --- |
| **VCC (3.3V)** | **3.3V** | Xám |
| **GND** | **GND** | Đen |
| **SDA (SS)** | **GPIO5** | Tím |
| **SCK** | **GPIO18** | Xanh lá |
| **MOSI** | **GPIO23** | Vàng |
| **MISO** | **GPIO19** | Xanh dương |
| **RST** | **GPIO4** | Trắng |
| **IRQ** | *(không nối)* | — |

```
RFID-RC522                  ESP32
┌──────────┐             ┌─────────┐
│ VCC(3.3V)├─── Xám ────→│ 3.3V    │
│ GND      ├─── Đen ────→│ GND     │
│ SDA(SS)  ├─── Tím ────→│ GPIO5   │
│ SCK      ├─── Xanh ───→│ GPIO18  │
│ MOSI     ├─── Vàng ───→│ GPIO23  │
│ MISO     ├─── Xanh ───→│ GPIO19  │
│ RST      ├─── Trắng ──→│ GPIO4   │
└──────────┘             └─────────┘
```

---

## BƯỚC 4: Servo SG90 (3 dây) - PWM

> ⚠️ Servo cần dòng khỏe. Nếu có nguồn ngoài 5V riêng thì tốt nhất. Nếu không, dùng tạm VIN của ESP32 cũng được (vì Buck ra 5V).

| Dây Servo | Màu | Nối vào | Ghi chú |
| --- | --- | --- | --- |
| **PWM (Signal)** | Cam | **GPIO13** | Tín hiệu điều khiển |
| **VCC (+)** | Đỏ | **VIN (5V)** | Nguồn dương cho động cơ |
| **GND (-)** | Nâu | **GND** | Nối chung GND với ESP32 |

```
Servo SG90                  ESP32
┌────────┐               ┌─────────┐
│ Cam    ├──────────────→│ GPIO13  │
│ Đỏ     ├──────────────→│ VIN(5V) │
│ Nâu    ├──────────────→│ GND     │
└────────┘               └─────────┘
```

---

## BƯỚC 5: 6 cảm biến hồng ngoại IR (3 dây mỗi con)

> Tất cả 6 con dùng **chung nguồn 3.3V** và **chung GND**.
> Mỗi con ra 1 dây OUT riêng vào GPIO của ESP32.

### 5.1. Nối nguồn chung cho cả 6 con

| Tất cả dây VCC (6 dây đỏ) | → Gộp chung lại → | **3.3V ESP32** |
| Tất cả dây GND (6 dây đen) | → Gộp chung lại → | **GND ESP32** |

> Mẹo: Dùng breadboard để gộp dây nguồn, hoặc dùng domino nối dây.

### 5.2. Nối dây OUT từng con vào ESP32

| Cảm biến | Dây OUT | → GPIO ESP32 | Vị trí gợi ý |
| --- | --- | --- | --- |
| **IR #1** | Vàng/Tím | **GPIO15** | Cảm biến ngoài cùng bên phải |
| **IR #2** | Vàng/Tím | **GPIO16** | |
| **IR #3** | Vàng/Tím | **GPIO17** | |
| **IR #4** | Vàng/Tím | **GPIO25** | |
| **IR #5** | Vàng/Tím | **GPIO26** | |
| **IR #6** | Vàng/Tím | **GPIO27** | Cảm biến ngoài cùng bên trái |

```
IR #1    IR #2    IR #3    IR #4    IR #5    IR #6
┌────┐   ┌────┐   ┌────┐   ┌────┐   ┌────┐   ┌────┐
│OUT├──→│OUT├──→│OUT├──→│OUT├──→│OUT├──→│OUT├──→
└────┘   └────┘   └────┘   └────┘   └────┘   └────┘
  ↓        ↓        ↓        ↓        ↓        ↓
GPIO15   GPIO16   GPIO17   GPIO25   GPIO26   GPIO27

Tất cả VCC (đỏ) → 3.3V ESP32
Tất cả GND (đen) → GND ESP32
```

---

## BƯỚC 6: Kiểm tra lần cuối trước khi cấp nguồn

| # | Kiểm tra |
| --- | --- |
| ☐ | Buck đã chỉnh về **5.0V** chưa? |
| ☐ | Có dây nào chạm nhau không? (dây VCC chạm GND = chập mạch) |
| ☐ | RC522 nối vào **3.3V**, không phải 5V? |
| ☐ | Tất cả GND đã nối chung với nhau chưa? |
| ☐ | Servo có cần nguồn riêng không? (nếu dùng nhiều servo thì nên) |

---

## BƯỚC 7: Cấp nguồn & Test

1. Cắm adapter 12V vào ổ điện.
2. Đèn LED trên ESP32 sáng → OK.
3. Đèn Power LED trên các cảm biến IR sáng → OK.
4. Nạp code `main.ino` vào ESP32 qua USB (vẫn giữ nguyên adapter 12V cắm vào VIN).
5. Màn hình LCD hiện chữ → OK.
6. Đưa thẻ RFID lại gần → có phản hồi → OK.
7. Đưa tay trước cảm biến IR → Obstacle LED sáng → OK.
8. Servo quay theo lệnh → OK.

---

## Sơ đồ tổng thể toàn bộ hệ thống

```text
                        🔌 Adapter 12V
                             │
                             ▼
                      ⚡ DC-DC Buck
                      IN+    │    IN-
                       │           │
                       ▼           ▼
                      OUT+ (5V)  OUT- (GND)
                       │           │
                       ▼           ▼
              ┌─────────────────────────────┐
              │         ESP32 DevKit         │
              │                              │
              │  VIN ←── 5V từ Buck          │
              │  GND ←── GND từ Buck         │
              │                              │
              │  ┌─ GPIO21 ───→ LCD SDA     │
              │  ├─ GPIO22 ───→ LCD SCL     │
              │  ├─ VIN(5V) ──→ LCD VCC     │
              │  ├─ GND ──────→ LCD GND     │
              │  │                           │
              │  ├─ GPIO23 ───→ RC522 MOSI  │
              │  ├─ GPIO19 ───→ RC522 MISO  │
              │  ├─ GPIO18 ───→ RC522 SCK   │
              │  ├─ GPIO5  ───→ RC522 SDA   │
              │  ├─ GPIO4  ───→ RC522 RST   │
              │  ├─ 3.3V ─────→ RC522 VCC   │
              │  ├─ GND ──────→ RC522 GND   │
              │  │                           │
              │  ├─ GPIO13 ───→ Servo Cam   │
              │  ├─ VIN(5V) ──→ Servo Đỏ    │
              │  ├─ GND ──────→ Servo Nâu   │
              │  │                           │
              │  ├─ GPIO15 ←── IR1 OUT      │
              │  ├─ GPIO16 ←── IR2 OUT      │
              │  ├─ GPIO17 ←── IR3 OUT      │
              │  ├─ GPIO25 ←── IR4 OUT      │
              │  ├─ GPIO26 ←── IR5 OUT      │
              │  ├─ GPIO27 ←── IR6 OUT      │
              │  ├─ 3.3V ─────→ IR1~6 VCC  │
              │  └─ GND ──────→ IR1~6 GND  │
              └─────────────────────────────┘
```

---

## Checklist GPIO nhanh (in ra dán lên bàn)

| GPIO | Nối với | 
|------|---------|
| 4 | RC522 RST |
| 5 | RC522 SDA (CS) |
| 13 | Servo Cam |
| 15 | IR #1 |
| 16 | IR #2 |
| 17 | IR #3 |
| 18 | RC522 SCK |
| 19 | RC522 MISO |
| 21 | LCD SDA |
| 22 | LCD SCL |
| 23 | RC522 MOSI |
| 25 | IR #4 |
| 26 | IR #5 |
| 27 | IR #6 |
| VIN | 5V từ Buck + LCD VCC + Servo Đỏ |
| 3.3V | RC522 VCC + 6x IR VCC |
| GND | TẤT CẢ GND của mọi thứ |
