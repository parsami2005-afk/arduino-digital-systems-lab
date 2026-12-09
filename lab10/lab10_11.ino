/*
 * lab10_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مقدار خوانده‌شده از پتانسیومتر را پردازش کن و آن را به
 * یک مقدار دیجیتال بین 0 و 1 تبدیل کن.
 *
 * آستانه وسط بازه (512) انتخاب شده است.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED -> پین 9 با مقاومت 220 اهم (نمایش خروجی دیجیتال)
 */
const uint8_t POT = A0;
const uint8_t LED = 9;
const int MID = 512;

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab10_11: analog value -> digital 0/1"));
}

void loop() {
  int raw = analogRead(POT);
  uint8_t digitalValue = (raw >= MID) ? 1 : 0;   // پردازش اصلی

  digitalWrite(LED, digitalValue ? HIGH : LOW);

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  ->  digital = ")); Serial.println(digitalValue);
  delay(150);
}
