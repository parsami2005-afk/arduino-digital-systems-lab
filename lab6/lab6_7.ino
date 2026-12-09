/*
 * lab6_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: تعداد دفعات چشمک زدن LED قرمز و LED زرد را بگیر و
 * بر اساس ورودی‌ها هر LED را کنترل کن.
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

long readCount(const __FlashStringHelper *prompt) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= 0 && v <= 50) return v;
    Serial.println(F("Enter an integer between 0 and 50."));
  }
}

void blink(uint8_t pin, long times) {
  for (long i = 0; i < times; i++) {
    digitalWrite(pin, HIGH);
    delay(250);
    digitalWrite(pin, LOW);
    delay(250);
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_7: independent red/yellow blink counts"));
}

void loop() {
  long redCount    = readCount(F("Red LED blink count (0-50):"));
  long yellowCount = readCount(F("Yellow LED blink count (0-50):"));

  Serial.print(F("Red blinks: "));    Serial.println(redCount);
  Serial.print(F("Yellow blinks: ")); Serial.println(yellowCount);

  blink(RED, redCount);          // ابتدا قرمز
  delay(300);
  blink(YELLOW, yellowCount);    // سپس زرد

  Serial.println(F("Sequence complete."));
  delay(500);
}
