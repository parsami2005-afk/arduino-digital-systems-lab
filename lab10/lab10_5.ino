const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab10_5: 0..1023 mapped to 0..255"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = map(raw, 0, 1023, 0, 255);   // explicit range mapping
  analogWrite(LED, pwm);

  Serial.print(F("ADC ")); Serial.print(raw);
  Serial.print(F(" -> PWM ")); Serial.println(pwm);
  delay(120);
}
