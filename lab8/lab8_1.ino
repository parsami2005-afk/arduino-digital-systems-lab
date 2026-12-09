/*
 * lab8_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداری طراحی کن که LED با شدت روشنایی متغیر روشن شود؛
 * شدت روشنایی از ورودی سریال گرفته شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 * نکته: پین 9 روی Uno خروجی PWM دارد (timer1).
 */
const uint8_t LED = 9;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_1: variable LED brightness (0-255)"));
}

void loop() {
  Serial.println(F("Enter brightness 0-255:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long b = line.toInt();
  if (b < 0 || b > 255) { Serial.println(F("Invalid brightness (0..255).")); return; }

  analogWrite(LED, (int)b);            // PWM با مقدار واردشده
  Serial.print(F("Brightness applied: "));
  Serial.print(b);
  Serial.print(F("  (duty = "));
  Serial.print((b * 100) / 255);
  Serial.println(F("%)"));
}
