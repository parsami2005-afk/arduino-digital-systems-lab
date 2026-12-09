/*
 * lab7_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while زمان روشن و خاموش بودن LED را به مدت
 * 5 ثانیه مدیریت کن؛ پس از 5 ثانیه وضعیت LED در سریال نمایش داده شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;
const unsigned long PHASE_MS = 5000UL;   // 5 ثانیه

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_8: 5-second phases managed with while"));
}

void loop() {
  /* فاز اول: روشن به مدت 5 ثانیه */
  digitalWrite(RED, HIGH);
  unsigned long t0 = millis();
  Serial.println(F("LED is ON for 5 s..."));
  while (millis() - t0 < PHASE_MS) {
    // حلقه زمان‌بندی؛ می‌توان کارهای دیگر هم انجام داد
  }
  Serial.print(F("After 5 s, LED state = "));
  Serial.println(digitalRead(RED) == HIGH ? F("ON") : F("OFF"));

  /* فاز دوم: خاموش به مدت 5 ثانیه */
  digitalWrite(RED, LOW);
  t0 = millis();
  Serial.println(F("LED is OFF for 5 s..."));
  while (millis() - t0 < PHASE_MS) {
  }
  Serial.print(F("After 5 s, LED state = "));
  Serial.println(digitalRead(RED) == HIGH ? F("ON") : F("OFF"));

  Serial.println(F("Cycle finished; restarting."));
  delay(500);
}
