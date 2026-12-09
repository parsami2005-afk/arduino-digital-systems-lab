/*
 * lab8_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با analogWrite، LED را برای مدت مشخص با شدت متغیر روشن
 * کن و پس از آن وضعیت آن را تغییر بده.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const uint8_t LEVELS[] = {85, 170, 255};   // 33% ، 66% ، 100%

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
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_12: timed variable brightness, then state change"));
}

void loop() {
  Serial.println(F("Duration for each brightness in ms (200-3000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long dur = line.toInt();
  if (dur < 200 || dur > 3000) { Serial.println(F("Invalid duration.")); return; }

  for (uint8_t i = 0; i < 3; i++) {
    analogWrite(LED, LEVELS[i]);
    Serial.print(F("ON at PWM ")); Serial.print(LEVELS[i]);
    Serial.print(F(" for ")); Serial.print(dur); Serial.println(F(" ms"));
    delay((unsigned long)dur);

    analogWrite(LED, 0);               // تغییر وضعیت: خاموش
    Serial.println(F("state changed: OFF"));
    delay(300);
  }

  analogWrite(LED, 60);                // وضعیت پایانی: نور کم
  Serial.println(F("final state: dim (PWM 60)"));
  delay(1500);
}
