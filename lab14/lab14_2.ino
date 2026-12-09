/*
 * lab14_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار سنسور دما بیشتر از 30 درجه بود، یک LED
 * روشن شود.
 *
 * سنسور: TMP36 روی A2 ؛ T = (V − 0.5) × 100
 * سیم‌بندی: TMP36: 5V / A2 / GND
 *           LED قرمز -> پین 9 با 220 اهم -> GND
 */
const uint8_t SENSOR = A2;
const uint8_t LED = 9;
const double LIMIT = 30.0;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_2: LED on above 30 C"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double v = raw * 5.0 / 1023.0;
  double t = (v - 0.5) * 100.0;         // تبدیل TMP36

  bool hot = (t > LIMIT);                // شرط مسئله
  digitalWrite(LED, hot ? HIGH : LOW);

  Serial.print(F("T = ")); Serial.print(t, 1);
  Serial.print(F(" C -> LED ")); Serial.println(hot ? F("ON") : F("OFF"));
  delay(300);
}
