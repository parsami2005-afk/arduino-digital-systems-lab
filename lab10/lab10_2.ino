/*
 * lab10_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از پتانسیومتر برای کنترل شدت روشنایی LED استفاده کن.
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
  Serial.println(F("lab10_2: potentiometer dimmer"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = raw / 4;                  // 0..1023 -> 0..255
  analogWrite(LED, pwm);

  Serial.print(F("PWM = "));
  Serial.print(pwm);
  Serial.print(F(" ("));
  Serial.print((pwm * 100) / 255);
  Serial.println(F("%)"));
  delay(100);
}
