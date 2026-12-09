/*
 * lab4_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED قرمز در هر بار چشمك زدن خود،
 * شمارش شود و اين شمارش در صفحه سريال چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9 -> مقاومت 220 اهم -> GND
 *
 * هر چشمك 400 ms روشن و 400 ms خاموش است؛ با هر بار روشن شدن، شمارنده
 * یک واحد زیاد می‌شود و مقدار آن چاپ می‌گردد.
 */
const uint8_t LED = 9;
const unsigned long HALF_MS = 400;

unsigned long counter = 0;
unsigned long lastToggle = 0;
bool ledOn = false;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_6: red LED blink counter"));
}

void loop() {
  if (millis() - lastToggle < HALF_MS) return;
  lastToggle = millis();
  ledOn = !ledOn;
  digitalWrite(LED, ledOn ? HIGH : LOW);

  if (ledOn) {
    counter++;
    Serial.print(F("blink #")); Serial.println(counter);
  }
}
