/*
 * lab14_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر کاربر دمای زیر 15 درجه وارد کند پیغام "هوا سرد است"
 * و اگر دما بالای 30 باشد پیغام "هوا گرم است" نمایش داده شود.
 *
 * فقط ارتباط سریال لازم است. متن فارسی UTF-8 است.
 */
String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab14_10: temperature advice"));
}

void loop() {
  Serial.println(F("Enter temperature in Celsius:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double t = line.toFloat();

  if (t < 15.0) {
    Serial.println(F("هوا سرد است"));
  } else if (t > 30.0) {
    Serial.println(F("هوا گرم است"));
  } else {
    Serial.println(F("هوا معتدل است"));
  }
}
