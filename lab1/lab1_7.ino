const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b, const __FlashStringHelper *name) {
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
  Serial.print(F("color: "));
  Serial.print(name);
  Serial.print(F("  (R=")); Serial.print(r);
  Serial.print(F(" G="));   Serial.print(g);
  Serial.print(F(" B="));   Serial.print(b);
  Serial.println(F(")"));
}

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  analogWrite(R, 0);
  analogWrite(G, 0);
  analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab1_7: RGB LED sequence red -> green -> blue"));
}

void loop() {
  showColor(255, 0, 0, F("RED"));
  delay(1000);

  showColor(0, 255, 0, F("GREEN"));
  delay(1000);

  showColor(0, 0, 255, F("BLUE"));
  delay(1000);

  showColor(0, 0, 0, F("OFF"));
  delay(500);
}
