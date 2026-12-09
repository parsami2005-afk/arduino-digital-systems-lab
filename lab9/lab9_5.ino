/*
 * lab9_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: ولتاژ ورودی به پتانسیومتر را از سریال بگیر و با آن شدت
 * روشنایی LED را تنظیم کن.
 *
 * در این پیاده‌سازی، مقداری که کاربر تایپ می‌کند نقش ولتاژ وسط
 * پتانسیومتر را بازی می‌کند. خود پتانسیومتر می‌تواند در مدار بماند
 * ولی برنامه از مقدار سریال استفاده می‌کند.
 *
 * سیم‌بندی: LED -> پین 9 (PWM) با مقاومت 220 اهم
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
  Serial.println(F("lab9_5: enter the pot voltage (0..5 V) via serial"));
}

void loop() {
  Serial.println(F("Pot voltage (V):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  if (v < 0.0 || v > 5.0) { Serial.println(F("Range 0..5 V.")); return; }

  int raw = (int)(v / 5.0 * 1023.0 + 0.5);  // معادل ADC
  int pwm = raw / 4;
  analogWrite(LED, pwm);

  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F("  ADC~")); Serial.print(raw);
  Serial.print(F("  PWM = ")); Serial.println(pwm);
}
