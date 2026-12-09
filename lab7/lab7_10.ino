/*
 * lab7_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while مدت زمان روشن بودن LED را از سریال بگیر
 * و از آن برای تنظیم زمان روشن بودن استفاده کن.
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

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_10: on-time from serial applied in a while loop"));
}

void loop() {
  Serial.println(F("Enter on-time in ms (50-5000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long onMs = line.toInt();
  if (onMs < 50 || onMs > 5000) { Serial.println(F("Invalid on-time.")); return; }

  int cycle = 0;
  while (cycle < 10) {                  // 10 دوره با زمان داده‌شده
    digitalWrite(RED, HIGH);
    delay((unsigned long)onMs);
    digitalWrite(RED, LOW);
    delay(300);
    cycle++;
    Serial.print(F("cycle "));
    Serial.print(cycle);
    Serial.print(F("/10, on = "));
    Serial.print(onMs);
    Serial.println(F(" ms"));
  }
  Serial.println(F("Ten cycles completed with the requested on-time."));
}
