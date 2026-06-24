# Hướng dẫn cấu hình Firebase cho Bãi Xe Thông Minh

---

## BƯỚC 1: Tạo Firebase Project

1. Vào https://console.firebase.google.com/
2. Bấm **"Add project"** (hoặc "Create a project")
3. Đặt tên project: `bai-xe-thong-minh` (hoặc tên tùy ý)
4. Bấm **Continue** → chọn **Google Analytics (tùy chọn)** → **Create project**
5. Đợi 1-2 phút → **Continue**

---

## BƯỚC 2: Tạo Realtime Database

1. Trong Firebase Console, menu trái → **Build** → **Realtime Database**
2. Bấm **"Create Database"**
3. Chọn vị trí: **Singapore (asia-southeast1)** (gần Việt Nam nhất)
4. Chọn **"Start in test mode"** (cho phép đọc/ghi không cần auth trong 30 ngày)
5. Bấm **Enable**

> ⚠️ Sau 30 ngày test mode hết hạn, vào Rules sửa thành:
> ```json
> {
>   "rules": {
>     ".read": true,
>     ".write": true
>   }
> }
> ```

---

## BƯỚC 3: Lấy Database URL

1. Vào **Realtime Database** → tab **Data**
2. Copy URL ở trên cùng, dạng:
   ```
   https://bai-xe-thong-minh-xxxx-default-rtdb.asia-southeast1.firebasedatabase.app
   ```
3. Paste vào `main.ino` → dòng `#define FIREBASE_HOST`

---

## BƯỚC 4: Lấy Database Secret (cho ESP32)

1. Firebase Console → ⚙️ **Project Settings** (bánh răng góc trái trên)
2. Tab **Service Accounts** → **Database Secrets**
3. Bấm **"Show"** để hiện secret
4. Copy đoạn secret đó
5. Paste vào `main.ino` → dòng `#define FIREBASE_AUTH`

---

## BƯỚC 5: Đăng ký Web App (cho Web CRUD)

1. Firebase Console → ⚙️ **Project Settings** → **General**
2. Cuộn xuống **Your apps** → bấm **"Add app"** → chọn **Web (</>)**
3. Đặt tên: `Web Quan Ly Bai Xe`
4. **KHÔNG** tick "Firebase Hosting"
5. Bấm **Register app**
6. **COPY TOÀN BỘ** đoạn `firebaseConfig` hiện ra

7. Mở file `web/firebase-config.js` → thay thế `firebaseConfig` bằng config vừa copy:
   ```js
   const firebaseConfig = {
     apiKey: "AIzaSy...",
     authDomain: "...",
     databaseURL: "https://...",
     projectId: "...",
     storageBucket: "...",
     messagingSenderId: "...",
     appId: "..."
   };
   ```

---

## BƯỚC 6: Nhập dữ liệu mẫu (test)

Vào **Realtime Database** → tab **Data** → bấm **"+"** để thêm node:

```
bai-xe-thong-minh-xxxx/
├── cards/
│   └── a3b2c1d4/          ← UID thẻ RFID của bạn
│       ├── name: "Nguyen Van A"
│       ├── dob: "1990-01-01"
│       ├── address: "123 Duong ABC, Quan 1"
│       ├── room: "A101"
│       ├── block: "Khu A"
│       ├── vehicleType: "Xe may"
│       └── parkingSpot: "1"
├── parking/
│   ├── spot1/ { occupied: false }
│   ├── spot2/ { occupied: false }
│   ├── spot3/ { occupied: false }
│   ├── spot4/ { occupied: false }
│   ├── spot5/ { occupied: false }
│   └── spot6/ { occupied: false }
├── logs/
│   └── (tự động tạo)
├── lastScan/
│   └── (tự động tạo)
└── freeSpots: 6
```

---

## BƯỚC 7: Cấu hình ESP32

Mở [main.ino](main.ino) và sửa 3 dòng:

```cpp
const char* WIFI_SSID     = "Ten_WiFi_Cua_Ban";      // ← Tên WiFi nhà bạn
const char* WIFI_PASSWORD = "MatKhau_WiFi_Cua_Ban";  // ← Mật khẩu WiFi

#define FIREBASE_HOST "your-project-xxxx-default-rtdb.asia-southeast1.firebasedatabase.app"  // ← URL từ Bước 3
#define FIREBASE_AUTH "your-database-secret"  // ← Secret từ Bước 4
```

---

## BƯỚC 8: Mở Web App

1. Mở file `web/index.html` bằng **Live Server** hoặc double-click mở bằng Chrome
2. Web sẽ tự kết nối Firebase và hiển thị dữ liệu real-time
3. Thêm thẻ mới, sửa thẻ, xóa thẻ trực tiếp trên web
4. Mọi thay đổi sẽ **đồng bộ ngay lập tức** với ESP32

---

## Kiểm tra hoạt động

| Thành phần | Cách test |
|---|---|
| **Web CRUD** | Mở index.html → thêm 1 thẻ → kiểm tra Firebase DB có data không |
| **ESP32 + RFID** | Quét thẻ → Serial in UID → LCD hiện "XIN CHAO" + tên chủ xe |
| **Servo** | Quét thẻ hợp lệ → servo mở 90° → 3 giây sau đóng lại |
| **IR sensors** | Đưa tay vào IR → DB `/parking/spotX/occupied` chuyển `true` |
| **LCD** | Hiển thị số chỗ trống, tên chủ xe khi quét thẻ |

---

## Sơ đồ tổng thể hệ thống

```text
┌──────────────────┐     ┌──────────────────┐     ┌──────────────────┐
│   WEB CRUD       │     │    FIREBASE       │     │    ESP32         │
│   index.html     │────→│  Realtime DB      │←────│    main.ino      │
│                  │     │                   │     │                  │
│  Thêm/Sửa/Xóa    │     │  /cards/{uid}     │     │  Quét RFID → tra │
│  thẻ RFID        │     │  /parking/spotX   │     │  /cards → LCD    │
│                  │     │  /logs            │     │  Servo barrier   │
│                  │     │  /lastScan        │     │  6 IR sensors    │
└──────────────────┘     └──────────────────┘     └──────────────────┘
```
