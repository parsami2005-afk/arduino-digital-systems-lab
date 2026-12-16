const uint8_t POT = A0;
const uint8_t RELAY = 7;
const bool RELAY_ACTIVE_LOW = true;   // common relay modules are active-low
const unsigned long WINDOW_MS = 1000;

void relayWrite(bool on) {
  if (RELAY_ACTIVE_LOW) digitalWrite(RELAY, on ? LOW : HIGH);
  else                  digitalWrite(RELAY, on ? HIGH : LOW);
}

void setup() {
  pinMode(RELAY, OUTPUT);
  relayWrite(false);
  Serial.begin(9600);
  Serial.println(F("lab11_12: pot -> relay (time-proportional dimming)"));
  Serial.println(F("WARNING: mains wiring only under supervision"));
}

void loop() {
  int raw = analogRead(POT);
  unsigned long onMs = map(raw, 0, 1023, 0, WINDOW_MS);  // 0..1000 ms

  unsigned long t0 = millis();
  if (onMs > 0) {
    relayWrite(true);
    while (millis() - t0 < onMs) { }        // on at start of window
    relayWrite(false);
  }
  while (millis() - t0 < WINDOW_MS) { }     // rest of window: off

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  duty=")); Serial.print(onMs);
  Serial.println(F(" ms/s"));
}
