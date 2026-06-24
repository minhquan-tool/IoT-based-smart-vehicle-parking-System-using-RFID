/*
 * =============================================
 *  BÃI XE THÔNG MINH - ESP32 + SUPABASE
 * =============================================
 *
 * Chức năng:
 *  - Quét thẻ RFID → tra cứu Supabase → hiển thị LCD
 *  - Web lưu tiếng Việt có dấu, LCD tự động chuyển không dấu
 *  - Servo mở barrier khi thẻ hợp lệ
 *  - 6 cảm biến IR giám sát chỗ đậu
 *  - Đồng bộ trạng thái lên Supabase (REST API)
 *
 * Đấu nối:
 *  RFID-RC522: SDA→GPIO5  SCK→GPIO18 MOSI→GPIO23 MISO→GPIO19 RST→GPIO4  VCC→3.3V GND→GND
 *  LCD I2C:    SDA→GPIO21 SCL→GPIO22 VCC→5V(VIN) GND→GND  (địa chỉ 0x27 hoặc 0x3F)
 *  Servo SG90: Cam→GPIO13 Đỏ→5V(VIN) Nâu→GND
 *  IR x6:      OUT→GPIO15,16,17,25,26,27  VCC→3.3V  GND→GND
 *  Nguồn:      Buck 12V→5V → ESP32 VIN + GND
 * =============================================
 */

#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <HTTPClient.h>

// ==================== CẤU HÌNH WIFI ====================


// ==================== CẤU HÌNH SUPABASE ====================
// THAY ĐỔI THEO THÔNG TIN SUPABASE CỦA BẠN!
// Vào Supabase Dashboard → Settings → API


// ==================== CẤU HÌNH TÍNH NĂNG ====================
// TẮT/MỞ từng tính năng theo phần cứng đã kết nối
#define IR_ENABLED    false   // false = chưa nối IR, true = đã nối 6 con IR
#define SERVO_ENABLED false   // false = chưa nối servo, true = đã nối servo
#define LCD_ENABLED   true    // true = LCD đã nối

// ==================== CẤU HÌNH PIN ====================
#define SS_PIN  5
#define RST_PIN 4

#define LCD_ADDR 0x27   // Địa chỉ I2C LCD (thử 0x27 hoặc 0x3F)

#define SERVO_PIN 13
#define SERVO_OPEN   90
#define SERVO_CLOSE  0
#define GATE_OPEN_MS 5000  // 5 giây mở barrier

const int IR_PINS[6] = {15, 16, 17, 25, 26, 27};

// ==================== ĐỐI TƯỢNG ====================
MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(LCD_ADDR, 20, 4);
Servo gateServo;

// ==================== BIẾN TOÀN CỤC ====================
int irStates[6]     = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};
int irPrevStates[6] = {HIGH, HIGH, HIGH, HIGH, HIGH, HIGH};
int freeSpots       = 6;
String lastCardUID  = "";
bool gateIsOpen     = false;
unsigned long gateOpenTime   = 0;
unsigned long lastIRCheck    = 0;
unsigned long lastLCDUpdate  = 0;
unsigned long lastStatusUpdate = 0;

// ==================== SETUP ====================
void setup() {
  Serial.begin(9600);
  delay(500);

  initPins();
  initLCD();
  initRFID();
  initServo();

  lcdShow(" DANG KHOI DONG...", "", "", "");

  connectWiFi();

  // Test kết nối Supabase
  Serial.print("Test Supabase... ");
  String test = supabaseGet("system_status", "select=*&limit=1");
  if (test != "" && test != "[]") {
    Serial.println("OK! Da ket noi Supabase.");
    lcdShow(" HE THONG SAN SANG", " WiFi + Supabase OK", " RFID: OK", " Cho quet the...");
  } else {
    Serial.println("LOI ket noi Supabase! Xem lai URL/Key.");
    lcdShow(" HE THONG SAN SANG", " WiFi: OK", " Supabase: LOI!", " Kiem tra URL/Key");
  }
  Serial.println("=== BAI XE THONG MINH - SUPABASE ===");
}

