/*
 * TEST SERVO SG90 - ESP32
 * Quét servo qua lại 0° → 90° → 180°
 *
 * Đấu nối:
 *   Cam (PWM) → GPIO13
 *   Đỏ (VCC)  → 5V (VIN)
 *   Nâu (GND) → GND
 *
 * LƯU Ý: Nếu servo giật/rung, cấp nguồn riêng 5V cho servo!
 *        (dây Đỏ vào nguồn ngoài 5V, GND nguồn ngoài nối chung GND ESP32)
 */

#include <ESP32Servo.h>

#define SERVO_PIN 13
Servo myservo;

void setup() {
  Serial.begin(9600);
  delay(500);
  Serial.println("=== TEST SERVO SG90 ===");

  myservo.attach(SERVO_PIN);
  Serial.println("Servo da san sang!");
}

void loop() {
  // Quay 0° → 90° → 180° → 90° → 0°

  Serial.println("Goc 0 do");
  myservo.write(0);
  delay(1500);

  Serial.println("Goc 90 do (giua)");
  myservo.write(90);
  delay(1500);

  Serial.println("Goc 180 do");
  myservo.write(180);
  delay(1500);

  Serial.println("Goc 90 do (giua)");
  myservo.write(90);
  delay(1500);
}
