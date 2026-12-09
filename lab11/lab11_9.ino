/*
 * lab11_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با پتانسیومتر زاویه یک سروو موتور را تنظیم کن.
 *
 * سیم‌بندی سروو (SG90):
 *   سیم نارنجی (Signal) -> D12
 *   سیم قرمز (VCC)      -> 5V (برای سروو بهتر است منبع جدا 5V/1A)
 *   سیم قهوه‌ای (GND)   -> GND مشترک
 * پتانسیومتر: 5V / GND / وسط -> A0
 *
 * توجه: کتابخانه Servo از Timer1 استفاده می‌کند؛ در این برنامه PWM
 * پین‌های 9 و 10 استفاده نمی‌شود تا تداخلی پیش نیاید.
 */
#include <Servo.h>

Servo myservo;
const uint8_t POT = A0;
const uint8_t SERVO_PIN = 12;

void setup() {
  myservo.attach(SERVO_PIN);
  myservo.write(90);
  Serial.begin(9600);
  Serial.println(F("lab11_9: pot -> servo angle 0..180"));
}

void loop() {
  int raw = analogRead(POT);
  int angle = map(raw, 0, 1023, 0, 180);
  myservo.write(angle);

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  angle=")); Serial.print(angle);
  Serial.println(F(" deg"));
  delay(50);
}
