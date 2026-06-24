/*
 * I2C SCANNER - ESP32
 * Quét tất cả địa chỉ I2C để tìm LCD
 * Đấu nối: SDA→GPIO21, SCL→GPIO22
 */

#include <Wire.h>

void setup() {
  Serial.begin(9600);
  delay(500);
  Serial.println("\n=== I2C SCANNER ===");

  Wire.begin(21, 22);  // SDA, SCL

  Serial.println("Dang quet I2C...");
  int found = 0;

  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    byte error = Wire.endTransmission();

    if (error == 0) {
      Serial.print(">>> TIM THAY: 0x");
      if (addr < 0x10) Serial.print("0");
      Serial.print(addr, HEX);
      Serial.print(" (");
      Serial.print(addr);
      Serial.println(")");
      found++;
    }
  }

  Serial.println();
  if (found == 0) {
    Serial.println("!!! KHONG TIM THAY THIET BI I2C NAO !!!");
    Serial.println("Kiem tra day SDA/SCL, VCC 5V, GND");
  } else {
    Serial.print("Tim thay ");
    Serial.print(found);
    Serial.println(" thiet bi.");
    Serial.println("Dung dia chi 0x... cho LCD.");
  }

  Serial.println("=== XONG ===");
}

void loop() {
  delay(1000);
}
