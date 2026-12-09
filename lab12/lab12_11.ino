/*
 * lab12_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک نام بگیر و حروف آن را به‌صورت جداگانه نمایش بده.
 *
 * پیاده‌سازی آگاه از UTF-8: هر حرف فارسی (۲ بایت) به‌درستی یک واحد
 * در نظر گرفته می‌شود.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_11: print each character separately"));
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

void loop() {
  Serial.println(F("Enter a name:"));
  String name = readLine();
  if (name.length() == 0) { Serial.println(F("Empty input.")); return; }

  Serial.println(F("Characters:"));
  int i = 0, index = 1;
  while (i < (int)name.length()) {
    int n = utf8CharLen((uint8_t)name[i]);
    String ch = name.substring(i, i + n);    // یک کاراکتر کامل
    Serial.print(index);
    Serial.print(F(": "));
    Serial.println(ch);
    i += n;
    index++;
  }
  Serial.print(F("Total: ")); Serial.println(index - 1);
}
