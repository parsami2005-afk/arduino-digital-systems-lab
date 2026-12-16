const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_11: applied LED voltage reported on serial"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = raw / 4;
  analogWrite(LED, pwm);

  double vIn   = raw * 5.0 / 1023.0;    // potentiometer voltage
  double vLed  = pwm * 5.0 / 255.0;     // average voltage applied to LED

  Serial.print(F("V_pot = ")); Serial.print(vIn, 2);
  Serial.print(F(" V  ->  V_LED(avg) = ")); Serial.print(vLed, 2);
  Serial.println(F(" V"));
  delay(200);
}
