/*
 * lab10_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مقدار ولتاژ خوانده‌شده را به بازه 0 تا 255 نگاشت کن و
 * برای تنظیم روشنایی LED استفاده کن.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED -> پین 9 (PWM) با مقاومت 220 اهم
 */
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab10_5: 0..1023 mapped to 0..255"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = map(raw, 0, 1023, 0, 255);   // نگاشت صریح بازه
  analogWrite(LED, pwm);

  Serial.print(F("ADC ")); Serial.print(raw);
  Serial.print(F(" -> PWM ")); Serial.println(pwm);
  delay(120);
}
