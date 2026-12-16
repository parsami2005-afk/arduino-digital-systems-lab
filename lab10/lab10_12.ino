const uint8_t POT = A0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab10_12: potentiometer as temperature setpoint"));
}

void loop() {
  int raw = analogRead(POT);

  /* 0..1023 -> 0..500 (0.1 deg steps) -> 0.0..50.0 degrees */
  int tenths = map(raw, 0, 1023, 0, 500);
  double tempC = tenths / 10.0;

  Serial.print(F("Setpoint temperature = "));
  Serial.print(tempC, 1);
  Serial.println(F(" C"));
  delay(250);
}
