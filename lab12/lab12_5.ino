/*
 * lab12_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: سه عدد از کاربر بگیر و بزرگ‌ترین آن‌ها را نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_5: largest of three numbers"));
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
  Serial.println(F("Enter three numbers, one per line:"));
  double a = readLine().toFloat();
  double b = readLine().toFloat();
  double c = readLine().toFloat();

  double maxv = a;                      // مقایسه زنجیره‌ای
  if (b > maxv) maxv = b;
  if (c > maxv) maxv = c;

  Serial.print(F("Numbers: ")); Serial.print(a, 2);
  Serial.print(F(", ")); Serial.print(b, 2);
  Serial.print(F(", ")); Serial.println(c, 2);
  Serial.print(F("Largest = ")); Serial.println(maxv, 2);
}
