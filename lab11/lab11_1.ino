/*
 * lab11_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با پتانسیومتر مقدار روشنایی LED را تنظیم کن و مقدار آن
 * را در سریال نمایش بده.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_1: pot brightness + serial readout"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = map(raw, 0, 1023, 0, 255);
  analogWrite(LED, pwm);

  Serial.print(F("ADC=")); Serial.print(raw);
  Serial.print(F("  PWM=")); Serial.print(pwm);
  Serial.print(F("  brightness="));
  Serial.print((pwm * 100) / 255);
  Serial.println(F("%"));
  delay(120);
}
