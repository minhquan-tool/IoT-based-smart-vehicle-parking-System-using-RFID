# Hướng dẫn cấu hình Supabase cho Bãi Xe Thông Minh

---

## BƯỚC 1: Tạo Supabase Project

1. Vào https://supabase.com/dashboard
2. Bấm **"New project"**
3. Chọn Organization (mặc định)
4. Điền:
   - **Name**: `bai-xe-thong-minh`
   - **Database Password**: Tạo mật khẩu mạnh (lưu lại!)
   - **Region**: **Southeast Asia (Singapore)** — gần Việt Nam nhất
   - **Pricing**: Free tier
5. Bấm **"Create new project"** → đợi ~2 phút

---

## BƯỚC 2: Tạo Tables (SQL)

Vào **SQL Editor** → bấm **"New query"** → dán toàn bộ SQL bên dưới → bấm **RUN**:

```sql
-- ===== BẢNG CARDS: Quản lý thẻ RFID =====
CREATE TABLE cards (
  uid         TEXT PRIMARY KEY,
  name        TEXT NOT NULL,
  dob         TEXT,
  address     TEXT,
  room        TEXT,
  block       TEXT,
  vehicle_type TEXT,
  parking_spot TEXT,
  created_at  TIMESTAMPTZ DEFAULT now(),
  updated_at  TIMESTAMPTZ DEFAULT now()
);

-- ===== BẢNG PARKING SPOTS: Trạng thái chỗ đậu =====
CREATE TABLE parking_spots (
  id           BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
  spot_number  INT UNIQUE NOT NULL,
  occupied     BOOLEAN DEFAULT false,
  uid          TEXT,
  name         TEXT,
  vehicle_type TEXT,
  updated_at   TIMESTAMPTZ DEFAULT now()
);

-- Khởi tạo 6 chỗ đậu
INSERT INTO parking_spots (spot_number, occupied) VALUES
  (1, false), (2, false), (3, false),
  (4, false), (5, false), (6, false);

-- ===== BẢNG SCAN LOGS: Lịch sử quét thẻ =====
CREATE TABLE scan_logs (
  id           BIGINT GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
  uid          TEXT,
  name         TEXT,
  vehicle_type TEXT,
  parking_spot TEXT,
  action       TEXT,
  created_at   TIMESTAMPTZ DEFAULT now()
);

-- ===== BẢNG SYSTEM STATUS =====
CREATE TABLE system_status (
  id         INT PRIMARY KEY DEFAULT 1,
  free_spots INT DEFAULT 6,
  total_spots INT DEFAULT 6,
  updated_at TIMESTAMPTZ DEFAULT now()
);

INSERT INTO system_status (id, free_spots, total_spots) VALUES (1, 6, 6);
```

> ✅ Sau khi RUN, vào **Table Editor** để kiểm tra các bảng đã được tạo.

---

## BƯỚC 3: Bật RLS và tạo Policies

Vào **SQL Editor** → New query → dán:

```sql
-- Bật Row Level Security cho tất cả bảng
ALTER TABLE cards ENABLE ROW LEVEL SECURITY;
ALTER TABLE parking_spots ENABLE ROW LEVEL SECURITY;
ALTER TABLE scan_logs ENABLE ROW LEVEL SECURITY;
ALTER TABLE system_status ENABLE ROW LEVEL SECURITY;

-- Cho phép anon key đọc tất cả
CREATE POLICY "Allow read all" ON cards FOR SELECT USING (true);
CREATE POLICY "Allow read all" ON parking_spots FOR SELECT USING (true);
CREATE POLICY "Allow read all" ON scan_logs FOR SELECT USING (true);
CREATE POLICY "Allow read all" ON system_status FOR SELECT USING (true);

-- Cho phép anon key ghi tất cả (dùng cho ESP32 và web)
CREATE POLICY "Allow insert all" ON cards FOR INSERT WITH CHECK (true);
CREATE POLICY "Allow update all" ON cards FOR UPDATE USING (true);
CREATE POLICY "Allow delete all" ON cards FOR DELETE USING (true);

CREATE POLICY "Allow insert all" ON parking_spots FOR INSERT WITH CHECK (true);
CREATE POLICY "Allow update all" ON parking_spots FOR UPDATE USING (true);

CREATE POLICY "Allow insert all" ON scan_logs FOR INSERT WITH CHECK (true);

CREATE POLICY "Allow update all" ON system_status FOR UPDATE USING (true);
```

