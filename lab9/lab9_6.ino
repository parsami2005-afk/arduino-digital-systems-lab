/*
 * lab9_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با پتانسیومتر و قانون اهم محاسبه کن چه ولتاژی باید به
 * LED اعمال شود تا جریان آن برابر 10 میلی‌آمپر باشد.
 *
 * V = I × R  با  I = 10 mA = 0.010 A
 * برای مقاومت سری 220 اهم: V = 0.010 × 220 = 2.2 ولت
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED -> پین 9 (PWM) با مقاومت 220 اهم
 */
const uint8_t POT = A0;
const uint8_t LED = 9;
const double TARGET_I = 0.010;   // 10 میلی‌آمپر

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_6: voltage needed for 10 mA through the series resistor"));
}

void loop() {
  Serial.println(F("Series resistance R in ohm (default 220):"));
  String line = readLine();
  double r = line.length() ? line.toFloat() : 220.0;
  if (r <= 0.0 || r > 100000.0) { Serial.println(F("Invalid R.")); return; }

  double vNeeded = TARGET_I * r;       // قانون اهم
  Serial.print(F("For I = 10 mA and R = "));
  Serial.print(r, 0); Serial.print(F(" ohm -> V = "));
  Serial.print(vNeeded, 3); Serial.println(F(" V"));

  int pwm = vNeeded >= 5.0 ? 255 : (int)(vNeeded / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);
  Serial.print(F("PWM set to ")); Serial.println(pwm);

  int raw = analogRead(POT);
  Serial.print(F("Current pot voltage: "));
  Serial.print(raw * 5.0 / 1023.0, 2);
  Serial.println(F(" V (for comparison)"));
  delay(300);
}
