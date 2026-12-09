/*
 * lab9_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداری طراحی کن که ولتاژ ورودی به پتانسیومتر را به صورت
 * پیوسته تغییر دهد و تغییرات را در سریال نمایش دهد.
 *
 * (تغییر ولتاژ با چرخاندن پتانسیومتر انجام می‌شود؛ برنامه پیوسته
 * نمونه‌گیری و گزارش می‌کند.)
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab9_9: continuous potentiometer voltage logging"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  V = ")); Serial.print(v, 3);
  Serial.print(F(" V  ("));
  /* نمودار متنی ساده برای دیدن تغییرات */
  int bar = raw / 64;                    // 0..15
  for (int i = 0; i < bar; i++) Serial.print('#');
  Serial.println(F(")"));
  delay(200);                            // 5 نمونه در ثانیه
}
