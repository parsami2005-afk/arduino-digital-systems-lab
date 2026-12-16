const uint8_t BUTTON = 2;
const uint8_t LED = 9;
const unsigned long HOLD_MS = 3000UL;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_8: press = ON, hold >3 s = OFF"));
}

void loop() {
  /* wait for press */
  while (digitalRead(BUTTON) == HIGH) {
  }
  delay(20);                                  // debounce

  digitalWrite(LED, HIGH);                    // on when pressed
  Serial.println(F("Pressed -> LED ON"));

  unsigned long pressStart = millis();
  bool turnedOff = false;

  /* while held, measure how long it is pressed */
  while (digitalRead(BUTTON) == LOW) {
    if (!turnedOff && millis() - pressStart >= HOLD_MS) {
      digitalWrite(LED, LOW);
      turnedOff = true;
      Serial.println(F("Held > 3 s -> LED OFF"));
    }
  }

  if (!turnedOff) {
    Serial.println(F("Released before 3 s -> LED stays ON"));
  }
  delay(200);                                 // prevent repeated detection
}
