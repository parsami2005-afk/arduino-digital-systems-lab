/*
 * lab6_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: عددی بگیر؛ زوج بود LED قرمز و فرد بود LED زرد روشن شود.
 *
 * سیم‌بندی: قرمز -> 9 ، زرد -> 10 (220 اهم به GND)
 */
const uint8_t RED    = 9;
const uint8_t YELLOW = 10;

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
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_10: even -> red, odd -> yellow"));
}

void loop() {
  Serial.println(F("Enter an integer:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Invalid integer."));
    return;
  }

  bool even = (v % 2 == 0);          // بررسی زوج بودن
  digitalWrite(RED,    even ? HIGH : LOW);
  digitalWrite(YELLOW, even ? LOW  : HIGH);

  Serial.print(v);
  Serial.println(even ? F(" is EVEN -> RED LED ON")
                      : F(" is ODD  -> YELLOW LED ON"));
}
