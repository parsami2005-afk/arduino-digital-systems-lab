const uint8_t POT = A0;
const uint8_t RED = 9;
const uint8_t YELLOW = 10;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  analogWrite(RED, 0);
  analogWrite(YELLOW, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_2: complementary brightness on two LEDs"));
}

void loop() {
  int raw = analogRead(POT);
  int a = map(raw, 0, 1023, 0, 255);

  analogWrite(RED, a);              // one brighter
  analogWrite(YELLOW, 255 - a);     // the other dimmer

  Serial.print(F("RED=")); Serial.print(a);
  Serial.print(F("  YELLOW=")); Serial.println(255 - a);
  delay(100);
}
