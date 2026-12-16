const uint8_t BTN[3] = {2, 4, 7};
const uint8_t LED[3] = {9, 10, 11};
const char *NAMES[3] = {"RED", "GREEN", "BLUE"};

int active = -1;                 // -1 means all off
bool lastBtn[3] = {false, false, false};

void apply() {
  for (uint8_t i = 0; i < 3; i++) {
    digitalWrite(LED[i], (i == active) ? HIGH : LOW);
  }
  if (active < 0) {
    Serial.println(F("all LEDs OFF"));
  } else {
    Serial.print(F("selected: "));
    Serial.println(NAMES[active]);
  }
}

void setup() {
  for (uint8_t i = 0; i < 3; i++) {
    pinMode(BTN[i], INPUT_PULLUP);
    pinMode(LED[i], OUTPUT);
    digitalWrite(LED[i], LOW);
  }
  Serial.begin(9600);
  Serial.println(F("lab1_12: three buttons select one of three LEDs"));
  apply();
}

void loop() {
  for (uint8_t i = 0; i < 3; i++) {
    bool now = (digitalRead(BTN[i]) == LOW);
    if (now && !lastBtn[i]) {          // press edge
      active = (active == (int)i) ? -1 : (int)i;   // press again = off
      apply();
      delay(25);                       // debounce
    }
    lastBtn[i] = now;
  }
}
