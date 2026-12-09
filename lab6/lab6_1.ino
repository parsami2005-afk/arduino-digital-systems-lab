/*
 * lab6_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: تعداد دفعات چشمک زدن LED قرمز را از کاربر بگیر،
 * همان مقدار را در سریال چاپ کن و LED را همان تعداد بار چشمک بزن.
 *
 * سیم‌بندی: LED قرمز از پین 9 (با مقاومت 220 اهم) به GND
 */
const uint8_t RED = 9;                 // LED قرمز (خروجی)
const unsigned int ON_MS  = 300;       // مدت روشن بودن هر چشمک
const unsigned int OFF_MS = 300;       // مدت خاموش بودن هر چشمک

/* ---------- کمکی‌های ورودی سریال ---------- */
String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {                 // انتظار برای اولین کاراکتر
    if (millis() - t0 > 60000UL) return String(""); // مهلت 60 ثانیه
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

long readInt(const __FlashStringHelper *prompt, long lo, long hi) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, try again.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= lo && v <= hi) return v;
    Serial.println(F("Invalid value, please retry."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_1: red LED blink counter"));
}

void loop() {
  long n = readInt(F("How many times should the red LED blink? (0-100)"), 0, 100);

  Serial.print(F("Requested blink count: "));
  Serial.println(n);

  for (long i = 0; i < n; i++) {          // چشمک زدن به تعداد درخواستی
    digitalWrite(RED, HIGH);
    delay(ON_MS);
    digitalWrite(RED, LOW);
    delay(OFF_MS);
  }

  Serial.println(F("Finished. Enter a new count."));
  delay(500);
}
