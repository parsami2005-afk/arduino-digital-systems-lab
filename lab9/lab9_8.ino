const uint8_t POT = A0;
const uint8_t LEDS[] = {9, 10, 11};
const uint8_t N = 3;

void setup() {
  for (uint8_t i = 0; i < N; i++) {
    pinMode(LEDS[i], OUTPUT);
    analogWrite(LEDS[i], 0);
  }
  Serial.begin(9600);
  Serial.println(F("lab9_8: one pot voltage applied to three LEDs"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = raw / 4;

  for (uint8_t i = 0; i < N; i++) {
    analogWrite(LEDS[i], pwm);           // all LEDs share one voltage
  }

  Serial.print(F("V = ")); Serial.print(raw * 5.0 / 1023.0, 2);
  Serial.print(F(" V, PWM = ")); Serial.print(pwm);
  Serial.println(F(" -> LEDs 9,10,11"));
  delay(100);
}
