/*
 * lab14_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر ورودی سریال برابر "1" بود LED روشن و اگر برابر
 * "0" بود خاموش شود.
 *
 * سیم‌بندی: LED -> پین 9 با 220 اهم -> GND
 */
const uint8_t LED = 9;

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
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_7: send 1 to turn ON, 0 to turn OFF"));
}

void loop() {
  String cmd = readLine();

  if (cmd == "1") {
    digitalWrite(LED, HIGH);
    Serial.println(F("LED ON"));
  } else if (cmd == "0") {
    digitalWrite(LED, LOW);
    Serial.println(F("LED OFF"));
  } else if (cmd.length() > 0) {
    Serial.print(F("Unknown command: ["));
    Serial.print(cmd);
    Serial.println(F("]  (use 1 or 0)"));
  }
}
