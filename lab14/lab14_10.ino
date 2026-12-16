String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab14_10: temperature advice"));
}

void loop() {
  Serial.println(F("Enter temperature in Celsius:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double t = line.toFloat();

  if (t < 15.0) {
    Serial.println(F("هوا سرد است"));
  } else if (t > 30.0) {
    Serial.println(F("هوا گرم است"));
  } else {
    Serial.println(F("هوا معتدل است"));
  }
}
