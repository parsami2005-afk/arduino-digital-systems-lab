/*
 * lab7_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: حلقه while را طوری تنظیم کن که وقتی دکمه فشرده می‌شود
 * LED روشن و پس از 2 ثانیه خاموش شود.
 *
 * سیم‌بندی: کلید بین پین 2 و GND (INPUT_PULLUP)، LED -> پین 9 (220 اهم)
 */
const uint8_t BUTTON = 2;
const uint8_t LED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_12: press -> LED on for 2 s -> off"));
}

void loop() {
  // 1) انتظار برای فشرده شدن دکمه
  while (digitalRead(BUTTON) == HIGH) {
  }

  // 2) روشن کردن LED
  digitalWrite(LED, HIGH);
  Serial.println(F("Button pressed: LED ON"));

  // 3) نگه داشتن روشن به مدت 2 ثانیه با شرط زمان
  unsigned long t0 = millis();
  while (millis() - t0 < 2000UL) {
  }

  // 4) خاموش کردن
  digitalWrite(LED, LOW);
  Serial.println(F("2 s elapsed: LED OFF"));

  // 5) انتظار رها شدن دکمه تا شروع دور بعد
  while (digitalRead(BUTTON) == LOW) {
  }
  delay(150);
}
