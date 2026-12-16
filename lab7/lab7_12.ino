const uint8_t BUTTON = 2;
const uint8_t LED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_12: press -> LED on for 2 s -> off"));
}

void loop() {
  // 1) wait for button press
  while (digitalRead(BUTTON) == HIGH) {
  }

  // 2) turn LED on
  digitalWrite(LED, HIGH);
  Serial.println(F("Button pressed: LED ON"));

  // 3) keep on for 2 s (timed check)
  unsigned long t0 = millis();
  while (millis() - t0 < 2000UL) {
  }

  // 4) turn off
  digitalWrite(LED, LOW);
  Serial.println(F("2 s elapsed: LED OFF"));

  // 5) wait for button release before next cycle
  while (digitalRead(BUTTON) == LOW) {
  }
  delay(150);
}
