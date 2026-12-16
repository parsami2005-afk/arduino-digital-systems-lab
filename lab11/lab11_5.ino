const uint8_t POT = A0;
const double LIMIT = 3.0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab11_5: over-voltage message"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  Serial.print(F("V = ")); Serial.print(v, 2); Serial.print(F(" V  "));

  if (v > LIMIT) {
    Serial.println(F("ولتاژ بالاست"));     // Persian message (UTF-8)
  } else {
    Serial.println(F("voltage OK"));
  }
  delay(200);
}
