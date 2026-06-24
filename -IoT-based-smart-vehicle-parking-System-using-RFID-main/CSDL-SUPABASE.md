# Cấu trúc Cơ sở dữ liệu — Bãi Xe Thông Minh

> Nền tảng: **Supabase** (PostgreSQL)  
> Dự án: `bourhkefvtktwecylkyl`  
> Tổng số bảng: **4 bảng chính**

---

## 1. Sơ đồ quan hệ (Entity-Relationship Diagram)

```mermaid
erDiagram
    CARDS ||--o{ SCAN_LOGS : "quét tạo log"
    CARDS ||--o| PARKING_SPOTS : "chiếm chỗ đỗ"
    SYSTEM_STATUS ||--|| PARKING_SPOTS : "tổng hợp"

    CARDS {
        text uid PK "Mã UID thẻ RFID (khóa chính)"
        text name "Họ và tên chủ xe"
        text dob "Ngày sinh"
        text address "Địa chỉ"
        text room "Số phòng"
        text block "Khu trung cư (A/B/C/D)"
        text vehicle_type "Loại xe (Xe máy/Ô tô/Xe đạp điện)"
        text parking_spot "Vị trí đỗ xe được gán (1-6)"
        timestamp created_at "Ngày tạo thẻ"
        timestamp updated_at "Ngày cập nhật gần nhất"
    }

    PARKING_SPOTS {
        bigint id PK "ID tự tăng"
        int spot_number UK "Số thứ tự chỗ đỗ (1-6)"
        boolean occupied "Trạng thái: false=Trống, true=Có xe"
        text uid FK "UID thẻ đang đỗ"
        text name "Tên chủ xe đang đỗ"
        text vehicle_type "Loại xe đang đỗ"
        timestamp updated_at "Thời điểm cập nhật"
    }

    SCAN_LOGS {
        bigint id PK "ID tự tăng"
        text uid FK "UID thẻ được quét"
        text name "Tên chủ thẻ"
        text vehicle_type "Loại xe"
        text parking_spot "Vị trí đỗ"
        text action "Hành động: IN=Vào, OUT=Ra"
        timestamp created_at "Thời điểm quét"
    }

    SYSTEM_STATUS {
        int id PK "Luôn = 1"
        int free_spots "Số chỗ còn trống (0-6)"
        int total_spots "Tổng số chỗ (= 6)"
        timestamp updated_at "Thời điểm cập nhật"
    }
```

---

## 2. Mô tả chi tiết từng bảng

### 2.1. Bảng CARDS — Quản lý thẻ RFID

**Mục đích:** Lưu danh sách thẻ RFID hợp lệ và thông tin chủ xe.

| Trường | Kiểu dữ liệu | Bắt buộc | Mô tả |
|---|---|---|---|
| `uid` | TEXT (PK) | ✅ Có | Mã UID thẻ RFID (VD: `a3b2c1d4`) — đọc từ chip MFRC522 |
| `name` | TEXT | ✅ Có | Họ và tên đầy đủ (hỗ trợ tiếng Việt có dấu) |
| `dob` | TEXT | Không | Ngày tháng năm sinh (định dạng `YYYY-MM-DD`) |
| `address` | TEXT | Không | Địa chỉ thường trú |
| `room` | TEXT | Không | Số phòng trong khu trung cư (VD: `A101`) |
| `block` | TEXT | Không | Tên khu (Khu A / Khu B / Khu C / Khu D) |
| `vehicle_type` | TEXT | Không | Loại phương tiện: `Xe máy`, `Ô tô 4 chỗ`, `Ô tô 7 chỗ`, `Xe đạp điện` |
| `parking_spot` | TEXT | Không | Vị trí đỗ xe được gán (từ `1` đến `6`) |
| `created_at` | TIMESTAMP | Tự động | Ngày giờ tạo thẻ |
| `updated_at` | TIMESTAMP | Tự động | Ngày giờ sửa thẻ gần nhất |

**Quan hệ:**
- 1 thẻ RFID (1 dòng `cards`) → có thể tạo nhiều log quét (`scan_logs`)
- 1 thẻ RFID → tương ứng với 1 vị trí đỗ xe (`parking_spots`) khi xe đang vào bãi

---

### 2.2. Bảng PARKING_SPOTS — Trạng thái bãi đỗ

**Mục đích:** Giám sát real-time 6 chỗ đậu xe (có xe hay trống).