void initPins() {
  if (IR_ENABLED) {
    for (int i = 0; i < 6; i++) pinMode(IR_PINS[i], INPUT);
  }
}

void initLCD() {
  if (!LCD_ENABLED) return;
  lcd.init();
  lcd.backlight();
  lcd.clear();
}

void initRFID() {
  SPI.begin();
  rfid.PCD_Init();
  Serial.print("RFID v: 0x");
  Serial.println(rfid.PCD_ReadRegister(MFRC522::VersionReg), HEX);
}

void initServo() {
  if (!SERVO_ENABLED) return;
  gateServo.attach(SERVO_PIN);
  gateServo.write(SERVO_CLOSE);
}

// ==================== WIFI ====================
void connectWiFi() {
  lcdShow(" Dang ket noi WiFi", " SSID: " + String(WIFI_SSID), "", "");
  Serial.print("WiFi: " + String(WIFI_SSID));

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int t = 0;
  while (WiFi.status() != WL_CONNECTED && t < 40) {
    delay(500); Serial.print("."); t++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println(" OK! IP: " + WiFi.localIP().toString());
  } else {
    lcdShow(" LOI KET NOI WIFI!", " Kiem tra SSID/Pass", "", " Restart...");
    delay(3000);
    ESP.restart();
  }
}

// ==================== NTP TIME SYNC ====================
void syncTime() {
  configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
  time_t now = time(nullptr);
  int retry = 0;
  while (now < 1000000000 && retry < 20) {
    delay(500); now = time(nullptr); retry++;
  }
  Serial.println(now > 1000000000 ? "Time OK" : "Time LOI");
}

// ==================== SUPABASE REST API ====================

String supabaseGet(String table, String filter) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Supabase GET: WiFi chua ket noi!");
    return "";
  }

  HTTPClient http;
  String url = String(SUPABASE_URL) + "/rest/v1/" + table + "?" + filter;
  http.setTimeout(8000);
  bool ok = http.begin(url);
  if (!ok) {
    Serial.println("Supabase GET: http.begin() LOI!");
    return "";
  }
  http.addHeader("apikey", SUPABASE_SERVICE_KEY);
  http.addHeader("Authorization", "Bearer " + String(SUPABASE_SERVICE_KEY));
  http.addHeader("Content-Type", "application/json");

  int code = http.GET();
  String body = "";
  if (code == 200) {
    body = http.getString();
  } else {
    Serial.printf("Supabase GET [%d]: %s\n", code, http.errorToString(code).c_str());
  }
  http.end();
  return body;
}

void supabasePost(String table, String json) {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  String url = String(SUPABASE_URL) + "/rest/v1/" + table;
  http.begin(url);
  http.addHeader("apikey", SUPABASE_SERVICE_KEY);
  http.addHeader("Authorization", "Bearer " + String(SUPABASE_SERVICE_KEY));
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Prefer", "return=minimal");

  int code = http.POST(json);
  if (code != 201) {
    Serial.printf("Supabase POST [%d]: %s\n", code, http.getString().c_str());
  }
  http.end();
}

void supabasePatch(String table, String matchCol, String matchVal, String json) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Supabase PATCH: WiFi chua ket noi!");
    return;
  }

  HTTPClient http;
  String url = String(SUPABASE_URL) + "/rest/v1/" + table + "?" + matchCol + "=eq." + matchVal;
  http.setTimeout(8000);
  bool ok = http.begin(url);
  if (!ok) {
    Serial.println("Supabase PATCH: http.begin() LOI! URL: " + url);
    return;
  }
  http.addHeader("apikey", SUPABASE_SERVICE_KEY);
  http.addHeader("Authorization", "Bearer " + String(SUPABASE_SERVICE_KEY));
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Prefer", "return=minimal");

  int code = http.sendRequest("PATCH", json);
  if (code != 204 && code != 200) {
    Serial.printf("Supabase PATCH [%d]: %s\n", code, http.errorToString(code).c_str());
  }
  http.end();
}

