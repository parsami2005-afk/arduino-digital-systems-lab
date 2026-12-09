/*
 * lab12_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: دو عدد از کاربر بگیر و میانگین آن‌ها را محاسبه کن.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_4: average of two numbers"));
}

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void loop() {
  Serial.println(F("Enter first number:"));
  double a = readLine().toFloat();

  Serial.println(F("Enter second number:"));
  double b = readLine().toFloat();

  double avg = (a + b) / 2.0;           // میانگین حسابی

  Serial.print(F("a = ")); Serial.print(a, 3);
  Serial.print(F("   b = ")); Serial.println(b, 3);
  Serial.print(F("Average = ")); Serial.println(avg, 4);
}
