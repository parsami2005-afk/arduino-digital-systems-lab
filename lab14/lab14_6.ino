/*
 * lab14_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار یک متغیر بیشتر از 50 باشد LED روشن و اگر
 * کمتر از 20 باشد LED خاموش شود.
 *
 * مقدار متغیر از سریال گرفته می‌شود؛ بین ۲۰ و ۵۰ وضعیت قبلی حفظ
 * می‌شود (هیسترزیس).
 *
 * سیم‌بندی: LED -> پین 9 با 220 اهم -> GND
 */
const uint8_t LED = 9;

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
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_6: >50 ON, <20 OFF, in between keep state"));
}

void loop() {
  Serial.println(F("Enter a value (0-100):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  int v = line.toInt();

  if (v > 50) {
    digitalWrite(LED, HIGH);
    Serial.print(v); Serial.println(F(" > 50 -> LED ON"));
  } else if (v < 20) {
    digitalWrite(LED, LOW);
    Serial.print(v); Serial.println(F(" < 20 -> LED OFF"));
  } else {
    Serial.print(v); Serial.print(F(" is between -> LED stays "));
    Serial.println(digitalRead(LED) ? F("ON") : F("OFF"));
  }
}
