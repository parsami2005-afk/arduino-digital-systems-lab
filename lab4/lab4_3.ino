/*
 * lab4_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از ورودي سريال، وضعيت LED را كنترل كنيد. وقتي
 * عدد ١ وارد شود، LED روشن شود و وقتي عدد ٠ وارد شود، LED خاموش شود.
 *
 * سیم‌بندی:
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * ورودی «1» روشن و «0» خاموش می‌کند؛ هر ورودی دیگری پیام خطا می‌دهد.
 * برای پذیرش ارقام فارسی/عربی هم بررسی می‌شود (١ و ٠).
 */
const uint8_t LED = 9;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

bool isOne(const String &s) {
  return s == "1" || s == "\xD9\xA1";          // 1 یا ١ (U+0661)
}
bool isZero(const String &s) {
  return s == "0" || s == "\xD9\xA0";          // 0 یا ٠ (U+0660)
}

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_3: send 1 = ON, 0 = OFF"));
}

void loop() {
  String cmd = readLine();
  if (cmd.length() == 0) { Serial.println(F("timeout")); return; }

  if (isOne(cmd)) {
    digitalWrite(LED, HIGH);
    Serial.println(F("LED ON"));
  } else if (isZero(cmd)) {
    digitalWrite(LED, LOW);
    Serial.println(F("LED OFF"));
  } else {
    Serial.print(F("invalid input: [")); Serial.print(cmd);
    Serial.println(F("] use 1 or 0"));
  }
}
