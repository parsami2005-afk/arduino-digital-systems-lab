/*
 * lab1_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED با سرعت متغير (از 500 ميلي‌ثانيه
 * تا 3 ثانيه) چشمك بزند. براي تغيير سرعت چشمك زدن، از ورودي سريال
 * استفاده كنيد تا زمان تأخير را وارد كنيد.
 *
 * سیم‌بندی:
 *   آند LED -> D9 ، کاتد -> مقاومت 220 اهم -> GND
 *
 * ورودی سریال: یک عدد بر حسب میلی‌ثانیه (نیم‌دوره چشمک).
 * مقادیر خارج از بازه ۵۰۰ تا ۳۰۰۰ به نزدیک‌ترین مرز محدود می‌شوند.
 */
const uint8_t LED = 9;
const unsigned long MIN_MS = 500, MAX_MS = 3000;

unsigned long interval = 500;
unsigned long lastToggle = 0;
bool ledOn = false;
String rx;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_11: variable blink rate, send 500..3000 ms"));
}

void loop() {
  while (Serial.available()) {              // خواندن بدون توقف چشمک
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) {
        long v = rx.toInt();
        if (v < (long)MIN_MS) v = (long)MIN_MS;
        if (v > (long)MAX_MS) v = (long)MAX_MS;
        interval = (unsigned long)v;
        Serial.print(F("new interval = ")); Serial.print(interval);
        Serial.println(F(" ms"));
        rx = "";
      }
    } else if (rx.length() < 16) {
      rx += c;
    }
  }

  if (millis() - lastToggle >= interval) {
    lastToggle = millis();
    ledOn = !ledOn;
    digitalWrite(LED, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? F("LED ON") : F("LED OFF"));
  }
}