---

## BƯỚC 4: Lấy API Keys

1. Supabase Dashboard → ⚙️ **Settings** → **API**
2. Copy 3 thông tin:

| Tên | Dùng cho | Ví dụ |
|---|---|---|
| **Project URL** | Cả 2 | `https://xxxxxxxxxxxx.supabase.co` |
| **anon/public key** | Web | `eyJhbGciOiJIUzI1NiIs...` |
| **service_role key** | ESP32 | `eyJhbGciOiJIUzI1NiIs...` |

> ⚠️ **service_role key** bypass RLS → chỉ dùng cho ESP32, KHÔNG để lộ ra web!

---

## BƯỚC 5: Cấu hình Web App

Mở `web/supabase-config.js` → sửa:

```js
const SUPABASE_URL = "https://xxxxxxxxxxxx.supabase.co";
const SUPABASE_KEY = "eyJhbGciOiJIUzI1NiIs...";  // anon key
```

---

## BƯỚC 6: Cấu hình ESP32

Mở [main.ino](main.ino) → sửa 3 cấu hình:

```cpp
// WiFi
const char* WIFI_SSID     = "Ten_WiFi_Cua_Ban";
const char* WIFI_PASSWORD = "MatKhau_WiFi_Cua_Ban";

// Supabase
#define SUPABASE_URL         "https://xxxxxxxxxxxx.supabase.co"
#define SUPABASE_ANON_KEY    "eyJhbGciOiJIUzI1NiIs..."   // anon key
#define SUPABASE_SERVICE_KEY "eyJhbGciOiJIUzI1NiIs..."   // service_role key
```

---

## BƯỚC 7: Cài thư viện ESP32

Arduino IDE → Tools → Manage Libraries → cài:

| Thư viện | Tác giả |
|---|---|
| `MFRC522` | GithubCommunity |
| `LiquidCrystal I2C` | Frank de Brabander |
| `ESP32Servo` | Kevin Harrington |
| `HTTPClient` | (có sẵn trong ESP32 core) |

---

## BƯỚC 8: Chạy hệ thống

1. Nạp `main.ino` vào ESP32 → mở Serial Monitor (9600)
2. Mở `web/index.html` bằng Chrome
3. Web hiển thị danh sách thẻ → **Thêm thẻ đầu tiên**
4. Quét thẻ RFID đó trên ESP32 → LCD hiện "XIN CHAO" + tên chủ xe
5. Servo mở barrier 3 giây

---

## So sánh Supabase vs Firebase

| | Supabase | Firebase |
|---|---|---|
| Database | PostgreSQL | NoSQL (RTDB) |
| REST API | ✅ Có sẵn (PostgREST) | ❌ Cần thư viện riêng |
| ESP32 | HTTP đơn giản | Cần lib Firebase |
| Free tier | 500MB DB, 50K users | 1GB, 100K connections |
| Mã nguồn | Open source | Đóng |
| SQL | ✅ Hỗ trợ | ❌ Không |

---

## Kiểm tra API bằng trình duyệt

Mở Chrome, gõ URL:

```
https://xxxxxxxxxxxx.supabase.co/rest/v1/cards?select=*
```

Thêm Header (dùng extension ModHeader hoặc Postman):
```
apikey: your-anon-key
Authorization: Bearer your-anon-key
```

→ Trả về JSON danh sách thẻ!
