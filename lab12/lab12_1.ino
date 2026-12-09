/*
 * lab12_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: نام و نام خانوادگی کاربر را بگیر و در Serial Monitor
 * نمایش بده.
 *
 * فقط ارتباط سریال لازم است (بدون قطعه خارجی).
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_1: first name + last name"));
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
  Serial.println(F("Enter your first name:"));
  String first = readLine();
  if (first.length() == 0) { Serial.println(F("Timeout.")); return; }

  Serial.println(F("Enter your last name:"));
  String last = readLine();
  if (last.length() == 0) { Serial.println(F("Timeout.")); return; }

  String full = first + " " + last;     // اتصال نام و نام خانوادگی

  Serial.print(F("Full name: "));
  Serial.println(full);
  Serial.print(F("Stored length: "));
  Serial.print(full.length());
  Serial.println(F(" bytes"));
  Serial.println(F("--- next person ---"));
}
