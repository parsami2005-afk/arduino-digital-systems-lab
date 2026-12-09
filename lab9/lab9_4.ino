/*
 * lab9_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: پتانسیومتر را به آردوینو وصل کن، ولتاژ ورودی را تغییر بده
 * و با analogWrite شدت روشنایی LED را تغییر بده.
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
  Serial.println(F("lab9_4: turn the pot to change the LED brightness"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = map(raw, 0, 1023, 0, 255);   // نگاشت کامل بازه
  analogWrite(LED, pwm);

  Serial.print(F("pot = ")); Serial.print(raw);
  Serial.print(F(" / 1023  ->  PWM = ")); Serial.println(pwm);
  delay(100);
}
