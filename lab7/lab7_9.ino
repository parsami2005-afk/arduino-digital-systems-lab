const uint8_t BUTTON = 2;
const uint8_t LED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_9: run until the button input changes"));
}

void loop() {
  bool initial = digitalRead(BUTTON);   // initial button state
  Serial.print(F("Initial button state = "));
  Serial.println(initial ? F("RELEASED (HIGH)") : F("PRESSED (LOW)"));
  Serial.println(F("Running heartbeat until the state changes..."));

  unsigned long last = 0;
  int beat = 0;
  while (digitalRead(BUTTON) == initial) {   // unchanged condition
    if (millis() - last >= 800) {           // special command: pulse
      last = millis();
      beat++;
      digitalWrite(LED, !digitalRead(LED));
      Serial.print(F("heartbeat "));
      Serial.println(beat);
    }
  }

  digitalWrite(LED, LOW);
  Serial.println(F("Button input changed -> leaving the while loop."));
  delay(300);
}
