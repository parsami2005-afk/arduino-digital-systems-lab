const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_1: potentiometer -> LED brightness"));
}

void loop() {
  int raw = analogRead(POT);        // 0..1023
  int pwm = raw / 4;                // 1023/4 = 255 -> simple mapping

  analogWrite(LED, pwm);

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  PWM = ")); Serial.println(pwm);
  delay(100);
}
