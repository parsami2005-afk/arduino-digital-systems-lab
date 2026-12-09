/*
 * lab14_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر دکمه‌ای فشرده شد LED روشن شود و اگر دکمه بیش از
 * 3 ثانیه نگه داشته شد LED خاموش شود.
 *
 * سیم‌بندی: کلید بین D2 و GND (INPUT_PULLUP)
 *           LED -> پین 9 با 220 اهم -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t LED = 9;
const unsigned long HOLD_MS = 3000UL;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_8: press = ON, hold >3 s = OFF"));
}

void loop() {
  /* انتظار برای فشرده شدن */
  while (digitalRead(BUTTON) == HIGH) {
  }
  delay(20);                                  // debounce

  digitalWrite(LED, HIGH);                    // روشن با فشار
  Serial.println(F("Pressed -> LED ON"));

  unsigned long pressStart = millis();
  bool turnedOff = false;

  /* هنگام نگه داشتن، مدت فشار را می‌سنجیم */
  while (digitalRead(BUTTON) == LOW) {
    if (!turnedOff && millis() - pressStart >= HOLD_MS) {
      digitalWrite(LED, LOW);
      turnedOff = true;
      Serial.println(F("Held > 3 s -> LED OFF"));
    }
  }

  if (!turnedOff) {
    Serial.println(F("Released before 3 s -> LED stays ON"));
  }
  delay(200);                                 // جلوگیری از تشخیص تکراری
}
