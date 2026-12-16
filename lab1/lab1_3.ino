const uint8_t BUTTON = 2;
const uint8_t LED = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_3: hold button to light the LED"));
}

void loop() {
  bool pressed = (digitalRead(BUTTON) == LOW);   // active-low

  digitalWrite(LED, pressed ? HIGH : LOW);
  Serial.println(pressed ? F("button pressed  -> LED ON")
                         : F("button released -> LED OFF"));
  delay(50);                                     // reduce noise and output volume
}
