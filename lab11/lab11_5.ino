/*
 * lab11_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار پتانسیومتر از 3 ولت بیشتر شد، پیام
 * "ولتاژ بالاست" را در Serial Monitor نمایش بده.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;
const double LIMIT = 3.0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab11_5: over-voltage message"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  Serial.print(F("V = ")); Serial.print(v, 2); Serial.print(F(" V  "));

  if (v > LIMIT) {
    Serial.println(F("ولتاژ بالاست"));     // پیام فارسی (UTF-8)
  } else {
    Serial.println(F("voltage OK"));
  }
  delay(200);
}
