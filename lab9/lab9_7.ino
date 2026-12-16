const uint8_t POT_R = A0;
const uint8_t POT_Y = A1;
const uint8_t LED_R = 9;
const uint8_t LED_Y = 10;

void setup() {
  pinMode(LED_R, OUTPUT);
  pinMode(LED_Y, OUTPUT);
  analogWrite(LED_R, 0);
  analogWrite(LED_Y, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_7: two pots, two independent LED intensities"));
}

void loop() {
  int rawR = analogRead(POT_R);          // red potentiometer
  int rawY = analogRead(POT_Y);          // yellow potentiometer

  int pwmR = rawR / 4;
  int pwmY = rawY / 4;

  analogWrite(LED_R, pwmR);              // independent control
  analogWrite(LED_Y, pwmY);

  Serial.print(F("RED pot = ")); Serial.print(rawR);
  Serial.print(F(" -> "));       Serial.print(pwmR);
  Serial.print(F("   YELLOW pot = ")); Serial.print(rawY);
  Serial.print(F(" -> "));       Serial.println(pwmY);
  delay(100);
}
