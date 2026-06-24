/*
 * TEST RFID + LCD I2C - ESP32
 * Quét thẻ RFID → hiển thị UID lên LCD 20x4
 *
 * Đấu nối LCD I2C:
 *   SDA → GPIO21
 *   SCL → GPIO22
 *   VCC → 5V (VIN)
 *   GND → GND
 *
 * Đấu nối RFID-RC522:
 *   SDA(SS) → GPIO5
 *   SCK     → GPIO18
 *   MOSI    → GPIO23
 *   MISO    → GPIO19
 *   RST     → GPIO4
 *   VCC     → 3.3V
 *   GND     → GND
 */

#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>

// ---- RFID ----
#define SS_PIN  5
#define RST_PIN 4
MFRC522 rfid(SS_PIN, RST_PIN);

// ---- LCD ----
// Địa chỉ I2C: thử 0x27 trước, nếu không hiện chữ thì đổi thành 0x3F
#define LCD_ADDR 0x27
LiquidCrystal_I2C lcd(LCD_ADDR, 20, 4);

unsigned long lastCardTime = 0;
int cardCount = 0;

void setup() {
  Serial.begin(9600);
  delay(500);

  // ---- Khởi tạo LCD ----
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("   RFID + LCD TEST   ");
  lcd.setCursor(0, 1);
  lcd.print("   ESP32 READY!      ");

  // ---- Khởi tạo RFID ----
  SPI.begin();
  rfid.PCD_Init();

  byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.print("RFID VersionReg: 0x");
  Serial.println(v, HEX);

  lcd.setCursor(0, 2);
  if (v == 0x00 || v == 0xFF) {
    lcd.print("RFID: KHONG KET NOI! ");
    Serial.println("LOI: RFID khong ket noi!");
  } else {
    lcd.print("RFID: OK (v");
    lcd.print(v, HEX);
    lcd.print(")         ");
    Serial.println("RFID OK!");
  }

  lcd.setCursor(0, 3);
  lcd.print("Dua the vao quet...  ");

  delay(2000);
}

void loop() {
  // Nếu không có thẻ, kiểm tra reset màn hình sau 3 giây
  if (!rfid.PICC_IsNewCardPresent()) {
    if (millis() - lastCardTime > 3000 && lastCardTime > 0) {
      // Reset màn hình về trạng thái chờ
      lcd.setCursor(0, 0);
      lcd.print("   RFID + LCD TEST   ");
      lcd.setCursor(0, 1);
      lcd.print("Dua the vao quet...  ");
      lcd.setCursor(0, 2);
      lcd.print("                    ");
      lcd.setCursor(0, 3);
      lcd.print("                    ");
      lastCardTime = millis(); // reset timer
    }
    delay(100);
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    delay(100);
    return;
  }

  cardCount++;
  lastCardTime = millis();

  // ===== HIỂN THỊ LCD =====
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(">>>> THE MOI PHAT HIEN");

  // Dòng 1: UID
  lcd.setCursor(0, 1);
  lcd.print("UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) lcd.print("0");
    lcd.print(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) lcd.print(":");
  }

  // Dòng 2: Loại thẻ
  lcd.setCursor(0, 2);
  MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
  lcd.print("Loai: ");
  lcd.print(rfid.PICC_GetTypeName(piccType));

  // Dòng 3: Số thứ tự thẻ
  lcd.setCursor(0, 3);
  lcd.print("Card #");
  lcd.print(cardCount);

  // ===== IN SERIAL =====
  Serial.println();
  Serial.print(">>> The #");
  Serial.print(cardCount);
  Serial.print(" | UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) Serial.print(":");
  }
  Serial.print(" | Loai: ");
  Serial.println(rfid.PICC_GetTypeName(piccType));

  // Dừng thẻ
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(300);
}
