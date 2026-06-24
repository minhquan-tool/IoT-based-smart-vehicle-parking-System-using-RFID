/*
 * TEST RFID-RC522 - DEBUG (SPI mặc định)
 */

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN  5
#define RST_PIN 4

MFRC522 rfid(SS_PIN, RST_PIN);
unsigned long lastTick = 0;

void setup() {
  Serial.begin(9600);
  delay(500);

  Serial.println("DEBUG: Serial OK");

  // Dùng SPI mặc định, không ép buộc chân
  SPI.begin();
  rfid.PCD_Init();

  byte v = rfid.PCD_ReadRegister(MFRC522::VersionReg);
  Serial.print("DEBUG: VersionReg = 0x");
  Serial.println(v, HEX);

  if (v == 0x00 || v == 0xFF) {
    Serial.println("DEBUG: RC522 KHONG ket noi!");
    Serial.println("Thu rut day ra + cam lai, hoac reset ESP32...");
    // Không dừng, vẫn tiếp tục thử
  } else {
    Serial.println("DEBUG: RC522 OK!");
  }

  Serial.println("====================================");
}

void loop() {
  // In dấu "." mỗi 2 giây
  if (millis() - lastTick > 2000) {
    lastTick = millis();
    Serial.print(".");
  }

  if (rfid.PICC_IsNewCardPresent()) {
    Serial.println();

    if (rfid.PICC_ReadCardSerial()) {
      Serial.print(">>> UID: ");
      for (byte i = 0; i < rfid.uid.size; i++) {
        if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
        Serial.print(rfid.uid.uidByte[i], HEX);
        Serial.print(" ");
      }
      Serial.println();
      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
    }
  }

  delay(100);
}
