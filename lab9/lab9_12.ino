const uint8_t POT = A0;
const uint8_t LED = 9;

int lastPwm = -1;                 // print only on change

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_12: continuous pot control with status output"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = raw / 4;
  analogWrite(LED, pwm);

  if (abs(pwm - lastPwm) >= 2) {          // noticeable change
    lastPwm = pwm;
    double v = raw * 5.0 / 1023.0;
    Serial.print(F("pot "));
    Serial.print(raw);
    Serial.print(F("/1023 = "));
    Serial.print(v, 2);
    Serial.print(F(" V -> PWM "));
    Serial.print(pwm);
    Serial.print(F(" ("));
    Serial.print((pwm * 100) / 255);
    Serial.println(F("%)"));
  }
  delay(60);
}
