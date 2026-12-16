const uint8_t LED = 9;
const uint8_t STEP = 5;         // intensity step
const unsigned int DT = 25;     // milliseconds between steps

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_4: LED breathing (fade up and down)"));
}

void loop() {
  /* low to high */
  for (int b = 0; b <= 255; b += STEP) {
    analogWrite(LED, b);
    delay(DT);
  }
  /* high to low */
  for (int b = 255; b >= 0; b -= STEP) {
    analogWrite(LED, b);
    delay(DT);
  }
  Serial.println(F("breathing cycle completed"));
}
