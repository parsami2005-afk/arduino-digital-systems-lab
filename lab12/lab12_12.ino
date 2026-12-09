/*
 * lab12_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک رشته دریافت کن و آن را به‌صورت معکوس چاپ کن.
 *
 * معکوس‌سازی آگاه از UTF-8 است؛ بایت‌های یک حرف فارسی جابه‌جا نمی‌شوند
 * و خروجی خراب نمی‌شود.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_12: reverse a string"));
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

int utf8CharLen(uint8_t b) {
  if (b < 0x80) return 1;
  if ((b & 0xE0) == 0xC0) return 2;
  if ((b & 0xF0) == 0xE0) return 3;
  if ((b & 0xF8) == 0xF0) return 4;
  return 1;
}

String reverseUtf8(const String &s) {
  int starts[65];                       // حداکثر ۶۴ کاراکتر
  int count = 0, i = 0;
  while (i < (int)s.length() && count < 64) {
    starts[count++] = i;
    i += utf8CharLen((uint8_t)s[i]);
  }
  String out;
  for (int k = count - 1; k >= 0; k--) {
    int a = starts[k];
    int n = utf8CharLen((uint8_t)s[a]);
    out += s.substring(a, a + n);       // کاراکترها از آخر به اول
  }
  return out;
}

void loop() {
  Serial.println(F("Enter a string:"));
  String s = readLine();
  if (s.length() == 0) { Serial.println(F("Empty input.")); return; }

  Serial.print(F("Original: ")); Serial.println(s);
  Serial.print(F("Reversed: ")); Serial.println(reverseUtf8(s));
}
