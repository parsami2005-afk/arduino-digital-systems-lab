/*
 * lab6_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: داده‌های ورودی را از کاربر بگیر و برای محاسبات استفاده کن
 * (مثلاً میانگین زمان‌های روشن بودن LEDها).
 *
 * این برنامه n زمان روشن بودن را می‌گیرد، میانگین آن‌ها را حساب می‌کند
 * و LED قرمز را با همان میانگین چشمک می‌زند.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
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

long readLongInRange(const __FlashStringHelper *prompt, long lo, long hi) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= lo && v <= hi) return v;
    Serial.print(F("Value must be in [")); Serial.print(lo);
    Serial.print(F(", ")); Serial.print(hi); Serial.println(F("]."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_8: average on-time of several LED pulses"));
}

void loop() {
  long n = readLongInRange(F("How many on-times do you want to enter? (1-20)"), 1, 20);

  long sum = 0;
  Serial.println(F("Enter each on-time in ms (0-5000):"));
  for (long i = 0; i < n; i++) {
    Serial.print(F("#")); Serial.print(i + 1); Serial.println(F(":"));
    long v = readLongInRange(F("on-time ms:"), 0, 5000);
    sum += v;
    Serial.print(F("  stored ")); Serial.print(v);
    Serial.print(F(" ms, running average = "));
    Serial.println((double)sum / (i + 1), 1);
  }

  unsigned long avg = (unsigned long)(sum / n);   // میانگین (محاسبه اصلی)
  Serial.print(F("Average on-time = "));
  Serial.print(avg);
  Serial.println(F(" ms  -> blinking red LED 5 times with it"));

  for (int i = 0; i < 5; i++) {
    digitalWrite(RED, HIGH);
    delay(avg);
    digitalWrite(RED, LOW);
    delay(avg / 2 + 50);
  }

  Serial.println(F("Done. Enter a new data set."));
  delay(500);
}
