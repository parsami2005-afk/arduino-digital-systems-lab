/*
 * lab1_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه از يك LED و مقاومت 220 Ω براي محافظت
 * از LED استفاده كند. كد آردوينو را طوري بنويسيد كه LED به مدت 2 ثانيه
 * روشن باشد و سپس خاموش شود.
 *
 * سیم‌بندی:
 *   آند LED -> پین D9
 *   کاتد LED -> مقاومت 220 اهم -> GND
 *
 * نقش مقاومت: محدود کردن جریان LED. بدون آن، جریان از پین آردوینو
 * بیشتر از حد مجاز می‌شود و LED یا پین آسیب می‌بیند.
 * جریان تقریبی: (5 − 2) ÷ 220 ≈ 13.6 میلی‌آمپر.
 */
const uint8_t LED = 9;
const unsigned long ON_MS  = 2000;   // 2 ثانیه روشن
const unsigned long OFF_MS = 1000;   // 1 ثانیه خاموش بین تکرارها

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_6: LED on for 2 s with 220 ohm series resistor"));
}

void loop() {
  digitalWrite(LED, HIGH);
  Serial.println(F("LED ON  (2 s)"));
  delay(ON_MS);

  digitalWrite(LED, LOW);
  Serial.println(F("LED OFF"));
  delay(OFF_MS);
}
