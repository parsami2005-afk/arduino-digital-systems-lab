const uint8_t POT = A0;
const uint8_t SPK = 9;

void setup() {
  pinMode(SPK, OUTPUT);
  analogWrite(SPK, 0);
  Serial.begin(9600);
  Serial.println(F("lab10_8: potentiometer controls speaker loudness (PWM duty)"));
}

void loop() {
  int raw = analogRead(POT);
  int duty = map(raw, 0, 1023, 0, 127);   // max 50% to reduce power

  analogWrite(SPK, duty);

  Serial.print(F("pot = ")); Serial.print(raw);
  Serial.print(F("  speaker duty = ")); Serial.print(duty);
  Serial.println(F("/255"));
  delay(100);
}
