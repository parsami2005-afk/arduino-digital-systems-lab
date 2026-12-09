/*
 * lab8_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: ولتاژ اورجینال را از سریال بگیر، آن را به مقدار قابل
 * نوشتن برای analogWrite تبدیل کن و LED را با آن روشن کن.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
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

/* ولتاژ 0..5 را به مقدار PWM 0..255 تبدیل می‌کند */
int voltsToPwm(double v) {
  if (v <= 0.0) return 0;
  if (v >= 5.0) return 255;
  return (int)(v * 255.0 / 5.0 + 0.5);   // گرد کردن به نزدیک‌ترین عدد
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_3: voltage -> analogWrite value"));
}

void loop() {
  Serial.println(F("Enter a voltage between 0 and 5.0 V:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  int pwm = voltsToPwm(v);            // تبدیل اصلی مسئله

  analogWrite(LED, pwm);
  Serial.print(F("Voltage = "));  Serial.print(v, 2); Serial.print(F(" V"));
  Serial.print(F("  ->  PWM = ")); Serial.print(pwm);
  Serial.print(F("/255 ("));
  Serial.print((pwm * 100) / 255);
  Serial.println(F("%)"));
}
