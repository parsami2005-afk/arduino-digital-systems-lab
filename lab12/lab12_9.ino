/*
 * lab12_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: نام، سن و معدل دانشجو را بگیر و اگر معدل بیشتر از 17
 * بود پیام "عالي" را نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 * متن فارسی UTF-8 ارسال می‌شود؛ Serial Monitor باید UTF-8 باشد.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_9: student record"));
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
  Serial.println(F("Student name:"));
  String name = readLine();

  Serial.println(F("Age:"));
  long age = readLine().toInt();

  Serial.println(F("GPA (0..20):"));
  double gpa = readLine().toFloat();

  if (gpa < 0.0 || gpa > 20.0) {
    Serial.println(F("Invalid GPA."));
    return;
  }

  Serial.println(F("-----------------------------"));
  Serial.print(F("Name: ")); Serial.println(name);
  Serial.print(F("Age: "));  Serial.println(age);
  Serial.print(F("GPA: "));  Serial.println(gpa, 2);

  if (gpa > 17.0) {                      // شرط مسئله
    Serial.println(F("عالي"));
  } else {
    Serial.println(F("معدل کمتر از 17 است"));
  }
  Serial.println(F("-----------------------------"));
}
