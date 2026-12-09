/*
 * lab6_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک رشته از حروف و اعداد بگیر و آن را در سریال چاپ کن.
 * (فقط ارتباط سریال لازم است.)
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab6_5: string echo"));
  Serial.println(F("Type any text (letters and digits) and press Enter:"));
}

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");  // 2 دقیقه مهلت
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void loop() {
  String text = readLine();
  if (text.length() == 0) {
    Serial.println(F("No input received (timeout)."));
    return;
  }

  Serial.print(F("Received string: ["));
  Serial.print(text);
  Serial.println(F("]"));
  Serial.print(F("Length: "));
  Serial.print(text.length());
  Serial.println(F(" bytes"));
  Serial.println(F("Enter another string."));
}
