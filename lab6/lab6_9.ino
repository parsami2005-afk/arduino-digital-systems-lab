/*
 * lab6_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک عدد صحیح بگیر و با استفاده از آن LED را برای مدت
 * زمان مشخص روشن و سپس خاموش کن.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;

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
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_9: integer -> LED on duration"));
}

void loop() {
  Serial.println(F("Enter an integer duration in milliseconds (50-10000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0' || v < 50 || v > 10000) {
    Serial.println(F("Invalid duration (allowed 50..10000 ms)."));
    return;
  }

  Serial.print(F("LED ON for ")); Serial.print(v); Serial.println(F(" ms"));
  digitalWrite(RED, HIGH);
  delay((unsigned long)v);          // مدت روشن بودن از ورودی
  digitalWrite(RED, LOW);
  Serial.println(F("LED OFF. Enter another integer."));
}
