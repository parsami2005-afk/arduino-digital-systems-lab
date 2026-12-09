/*
 * lab6_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک عدد اعشاری از کاربر بگیر و آن را در سریال چاپ کن.
 * (فقط ارتباط سریال لازم است؛ قطعه سخت‌افزاری اضافه نیاز نیست.)
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab6_4: floating point echo"));
  Serial.println(F("Enter a decimal number (e.g. 3.1415):"));
}

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void loop() {
  String line = readLine();
  if (line.length() == 0) {
    Serial.println(F("Timeout, waiting for input again."));
    return;
  }

  char *end = nullptr;
  double v = strtod(line.c_str(), &end);   // تجزیه عدد اعشاری
  if (end == line.c_str() || *end != '\0') {
    Serial.print(F("Not a decimal number: "));
    Serial.println(line);
    return;
  }

  Serial.print(F("You entered: "));
  Serial.println(v, 4);                    // چاپ با 4 رقم اعشار
  Serial.print(F("As text (2 decimals): "));
  Serial.println(v, 2);
  Serial.println(F("Enter another decimal number."));
}
