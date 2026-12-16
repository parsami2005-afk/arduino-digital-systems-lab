const uint8_t RED = 9;
const unsigned long PHASE_MS = 5000UL;   // 5 s

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_8: 5-second phases managed with while"));
}

void loop() {
  /* phase 1: on for 5 s */
  digitalWrite(RED, HIGH);
  unsigned long t0 = millis();
  Serial.println(F("LED is ON for 5 s..."));
  while (millis() - t0 < PHASE_MS) {
    // timing loop; other work can run meanwhile
  }
  Serial.print(F("After 5 s, LED state = "));
  Serial.println(digitalRead(RED) == HIGH ? F("ON") : F("OFF"));

  /* phase 2: off for 5 s */
  digitalWrite(RED, LOW);
  t0 = millis();
  Serial.println(F("LED is OFF for 5 s..."));
  while (millis() - t0 < PHASE_MS) {
  }
  Serial.print(F("After 5 s, LED state = "));
  Serial.println(digitalRead(RED) == HIGH ? F("ON") : F("OFF"));

  Serial.println(F("Cycle finished; restarting."));
  delay(500);
}