| Trường | Kiểu dữ liệu | Bắt buộc | Mô tả |
|---|---|---|---|
| `id` | BIGINT (PK) | Tự động | ID tự tăng |
| `spot_number` | INT (UNIQUE) | ✅ Có | Số chỗ đỗ từ 1 đến 6 |
| `occupied` | BOOLEAN | Mặc định `false` | `true` = có xe đỗ, `false` = trống |
| `uid` | TEXT (FK) | Không | UID thẻ của xe đang đỗ (null nếu trống) |
| `name` | TEXT | Không | Tên chủ xe (null nếu trống) |
| `vehicle_type` | TEXT | Không | Loại xe (null nếu trống) |
| `updated_at` | TIMESTAMP | Tự động | Lần cuối cập nhật trạng thái |

**Cập nhật bởi:**
- **ESP32 + Cảm biến IR:** Khi IR phát hiện xe vào/ra → `occupied` thay đổi
- **ESP32 + RFID:** Khi quét thẻ hợp lệ → gán `uid`, `name`, `vehicle_type` vào chỗ đỗ

---

### 2.3. Bảng SCAN_LOGS — Nhật ký quét thẻ

**Mục đích:** Ghi lại toàn bộ lịch sử quét thẻ RFID (xe vào/xe ra).

| Trường | Kiểu dữ liệu | Bắt buộc | Mô tả |
|---|---|---|---|
| `id` | BIGINT (PK) | Tự động | ID tự tăng |
| `uid` | TEXT (FK) | Không | UID thẻ được quét |
| `name` | TEXT | Không | Tên chủ thẻ (sao chép từ `cards`) |
| `vehicle_type` | TEXT | Không | Loại xe |
| `parking_spot` | TEXT | Không | Vị trí đỗ xe |
| `action` | TEXT | Không | `IN` = xe vào bãi, `OUT` = xe ra khỏi bãi |
| `created_at` | TIMESTAMP | Tự động | Thời điểm quét thẻ |

**Đặc điểm:**
- Bảng chỉ thêm mới (INSERT), không sửa, không xóa
- Dùng để hiển thị lịch sử trên Web App (50 dòng gần nhất)
- ESP32 tự động ghi log mỗi lần quét thẻ thành công

---

### 2.4. Bảng SYSTEM_STATUS — Trạng thái hệ thống

**Mục đích:** Lưu trạng thái tổng quan của bãi xe (tổng số chỗ / còn trống).

| Trường | Kiểu dữ liệu | Bắt buộc | Mô tả |
|---|---|---|---|
| `id` | INT (PK) | Luôn = 1 | Chỉ có 1 dòng duy nhất |
| `free_spots` | INT | Mặc định 6 | Số chỗ còn trống |
| `total_spots` | INT | Mặc định 6 | Tổng số chỗ (= 6, cố định) |
| `updated_at` | TIMESTAMP | Tự động | Lần cuối ESP32 cập nhật |

**Cập nhật bởi:** ESP32 (mỗi khi trạng thái IR thay đổi)

---

## 3. Luồng dữ liệu trong hệ thống

### 3.1. Khi xe VÀO bãi

```
1. Tài xế quét thẻ RFID tại cổng
2. ESP32 đọc UID → gửi GET /cards?uid=eq.xxx lên Supabase
3. Supabase trả về thông tin chủ xe
      ↓
4. ESP32 hiển thị LCD: "XIN CHAO [Tên] - [Loại xe] - Vị trí [X]"
5. ESP32 mở Servo barrier (5 giây)
6. ESP32 ghi log: INSERT INTO scan_logs (action = "IN")
7. Cảm biến IR tại vị trí X phát hiện xe → UPDATE parking_spots (occupied = true)
8. Web App hiển thị real-time: chỗ X chuyển sang "Có xe"
```

### 3.2. Khi xe RA khỏi bãi

```
1. Xe rời khỏi vị trí đỗ
2. Cảm biến IR phát hiện không còn vật cản → UPDATE parking_spots (occupied = false)
3. Web App hiển thị real-time: chỗ X chuyển sang "Trống"
4. Tài xế quét thẻ tại cổng ra → ESP32 ghi log (action = "OUT")
```

---

## 4. Tóm tắt cho báo cáo

| Mục | Giá trị |
|---|---|
| **Nền tảng CSDL** | Supabase (PostgreSQL 15) |
| **Loại CSDL** | Quan hệ (Relational Database) |
| **Số bảng** | 4 bảng: `cards`, `parking_spots`, `scan_logs`, `system_status` |
| **Khóa chính** | `uid` (cards), `id` (parking_spots, scan_logs), `id` (system_status) |
| **Khóa ngoại** | `cards.uid` → `parking_spots.uid`, `scan_logs.uid` |
| **Real-time** | Web App polling mỗi 5 giây qua REST API |
| **Giao tiếp ESP32** | HTTP REST (GET/POST/PATCH) qua Supabase REST API |
| **Bảo mật** | Row Level Security (RLS) + API Key |
