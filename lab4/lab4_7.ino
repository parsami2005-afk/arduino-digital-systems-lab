/*
 * lab4_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از ورودي كاربر، LED را براي مدت زمان معين روشن
 * كنيد. مدت زمان روشن ماندن LED بايد از ورودي سريال خوانده شود.
 *
 * سیم‌بندی:
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * ورودی: یک عدد بر حسب میلی‌ثانیه (بازه 50 تا 20000).
 * LED دقیقاً همان مدت روشن می‌ماند و سپس خاموش می‌شود.
 */
const uint8_t LED = 9;
const unsigned long MIN_MS = 50, MAX_MS = 20000;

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
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_7: enter LED on-time in ms (50..20000)"));
}

void loop() {
  Serial.println(F("on-time (ms):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("timeout")); return; }

  long v = line.toInt();
  if (v < (long)MIN_MS || v > (long)MAX_MS) {
    Serial.print(F("out of range ")); Serial.print(MIN_MS);
    Serial.print(F("..")); Serial.println(MAX_MS);
    return;
  }

  unsigned long onMs = (unsigned long)v;
  Serial.print(F("LED ON for ")); Serial.print(onMs);
  Serial.println(F(" ms"));
  digitalWrite(LED, HIGH);
  delay(onMs);
  digitalWrite(LED, LOW);
  Serial.println(F("LED OFF"));
}
