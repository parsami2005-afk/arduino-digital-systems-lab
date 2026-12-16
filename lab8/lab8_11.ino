const uint8_t LED = 9;
const uint8_t STEP = 15;        // display/change step

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_11: sweep 0..255 with serial status"));
}

void loop() {
  for (int b = 0; b <= 255; b += STEP) {
    analogWrite(LED, b);
    Serial.print(F("brightness = "));
    Serial.print(b);
    Serial.print(F("  duty = "));
    Serial.print((b * 100) / 255);
    Serial.println(F("%"));
    delay(120);
  }
  analogWrite(LED, 255);
  Serial.println(F("reached 255 (full on)"));
  delay(1000);
  analogWrite(LED, 0);
  Serial.println(F("reset to 0, sweeping again"));
  delay(500);
}
