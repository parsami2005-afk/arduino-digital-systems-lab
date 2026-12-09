/*
 * lab11_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار پتانسیومتر بین 2 تا 4 ولت بود، LED چشمک بزند.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED -> پین 9 با مقاومت 220 اهم -> GND
 */
const uint8_t POT = A0;
const uint8_t LED = 9;
const double VMIN = 2.0, VMAX = 4.0;

unsigned long lastToggle = 0;
bool state = false;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab11_11: blink only inside 2..4 V window"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;
  bool inside = (v >= VMIN && v <= VMAX);

  if (inside) {
    if (millis() - lastToggle >= 400) {      // چشمک 400 میلی‌ثانیه‌ای
      lastToggle = millis();
      state = !state;
      digitalWrite(LED, state ? HIGH : LOW);
    }
  } else {
    digitalWrite(LED, LOW);                  // خارج پنجره: خاموش
    state = false;
  }

  Serial.print(F("V=")); Serial.print(v, 2);
  Serial.print(F("  ")); Serial.println(inside ? F("BLINKING") : F("OFF"));
  delay(100);
}
