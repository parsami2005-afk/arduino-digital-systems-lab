/*
 * lab14_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک مقدار از کاربر بگیر و بررسی کن آیا مضرب 3 است یا نه.
 *
 * فقط ارتباط سریال لازم است.
 */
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
  Serial.println(F("lab14_11: multiple of 3?"));
}

void loop() {
  Serial.println(F("Enter an integer:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Not an integer."));
    return;
  }

  if (v % 3 == 0) {                       // بررسی بخش‌پذیری بر 3
    Serial.print(v); Serial.println(F(" is a multiple of 3"));
  } else {
    Serial.print(v); Serial.print(F(" is NOT a multiple of 3 (remainder "));
    Serial.print(v % 3); Serial.println(F(")"));
  }
}
