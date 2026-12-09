/*
 * lab8_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: LED قرمز با شدت متغیر روشن شود؛ شدت LED قرمز و زرد را
 * از سریال بگیر و اعمال کن.
 *
 * سیم‌بندی: قرمز -> پین 9 (PWM) ، زرد -> پین 10 (PWM) ، هر کدام 220 اهم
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

int readBrightness(const __FlashStringHelper *prompt) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    long v = s.toInt();
    if (v >= 0 && v <= 255) return (int)v;
    Serial.println(F("Value must be 0..255."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  analogWrite(RED, 0);
  analogWrite(YELLOW, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_7: independent brightness for red and yellow"));
}

void loop() {
  int r = readBrightness(F("Red brightness (0-255):"));
  int y = readBrightness(F("Yellow brightness (0-255):"));

  analogWrite(RED, r);                 // هر LED مقدار مستقل خودش
  analogWrite(YELLOW, y);

  Serial.print(F("RED = "));    Serial.print(r);
  Serial.print(F("  YELLOW = ")); Serial.println(y);
}
