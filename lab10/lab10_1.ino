const uint8_t POT = A0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab10_1: potentiometer voltage on Serial Monitor"));
}

void loop() {
  int raw = analogRead(POT);             // 0..1023
  double v = raw * 5.0 / 1023.0;         // voltage in volts

  Serial.print(F("ADC = "));
  Serial.print(raw);
  Serial.print(F("   Voltage = "));
  Serial.print(v, 3);
  Serial.println(F(" V"));
  delay(250);
}
