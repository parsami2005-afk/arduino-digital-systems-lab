const uint8_t BUTTON = 2;
const uint8_t RED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_3: program is halted until the button is pressed"));
}

void loop() {
  digitalWrite(RED, LOW);
  Serial.println(F("Waiting for button (pin 2 to GND)..."));

  while (digitalRead(BUTTON) == HIGH) {
    // wait loop: do nothing until button is pressed
  }

  Serial.println(F("Button pressed -> continuing"));
  digitalWrite(RED, HIGH);             // LED on: program continued
  delay(1000);
  digitalWrite(RED, LOW);

  while (digitalRead(BUTTON) == LOW) { // wait for button release
  }
  Serial.println(F("Button released. Waiting again."));
  delay(200);
}
