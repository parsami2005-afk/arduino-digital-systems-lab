/*
 * lab8_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: پروژه‌ای که در آن LED شدت روشنایی خود را از کم به زیاد
 * و سپس از زیاد به کم تغییر دهد (تنفس نوری).
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const uint8_t STEP = 5;         // گام تغییر شدت
const unsigned int DT = 25;     // میلی‌ثانیه بین گام‌ها

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_4: LED breathing (fade up and down)"));
}

void loop() {
  /* از کم به زیاد */
  for (int b = 0; b <= 255; b += STEP) {
    analogWrite(LED, b);
    delay(DT);
  }
  /* از زیاد به کم */
  for (int b = 255; b >= 0; b -= STEP) {
    analogWrite(LED, b);
    delay(DT);
  }
  Serial.println(F("breathing cycle completed"));
}
