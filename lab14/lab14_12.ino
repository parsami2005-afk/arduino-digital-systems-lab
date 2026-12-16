const uint8_t BUTTON = 2;
const uint8_t LED = 9;
const unsigned long WINDOW_MS = 600;

unsigned long lastPress = 0;
bool waitingSecond = false;
bool lastState = false;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_12: double-click within 600 ms turns LED on"));
}

void loop() {
  bool now = (digitalRead(BUTTON) == LOW);

  if (now && !lastState) {                    // press edge
    unsigned long t = millis();

    if (waitingSecond && (t - lastPress <= WINDOW_MS)) {
      digitalWrite(LED, HIGH);                // two presses in a row
      Serial.println(F("double press -> LED ON"));
      waitingSecond = false;
    } else {
      waitingSecond = true;                   // first press
      Serial.println(F("first press..."));
    }
    lastPress = t;
    delay(25);                                // debounce
  }
  lastState = now;

  /* if the window passed, the wait for the second press expires */
  if (waitingSecond && (millis() - lastPress > WINDOW_MS)) {
    waitingSecond = false;
    Serial.println(F("window expired (single press)"));
  }

  /* LED stays on after a valid double press until the board is reset */
}
