const uint8_t LDR = A1;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_5: LDR-controlled night light"));
}

void loop() {
  int light = analogRead(LDR);        // more light -> larger value

  /* light 0..1023 -> brightness 255..0 (inverted) */
  int brightness = map(light, 0, 1023, 255, 0);
  analogWrite(LED, brightness);

  Serial.print(F("light ADC=")); Serial.print(light);
  Serial.print(F("  LED PWM=")); Serial.println(brightness);
  delay(120);
}
