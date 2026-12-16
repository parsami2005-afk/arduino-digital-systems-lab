const uint8_t LED = 9;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

double readPositive(const __FlashStringHelper *prompt, double maxv) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    double v = s.toFloat();
    if (v > 0.0 && v <= maxv) return v;
    Serial.println(F("Invalid positive value, retry."));
  }
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_3: Ohm's law  V = I * R"));
}

void loop() {
  double iMa = readPositive(F("Current I in mA (0-100):"), 100.0);
  double r   = readPositive(F("Resistance R in ohm (1-100000):"), 100000.0);

  double iA = iMa / 1000.0;            // milliamps -> amps
  double v  = iA * r;                  // Ohm's law

  Serial.print(F("V = I * R = "));
  Serial.print(iA, 4); Serial.print(F(" A * "));
  Serial.print(r, 0);  Serial.print(F(" ohm = "));
  Serial.print(v, 3);  Serial.println(F(" V"));

  /* show result on LED: 0..5 V -> brightness 0..255 */
  int pwm = (v >= 5.0) ? 255 : (int)(v / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);
  Serial.print(F("LED brightness set to PWM "));
  Serial.println(pwm);
}
