/*
 * lab12_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از کاربر یک مقدار اعشاری بگیر، آن را دو برابر کن و
 * نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_3: double a decimal number"));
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
  Serial.println(F("Enter a decimal number:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  double x = strtod(line.c_str(), &end);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Not a valid decimal number."));
    return;
  }

  double d = x * 2.0;                   // دو برابر کردن

  Serial.print(F("Input  = ")); Serial.println(x, 4);
  Serial.print(F("Double = ")); Serial.println(d, 4);
}
