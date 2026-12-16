const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_2: pot voltage -> LED, voltage printed"));
}

void loop() {
  int raw = analogRead(POT);
  double volts = raw * 5.0 / 1023.0;    // convert ADC to voltage
  int pwm = raw / 4;

  analogWrite(LED, pwm);

  Serial.print(F("V = ")); Serial.print(volts, 2);
  Serial.print(F(" V   PWM = ")); Serial.print(pwm);
  Serial.print(F("   duty = ")); Serial.print((pwm * 100) / 255);
  Serial.println(F("%"));
  delay(150);
}
