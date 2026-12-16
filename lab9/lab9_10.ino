const uint8_t POT = A0;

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
  Serial.begin(9600);
  Serial.println(F("lab9_10: current through a resistor, I = V/R"));
  Serial.println(F("Enter the resistor value in ohm:"));
}

double g_r = 1000.0;   // default value 1k

void loop() {
  if (Serial.available()) {
    String line = readLine();
    double r = line.toFloat();
    if (r > 0.0 && r <= 1000000.0) {
      g_r = r;
      Serial.print(F("R = ")); Serial.print(g_r, 0); Serial.println(F(" ohm"));
    } else {
      Serial.println(F("Invalid R; keeping previous value."));
    }
    Serial.println(F("Enter a new R or just watch the current:"));
  }

  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;
  double iMa = (v / g_r) * 1000.0;      // amps -> milliamps

  Serial.print(F("V_pot = ")); Serial.print(v, 3);
  Serial.print(F(" V,  I = ")); Serial.print(iMa, 3);
  Serial.println(F(" mA"));
  delay(500);
}
