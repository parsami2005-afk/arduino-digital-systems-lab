const uint8_t RED = 9;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_12: decimal number -> LED on-time in seconds"));
}

void loop() {
  Serial.println(F("Enter on-time in seconds, e.g. 0.25 up to 10.0:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  double sec = strtod(line.c_str(), &end);
  if (end == line.c_str() || *end != '\0' || !(sec >= 0.01 && sec <= 10.0)) {
    Serial.println(F("Invalid value (allowed 0.01 .. 10.0 s)."));
    return;
  }

  unsigned long ms = (unsigned long)(sec * 1000.0 + 0.5);   // convert seconds to ms
  Serial.print(F("LED ON for ")); Serial.print(ms); Serial.println(F(" ms"));

  digitalWrite(RED, HIGH);
  delay(ms);                            // decimal on duration
  digitalWrite(RED, LOW);

  Serial.println(F("LED turned OFF. Enter a new value."));
}
