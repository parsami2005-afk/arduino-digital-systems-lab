const uint8_t POT = A0;
const uint8_t MOTOR = 6;

void setup() {
  pinMode(MOTOR, OUTPUT);
  analogWrite(MOTOR, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_7: pot -> DC motor speed"));
}

void loop() {
  int raw = analogRead(POT);
  int speed = map(raw, 0, 1023, 0, 255);
  analogWrite(MOTOR, speed);

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  speed PWM=")); Serial.print(speed);
  Serial.print(F(" ("));
  Serial.print((speed * 100) / 255);
  Serial.println(F("%)"));
  delay(120);
}
