const uint8_t POT = A0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab9_9: continuous potentiometer voltage logging"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  V = ")); Serial.print(v, 3);
  Serial.print(F(" V  ("));
  /* simple text plot to see changes */
  int bar = raw / 64;                    // 0..15
  for (int i = 0; i < bar; i++) Serial.print('#');
  Serial.println(F(")"));
  delay(200);                            // 5 samples/s
}
