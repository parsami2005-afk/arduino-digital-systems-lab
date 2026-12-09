/*
 * lab14_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر کاربر نام "علي" را وارد کرد پیام "سلام علي" و در
 * غیر این صورت پیام "نام شما ثبت شد" نمایش داده شود.
 *
 * نکته UTF-8: نام ممکن است با «ي» عربی یا «ی» فارسی نوشته شود؛
 * برنامه هر دو شکل را می‌پذیرد. فاصله‌ها و نیم‌فاصله نیز حذف می‌شوند.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab14_5: name check"));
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

/* حذف فاصله، نیم‌فاصله (ZWNJ) و کاراکترهای کنترلی از رشته */
String normalizeName(const String &in) {
  String out;
  const char zwnj[] = "\xE2\x80\x8C";     // U+200C نیم‌فاصله
  for (unsigned int i = 0; i < in.length(); i++) {
    char c = in[i];
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
    if (in.substring(i).startsWith(zwnj)) { i += 2; continue; }
    out += c;
  }
  return out;
}

void loop() {
  Serial.println(F("Enter your name:"));
  String name = readLine();
  if (name.length() == 0) { Serial.println(F("Timeout.")); return; }

  String n = normalizeName(name);

  /* «علي» با ي عربی (U+064A) و «علی» با ی فارسی (U+06CC) */
  bool isAli = (n == "\xD8\xB9\xD9\x84\xD9\x8A") ||
               (n == "\xD8\xB9\xD9\x84\xDB\x8C");

  if (isAli) {
    Serial.println(F("سلام علي"));        // پاسخ مخصوص نام علي
  } else {
    Serial.println(F("نام شما ثبت شد"));
  }
}
