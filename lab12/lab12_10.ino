/*
 * lab12_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: کلمه‌ای از کاربر بگیر و تعداد حروف آن را نمایش بده.
 *
 * شمارش آگاه از UTF-8 است: حروف فارسی دو بایتی‌اند و نباید دو حرف
 * شمرده شوند.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_10: number of characters in a word"));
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

/* طول یک کاراکتر UTF-8 بر اساس بایت اول */
int utf8CharLen(uint8_t b) {
  if (b < 0x80) return 1;
  if ((b & 0xE0) == 0xC0) return 2;
  if ((b & 0xF0) == 0xE0) return 3;
  if ((b & 0xF8) == 0xF0) return 4;
  return 1;
}

int utf8Length(const String &s) {
  int count = 0, i = 0;
  while (i < (int)s.length()) {
    i += utf8CharLen((uint8_t)s[i]);
    count++;
  }
  return count;
}

void loop() {
  Serial.println(F("Enter a word:"));
  String w = readLine();
  if (w.length() == 0) { Serial.println(F("Empty input.")); return; }

  Serial.print(F("Word: ")); Serial.println(w);
  Serial.print(F("Characters: ")); Serial.println(utf8Length(w));
  Serial.print(F("Bytes: "));      Serial.println(w.length());
}
