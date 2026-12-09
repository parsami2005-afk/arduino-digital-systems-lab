/*
 * lab1_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه يك LED را به پين 9 آردوينو متصل كرده
 * و زمان روشن و خاموش شدن LED را به صورت متغير تغيير دهيد. با استفاده
 * از ورودي سريال، زمان روشن و خاموش بودن LED را از طريق پورت سريال
 * تغيير دهيد.
 *
 * سیم‌بندی:
 *   آند LED -> پین D9
 *   کاتد LED -> مقاومت 220 اهم -> GND
 *
 * قالب دستور سریال:  on,off   (میلی‌ثانیه)
 * مثال: 200,800  → 200 ms روشن، 800 ms خاموش
 * بازه مجاز هر مقدار: 50 تا 10000 میلی‌ثانیه
 */
const uint8_t LED = 9;
const unsigned long MIN_MS = 50, MAX_MS = 10000;

unsigned long onMs = 500, offMs = 500;
unsigned long lastChange = 0;
bool ledOn = false;
String rx;

void applyCommand(const String &cmd) {
  int comma = cmd.indexOf(',');
  if (comma < 0) {
    Serial.println(F("format: on,off  e.g. 200,800"));
    return;
  }
  long a = cmd.substring(0, comma).toInt();
  long b = cmd.substring(comma + 1).toInt();
  if (a < (long)MIN_MS || a > (long)MAX_MS || b < (long)MIN_MS || b > (long)MAX_MS) {
    Serial.print(F("out of range: ")); Serial.print(MIN_MS);
    Serial.print(F("..")); Serial.println(MAX_MS);
    return;
  }
  onMs = (unsigned long)a;
  offMs = (unsigned long)b;
  Serial.print(F("new timing: on=")); Serial.print(onMs);
  Serial.print(F(" ms, off=")); Serial.print(offMs);
  Serial.println(F(" ms"));
}

bool pollCommand(String &out) {           // خواندن غیرمسدودکننده یک خط
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) { out = rx; rx = ""; return true; }
    } else if (rx.length() < 32) {
      rx += c;
    }
  }
  return false;
}

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_2: serial-controlled blink on D9"));
  Serial.println(F("send: on,off  (ms) e.g. 200,800"));
}

void loop() {
  String cmd;
  if (pollCommand(cmd)) applyCommand(cmd);

  unsigned long interval = ledOn ? onMs : offMs;
  if (millis() - lastChange >= interval) {   // زمان‌بندی بدون توقف پردازش
    lastChange = millis();
    ledOn = !ledOn;
    digitalWrite(LED, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? F("LED ON") : F("LED OFF"));
  }
}
