const uint8_t UP_BTN = 2;
const uint8_t DOWN_BTN = 4;
const uint8_t R = 3, G = 5, B = 6;

int redLevel = 128;                // start from middle

bool pressed(uint8_t pin, bool &last) {
  bool now = (digitalRead(pin) == LOW);
  bool edge = now && !last;        // moment of press only
  last = now;
  return edge;
}

void setup() {
  pinMode(UP_BTN, INPUT_PULLUP);
  pinMode(DOWN_BTN, INPUT_PULLUP);
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  analogWrite(G, 0); analogWrite(B, 0);
  analogWrite(R, redLevel);
  Serial.begin(9600);
  Serial.println(F("lab13_3: two buttons adjust red intensity"));
  Serial.print(F("start red = ")); Serial.println(redLevel);
}

void loop() {
  static bool lastUp = false, lastDown = false;

  if (pressed(UP_BTN, lastUp)) {
    redLevel = min(255, redLevel + 15);      // increase
    analogWrite(R, redLevel);
    Serial.print(F("UP   -> ")); Serial.println(redLevel);
  }
  if (pressed(DOWN_BTN, lastDown)) {
    redLevel = max(0, redLevel - 15);        // decrease
    analogWrite(R, redLevel);
    Serial.print(F("DOWN -> ")); Serial.println(redLevel);
  }
  delay(20);                                 // button debounce delay
}
