/*
 * lab14_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای بنویس که یک عدد از کاربر بگیرد و بررسی کند
 * زوج است یا فرد.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab14_1: even / odd checker"));
}

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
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

  if (v % 2 == 0) {
    Serial.print(v); Serial.println(F(" -> EVEN (زوج)"));
  } else {
    Serial.print(v); Serial.println(F(" -> ODD (فرد)"));
  }
}
