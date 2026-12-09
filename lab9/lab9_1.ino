/*
 * lab9_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با پتانسیومتر شدت روشنایی LED را تغییر بده؛ از analogRead
 * برای خواندن پتانسیومتر و از analogWrite برای کنترل LED استفاده کن.
 *
 * سیم‌بندی: پتانسیومتر 10k: دو سر به 5V و GND، وسط (wiper) به A0
 *           LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_1: potentiometer -> LED brightness"));
}

void loop() {
  int raw = analogRead(POT);        // 0..1023
  int pwm = raw / 4;                // 1023/4 = 255 -> نگاشت ساده

  analogWrite(LED, pwm);

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  PWM = ")); Serial.println(pwm);
  delay(100);
}
