/*
 * lab14_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر یک کلید دو بار پشت سر هم فشرده شد، یک LED روشن شود.
 *
 * پیاده‌سازی: فاصله بین دو فشار باید کمتر از 600 میلی‌ثانیه باشد.
 * سیم‌بندی: کلید بین D2 و GND (INPUT_PULLUP)
 *           LED -> پین 9 با 220 اهم -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t LED = 9;
const unsigned long WINDOW_MS = 600;

unsigned long lastPress = 0;
bool waitingSecond = false;
bool lastState = false;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_12: double-click within 600 ms turns LED on"));
}

void loop() {
  bool now = (digitalRead(BUTTON) == LOW);

  if (now && !lastState) {                    // لبه فشرده شدن
    unsigned long t = millis();

    if (waitingSecond && (t - lastPress <= WINDOW_MS)) {
      digitalWrite(LED, HIGH);                // دو فشار پشت سر هم
      Serial.println(F("double press -> LED ON"));
      waitingSecond = false;
    } else {
      waitingSecond = true;                   // اولین فشار
      Serial.println(F("first press..."));
    }
    lastPress = t;
    delay(25);                                // debounce
  }
  lastState = now;

  /* اگر پنجره گذشت، انتظار دومین فشار منقضی می‌شود */
  if (waitingSecond && (millis() - lastPress > WINDOW_MS)) {
    waitingSecond = false;
    Serial.println(F("window expired (single press)"));
  }

  /* روشن ماندن LED تا فشار بعدی؛ برای خاموش کردن، یک بار ریست کنید */
}
