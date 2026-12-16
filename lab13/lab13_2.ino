const uint8_t R = 3, G = 5, B = 6;
const uint8_t POT = A0;
const uint8_t CHANNEL = R;        // adjustable color

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  analogWrite(G, 0);
  analogWrite(B, 0);
  analogWrite(R, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_2: pot controls the red channel"));
}

void loop() {
  int raw = analogRead(POT);
  int value = map(raw, 0, 1023, 0, 255);

  analogWrite(CHANNEL, value);       // single channel only
  Serial.print(F("raw=")); Serial.print(raw);
  Serial.print(F("  red=")); Serial.println(value);
  delay(80);
}
