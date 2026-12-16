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

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_5: enter the pot voltage (0..5 V) via serial"));
}

void loop() {
  Serial.println(F("Pot voltage (V):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  double v = strtod(line.c_str(), &end);
  if (end == line.c_str() || *end != '\0') { Serial.println(F("Invalid number.")); return; }
  if (!(v >= 0.0 && v <= 5.0)) { Serial.println(F("Range 0..5 V.")); return; }

  int raw = (int)(v / 5.0 * 1023.0 + 0.5);  // equivalent ADC value
  int pwm = raw / 4;
  analogWrite(LED, pwm);

  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F("  ADC~")); Serial.print(raw);
  Serial.print(F("  PWM = ")); Serial.println(pwm);
}
