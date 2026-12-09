/*
 * lab4_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه براي هر LED، مدت زمان روشن و خاموش
 * بودن آن را از ورودي سريال دريافت كنيد و در صفحه سريال چاپ كنيد.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * ورودی: چهار عدد با کاما به ترتیب
 *        redOn,redOff,yellowOn,yellowOff   (میلی‌ثانیه)
 * مثال: 300,700,500,500
 * برنامه مقادیر را چاپ و سپس هر LED را با زمان‌های خودش چند بار
 * چشمک می‌زند.
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;
const uint8_t CYCLES = 3;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

bool parseFour(const String &s, long v[4]) {
  int start = 0;
  for (uint8_t i = 0; i < 4; i++) {
    int comma = s.indexOf(',', start);
    if (i < 3 && comma < 0) return false;
    String part = (i < 3) ? s.substring(start, comma) : s.substring(start);
    part.trim();
    if (part.length() == 0) return false;
    v[i] = part.toInt();
    if (v[i] < 50 || v[i] > 10000) return false;
    start = comma + 1;
  }
  return true;
}

void runLed(uint8_t pin, long onMs, long offMs, const __FlashStringHelper *name) {
  for (uint8_t i = 1; i <= CYCLES; i++) {
    digitalWrite(pin, HIGH);
    Serial.print(name); Serial.print(F(" ON  ")); Serial.print(onMs);
    Serial.println(F(" ms"));
    delay((unsigned long)onMs);

    digitalWrite(pin, LOW);
    Serial.print(name); Serial.print(F(" OFF ")); Serial.print(offMs);
    Serial.println(F(" ms"));
    delay((unsigned long)offMs);
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_9: send redOn,redOff,yellowOn,yellowOff (ms)"));
}

void loop() {
  Serial.println(F("timings (e.g. 300,700,500,500):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("timeout")); return; }

  long v[4];
  if (!parseFour(line, v)) {
    Serial.println(F("invalid: need 4 values 50..10000 separated by commas"));
    return;
  }

  Serial.println(F("received timings:"));
  Serial.print(F("  RED    on="));  Serial.print(v[0]);
  Serial.print(F(" ms  off="));     Serial.print(v[1]); Serial.println(F(" ms"));
  Serial.print(F("  YELLOW on="));  Serial.print(v[2]);
  Serial.print(F(" ms  off="));     Serial.print(v[3]); Serial.println(F(" ms"));

  runLed(RED,    v[0], v[1], F("RED"));
  runLed(YELLOW, v[2], v[3], F("YELLOW"));
  Serial.println(F("sequence done"));
}
