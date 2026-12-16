const uint8_t BUTTON = 2;
const uint8_t LED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_6: blocked in a while loop until the button is pressed"));
}

void loop() {
  Serial.println(F("Program paused. Press the button to continue."));
  digitalWrite(LED, LOW);

  while (digitalRead(BUTTON) == HIGH) {
    // do nothing; just wait
  }

  Serial.println(F("Button detected: unblocking the program."));
  for (int i = 0; i < 3; i++) {         // work after program continues
    digitalWrite(LED, HIGH);
    delay(150);
    digitalWrite(LED, LOW);
    delay(150);
  }

  while (digitalRead(BUTTON) == LOW) {  // wait for button release
  }
  Serial.println(F("Released. Pausing again."));
  delay(200);
}
