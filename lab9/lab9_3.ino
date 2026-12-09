/*
 * lab9_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با قانون اهم، از جریان و مقاومت یک مدار ولتاژ اعمال شده
 * به LED را تعیین کن و نتیجه را در سریال چاپ کن.
 *
 * V = I × R   (I بر حسب آمپر، R بر حسب اهم)
 *
 * سیم‌بندی: LED -> پین 9 با مقاومت 220 اهم (اختیاری برای نمایش نتیجه)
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

double readPositive(const __FlashStringHelper *prompt, double maxv) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    double v = s.toFloat();
    if (v > 0.0 && v <= maxv) return v;
    Serial.println(F("Invalid positive value, retry."));
  }
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_3: Ohm's law  V = I * R"));
}

void loop() {
  double iMa = readPositive(F("Current I in mA (0-100):"), 100.0);
  double r   = readPositive(F("Resistance R in ohm (1-100000):"), 100000.0);

  double iA = iMa / 1000.0;            // میلی‌آمپر -> آمپر
  double v  = iA * r;                  // قانون اهم

  Serial.print(F("V = I * R = "));
  Serial.print(iA, 4); Serial.print(F(" A * "));
  Serial.print(r, 0);  Serial.print(F(" ohm = "));
  Serial.print(v, 3);  Serial.println(F(" V"));

  /* نمایش نتیجه روی LED: ولتاژ 0..5 به روشنایی 0..255 */
  int pwm = (v >= 5.0) ? 255 : (int)(v / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);
  Serial.print(F("LED brightness set to PWM "));
  Serial.println(pwm);
}
