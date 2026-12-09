/*
 * lab12_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: دو رشته دریافت کن، آن‌ها را به هم متصل کن و نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_8: concatenate two strings"));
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
  Serial.println(F("Enter first string:"));
  String a = readLine();

  Serial.println(F("Enter second string:"));
  String b = readLine();

  String joined = a + b;                 // اتصال ساده
  String spaced = a + " " + b;           // اتصال با فاصله

  Serial.print(F("Joined (no space): [")); Serial.print(joined); Serial.println(F("]"));
  Serial.print(F("Joined (space)   : [")); Serial.print(spaced); Serial.println(F("]"));
  Serial.print(F("Result length: ")); Serial.print(spaced.length());
  Serial.println(F(" bytes"));
}
