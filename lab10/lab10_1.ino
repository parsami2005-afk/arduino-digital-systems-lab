/*
 * lab10_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مقدار ولتاژ خوانده‌شده از پتانسیومتر را محاسبه کن و در
 * Serial Monitor نمایش بده.
 *
 * سیم‌بندی: پتانسیومتر 10k: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab10_1: potentiometer voltage on Serial Monitor"));
}

void loop() {
  int raw = analogRead(POT);             // 0..1023
  double v = raw * 5.0 / 1023.0;         // ولتاژ بر حسب ولت

  Serial.print(F("ADC = "));
  Serial.print(raw);
  Serial.print(F("   Voltage = "));
  Serial.print(v, 3);
  Serial.println(F(" V"));
  delay(250);
}
