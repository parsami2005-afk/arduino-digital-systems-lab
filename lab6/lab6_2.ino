/*
 * lab6_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مدت زمان روشن بودن هر LED را از کاربر بگیر و هر LED را
 * دقیقاً به همان مدت روشن نگه دار.
 *
 * سیم‌بندی: LED قرمز -> پین 9 ، LED زرد -> پین 10 (هر کدام 220 اهم به GND)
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

/* مدت زمان را به میلی‌ثانیه می‌گیرد (0 تا 10000) */
unsigned long readDuration(const __FlashStringHelper *prompt) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, try again.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= 0 && v <= 10000) return (unsigned long)v;
    Serial.println(F("Enter a duration between 0 and 10000 ms."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_2: LED on-time controlled by serial input"));
}

void loop() {
  unsigned long redMs    = readDuration(F("Red LED on-time in ms (0-10000):"));
  unsigned long yellowMs = readDuration(F("Yellow LED on-time in ms (0-10000):"));

  Serial.print(F("Red on for "));    Serial.print(redMs);    Serial.println(F(" ms"));
  Serial.print(F("Yellow on for ")); Serial.print(yellowMs); Serial.println(F(" ms"));

  digitalWrite(RED, HIGH);               // LED قرمز به مدت درخواستی
  delay(redMs);
  digitalWrite(RED, LOW);

  digitalWrite(YELLOW, HIGH);            // LED زرد به مدت درخواستی
  delay(yellowMs);
  digitalWrite(YELLOW, LOW);

  Serial.println(F("Both LEDs were kept on for the requested times."));
  delay(500);
}