// ==================== JSON PARSE ĐƠN GIẢN ====================
// Supabase trả về mảng JSON [{...}], ta lấy object đầu tiên
String jsonGet(String json, String key) {
  String search = "\"" + key + "\":\"";
  int start = json.indexOf(search);
  if (start < 0) {
    // Thử null / số
    search = "\"" + key + "\":";
    start = json.indexOf(search);
    if (start < 0) return "";
    start += search.length();
    // Bỏ qua dấu cách
    while (json[start] == ' ' || json[start] == '"') start++;
    int end = json.indexOf(",", start);
    if (end < 0) end = json.indexOf("}", start);
    if (end < 0) end = json.length();
    String val = json.substring(start, end);
    val.replace("\"", "");
    val.trim();
    return val;
  }
  start += search.length();
  int end = json.indexOf("\"", start);
  if (end < 0) end = json.length();
  return json.substring(start, end);
}

// ==================== XỬ LÝ RFID ====================
void handleRFID() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  // Lấy UID (dạng hex liền, không dấu :)
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toLowerCase();

  Serial.println(">>> Quet UID: " + uid);

  // Chống quét trùng
  if (uid == lastCardUID && millis() - gateOpenTime < 5000) {
    rfid.PICC_HaltA(); rfid.PCD_StopCrypto1(); return;
  }
  lastCardUID = uid;

  // Tra cứu Supabase: GET /cards?uid=eq.<uid>
  String json = supabaseGet("cards", "select=*&uid=eq." + uid);

  if (json == "" || json == "[]" || json == "null") {
    // THẺ KHÔNG HỢP LỆ
    lcdShow(" THE KHONG HOP LE!", "", " UID: " + uid.substring(0, 10) + "...", " Vui long thu lai!");  // LCD khong dau san
    Serial.println(">>> The KHONG ton tai!");
    delay(2000);
    showIdleScreen();
  } else {
    // THẺ HỢP LỆ
    String name        = jsonGet(json, "name");
    String vehicleType = jsonGet(json, "vehicle_type");
    String parkingSpot = jsonGet(json, "parking_spot");
    String room        = jsonGet(json, "room");
    String block       = jsonGet(json, "block");

    Serial.println(">>> Chu xe : " + name);
    Serial.println(">>> Xe     : " + vehicleType);
    Serial.println(">>> Vi tri : " + parkingSpot);

    // Hiển thị LCD (không dấu)
    lcdShow(" XIN CHAO " + removeAccent(block) + "!",
            " " + removeAccent(name),
            " Xe: " + removeAccent(vehicleType),
            " Cho: " + parkingSpot + " | P." + removeAccent(room));

    // Mở barrier
    openGate();

    // Log vào Supabase
    String logJson = "{";
    logJson += "\"uid\":\"" + uid + "\",";
    logJson += "\"name\":\"" + escapeJson(name) + "\",";
    logJson += "\"vehicle_type\":\"" + vehicleType + "\",";
    logJson += "\"parking_spot\":\"" + parkingSpot + "\",";
    logJson += "\"action\":\"IN\"";
    logJson += "}";
    supabasePost("scan_logs", logJson);

    // Cập nhật trạng thái chỗ đậu
    if (parkingSpot != "") {
      String spotJson = "{";
      spotJson += "\"occupied\":true,";
      spotJson += "\"uid\":\"" + uid + "\",";
      spotJson += "\"name\":\"" + escapeJson(name) + "\",";
      spotJson += "\"vehicle_type\":\"" + vehicleType + "\"";
      spotJson += "}";
      supabasePatch("parking_spots", "spot_number", parkingSpot, spotJson);
    }

    delay(1500);
    showIdleScreen();
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// Escape chuỗi cho JSON
String escapeJson(String s) {
  s.replace("\\", "\\\\");
  s.replace("\"", "\\\"");
  s.replace("\n", "\\n");
  return s;
}

// ==================== XÓA DẤU TIẾNG VIỆT (cho LCD) ====================
// Web lưu có dấu, LCD hiển thị không dấu
String removeAccent(String s) {
  // Chữ thường
  s.replace("á", "a"); s.replace("à", "a"); s.replace("ả", "a"); s.replace("ã", "a"); s.replace("ạ", "a");
  s.replace("â", "a"); s.replace("ấ", "a"); s.replace("ầ", "a"); s.replace("ẩ", "a"); s.replace("ẫ", "a"); s.replace("ậ", "a");
  s.replace("ă", "a"); s.replace("ắ", "a"); s.replace("ằ", "a"); s.replace("ẳ", "a"); s.replace("ẵ", "a"); s.replace("ặ", "a");
  s.replace("é", "e"); s.replace("è", "e"); s.replace("ẻ", "e"); s.replace("ẽ", "e"); s.replace("ẹ", "e");
  s.replace("ê", "e"); s.replace("ế", "e"); s.replace("ề", "e"); s.replace("ể", "e"); s.replace("ễ", "e"); s.replace("ệ", "e");
  s.replace("í", "i"); s.replace("ì", "i"); s.replace("ỉ", "i"); s.replace("ĩ", "i"); s.replace("ị", "i");
  s.replace("ó", "o"); s.replace("ò", "o"); s.replace("ỏ", "o"); s.replace("õ", "o"); s.replace("ọ", "o");
  s.replace("ô", "o"); s.replace("ố", "o"); s.replace("ồ", "o"); s.replace("ổ", "o"); s.replace("ỗ", "o"); s.replace("ộ", "o");
  s.replace("ơ", "o"); s.replace("ớ", "o"); s.replace("ờ", "o"); s.replace("ở", "o"); s.replace("ỡ", "o"); s.replace("ợ", "o");
  s.replace("ú", "u"); s.replace("ù", "u"); s.replace("ủ", "u"); s.replace("ũ", "u"); s.replace("ụ", "u");
  s.replace("ư", "u"); s.replace("ứ", "u"); s.replace("ừ", "u"); s.replace("ử", "u"); s.replace("ữ", "u"); s.replace("ự", "u");
  s.replace("ý", "y"); s.replace("ỳ", "y"); s.replace("ỷ", "y"); s.replace("ỹ", "y"); s.replace("ỵ", "y");
  s.replace("đ", "d");
  // Chữ hoa
  s.replace("Á", "A"); s.replace("À", "A"); s.replace("Ả", "A"); s.replace("Ã", "A"); s.replace("Ạ", "A");
  s.replace("Â", "A"); s.replace("Ấ", "A"); s.replace("Ầ", "A"); s.replace("Ẩ", "A"); s.replace("Ẫ", "A"); s.replace("Ậ", "A");
  s.replace("Ă", "A"); s.replace("Ắ", "A"); s.replace("Ằ", "A"); s.replace("Ẳ", "A"); s.replace("Ẵ", "A"); s.replace("Ặ", "A");
  s.replace("É", "E"); s.replace("È", "E"); s.replace("Ẻ", "E"); s.replace("Ẽ", "E"); s.replace("Ẹ", "E");
  s.replace("Ê", "E"); s.replace("Ế", "E"); s.replace("Ề", "E"); s.replace("Ể", "E"); s.replace("Ễ", "E"); s.replace("Ệ", "E");
  s.replace("Í", "I"); s.replace("Ì", "I"); s.replace("Ỉ", "I"); s.replace("Ĩ", "I"); s.replace("Ị", "I");
  s.replace("Ó", "O"); s.replace("Ò", "O"); s.replace("Ỏ", "O"); s.replace("Õ", "O"); s.replace("Ọ", "O");
  s.replace("Ô", "O"); s.replace("Ố", "O"); s.replace("Ồ", "O"); s.replace("Ổ", "O"); s.replace("Ỗ", "O"); s.replace("Ộ", "O");
  s.replace("Ơ", "O"); s.replace("Ớ", "O"); s.replace("Ờ", "O"); s.replace("Ở", "O"); s.replace("Ỡ", "O"); s.replace("Ợ", "O");
  s.replace("Ú", "U"); s.replace("Ù", "U"); s.replace("Ủ", "U"); s.replace("Ũ", "U"); s.replace("Ụ", "U");
  s.replace("Ư", "U"); s.replace("Ứ", "U"); s.replace("Ừ", "U"); s.replace("Ử", "U"); s.replace("Ữ", "U"); s.replace("Ự", "U");
  s.replace("Ý", "Y"); s.replace("Ỳ", "Y"); s.replace("Ỷ", "Y"); s.replace("Ỹ", "Y"); s.replace("Ỵ", "Y");
  s.replace("Đ", "D");
  return s;
}

// ==================== SERVO ====================
void openGate() {
  if (!SERVO_ENABLED) return;
  gateServo.write(SERVO_OPEN);
  gateIsOpen = true;
  gateOpenTime = millis();
  Serial.println(">>> Barrier MO");
}

void checkGate() {
  if (!SERVO_ENABLED) return;
  if (gateIsOpen && millis() - gateOpenTime > GATE_OPEN_MS) {
    gateServo.write(SERVO_CLOSE);
    gateIsOpen = false;
    Serial.println(">>> Barrier DONG");
  }
}

// ==================== IR SENSORS ====================
void checkIRSensors() {
  if (!IR_ENABLED) return;
  if (millis() - lastIRCheck < 500) return;
  lastIRCheck = millis();

  bool changed = false;
  for (int i = 0; i < 6; i++) {
    irStates[i] = digitalRead(IR_PINS[i]);
    if (irStates[i] != irPrevStates[i]) {
      changed = true;
      irPrevStates[i] = irStates[i];

      int spot = i + 1;
      bool occupied = (irStates[i] == LOW);

      String json = "{";
      json += "\"occupied\":" + String(occupied ? "true" : "false");
      json += "}";
      supabasePatch("parking_spots", "spot_number", String(spot), json);

      Serial.printf("IR #%d: %s\n", spot, occupied ? "CO XE" : "TRONG");
    }
  }

  if (changed) countFreeSpots();
}

void countFreeSpots() {
  freeSpots = 0;
  for (int i = 0; i < 6; i++) {
    if (irStates[i] == HIGH) freeSpots++;
  }
  updateStatusToSupabase();
}

void updateStatusToSupabase() {
  if (millis() - lastStatusUpdate < 5000) return;
  lastStatusUpdate = millis();

  String json = "{\"free_spots\":" + String(freeSpots) + ",\"total_spots\":6}";
  supabasePatch("system_status", "id", "1", json);
}

// ==================== LCD ====================
void lcdShow(String l0, String l1, String l2, String l3) {
  if (!LCD_ENABLED) return;
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(fix(l0));
  lcd.setCursor(0, 1); lcd.print(fix(l1));
  lcd.setCursor(0, 2); lcd.print(fix(l2));
  lcd.setCursor(0, 3); lcd.print(fix(l3));
}

String fix(String s) {
  if (s.length() > 20) return s.substring(0, 20);
  while (s.length() < 20) s += " ";
  return s;
}

void showIdleScreen() {
  String status = "Con " + String(freeSpots) + "/6 cho";
  lcdShow(" BAI XE THONG MINH", " " + status, "", " Cho quet the RFID...");  // khong dau
}

// ==================== LOOP ====================
void loop() {
  handleRFID();
  checkGate();
  checkIRSensors();

  // Update màn hình chờ mỗi 5 giây
  if (millis() - lastLCDUpdate > 5000 && !gateIsOpen) {
    lastLCDUpdate = millis();
    if (millis() - gateOpenTime > 5000) {
      showIdleScreen();
    }
  }

  // Reconnect WiFi nếu mất
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Mat WiFi! Reconnect...");
    WiFi.reconnect();
    delay(2000);
  }

  delay(50);
}
