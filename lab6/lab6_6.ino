/*
 * lab6_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک ورودی بگیر؛ اگر عدد بزرگ‌تر از 10 بود LED قرمز و
 * در غیر این صورت LED زرد روشن شود.
 *
 * سیم‌بندی: LED قرمز -> 9 ، LED زرد -> 10 (220 اهم به GND)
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
  Serial.println(F("lab6_6: >10 -> red LED, otherwise -> yellow LED"));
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

  if (v > 10) {                       // شرط اصلی مسئله
    digitalWrite(YELLOW, LOW);
    digitalWrite(RED, HIGH);
    Serial.print(v); Serial.println(F(" > 10  ->  RED LED ON"));
  } else {
    digitalWrite(RED, LOW);
    digitalWrite(YELLOW, HIGH);
    Serial.print(v); Serial.println(F(" <= 10 ->  YELLOW LED ON"));
  }
}
