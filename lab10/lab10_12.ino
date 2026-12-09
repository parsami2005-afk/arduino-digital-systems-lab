/*
 * lab10_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از پتانسیومتر مقدار دما را تنظیم کن و در
 * Serial Monitor نمایش بده.
 *
 * تفسیر: پتانسیومتر نقش «تنظیم‌کننده دما» (Setpoint) را دارد؛
 * مقدار 0..1023 به 0..50.0 درجه سلسیوس نگاشت می‌شود. سنسور فیزیکی
 * دما در این مسئله لازم نیست.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab10_12: potentiometer as temperature setpoint"));
}

void loop() {
  int raw = analogRead(POT);

  /* 0..1023 -> 0..500 دهم‌درجه -> 0.0..50.0 درجه */
  int tenths = map(raw, 0, 1023, 0, 500);
  double tempC = tenths / 10.0;

  Serial.print(F("Setpoint temperature = "));
  Serial.print(tempC, 1);
  Serial.println(F(" C"));
  delay(250);
}
