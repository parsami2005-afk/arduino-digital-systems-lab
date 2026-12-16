const uint8_t POT = A0;
const uint8_t LED = 9;
const double VMIN = 2.0, VMAX = 4.0;

unsigned long lastToggle = 0;
bool state = false;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab11_11: blink only inside 2..4 V window"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;
  bool inside = (v >= VMIN && v <= VMAX);

  if (inside) {
    if (millis() - lastToggle >= 400) {      // 400 ms blink
      lastToggle = millis();
      state = !state;
      digitalWrite(LED, state ? HIGH : LOW);
    }
  } else {
    digitalWrite(LED, LOW);                  // outside window: off
    state = false;
  }

  Serial.print(F("V=")); Serial.print(v, 2);
  Serial.print(F("  ")); Serial.println(inside ? F("BLINKING") : F("OFF"));
  delay(100);
}
