/*
 * lab7_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while، LED را به تعداد مشخصی روشن و خاموش کن؛
 * تعداد دفعات از ورودی سریال گرفته شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (مقاومت 220 اهم) -> GND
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

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_1: while-loop blink counter"));
}

void loop() {
  Serial.println(F("How many blinks? (1-50)"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long n = line.toInt();
  if (n < 1 || n > 50) { Serial.println(F("Invalid count (1..50).")); return; }

  Serial.print(F("Blinking ")); Serial.print(n); Serial.println(F(" times"));
  long i = 0;
  while (i < n) {                      // حلقه while اصلی مسئله
    digitalWrite(RED, HIGH);
    delay(300);
    digitalWrite(RED, LOW);
    delay(300);
    i++;
  }
  Serial.println(F("Done."));
}
