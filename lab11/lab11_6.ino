const uint8_t POT = A0;
const uint8_t BUZZER = 4;

void setup() {
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab11_6: pot sets buzzer frequency (100-2500 Hz)"));
}

void loop() {
  int raw = analogRead(POT);
  int freq = map(raw, 0, 1023, 100, 2500);   // map to audible range

  tone(BUZZER, freq);                        // generate wave at given frequency

  Serial.print(F("freq = ")); Serial.print(freq);
  Serial.println(F(" Hz"));
  delay(100);
}
