/*
 * lab12_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: نام، سن و قد کاربر را بگیر و قد را از متر به سانتی‌متر
 * تبدیل کن.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_2: height conversion m -> cm"));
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
  Serial.println(F("Name:"));
  String name = readLine();

  Serial.println(F("Age (years):"));
  long age = readLine().toInt();

  Serial.println(F("Height in meters (e.g. 1.75):"));
  double h = readLine().toFloat();

  double cm = h * 100.0;                // تبدیل متر به سانتی‌متر

  Serial.println(F("-----------------------------"));
  Serial.print(F("Name: "));  Serial.println(name);
  Serial.print(F("Age: "));   Serial.print(age); Serial.println(F(" years"));
  Serial.print(F("Height: ")); Serial.print(h, 2);
  Serial.print(F(" m = "));   Serial.print(cm, 1);
  Serial.println(F(" cm"));
  Serial.println(F("-----------------------------"));
}
