const uint8_t POT = A0;
const double LIMIT = 4.0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab10_6: over-voltage warning above 4 V"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  Serial.print(F("Voltage = "));
  Serial.print(v, 3);
  Serial.print(F(" V"));

  if (v > LIMIT) {                     // warning condition
    Serial.println(F("   *** WARNING: voltage above 4 V ***"));
  } else {
    Serial.println(F("   OK"));
  }
  delay(200);
}
