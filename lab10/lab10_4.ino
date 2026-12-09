/*
 * lab10_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با پتانسیومتر ولتاژ را بخوان؛ اگر کمتر از 2.5 ولت بود
 * LED خاموش و در غیر این صورت روشن باشد.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED -> پین 9 با مقاومت 220 اهم -> GND
 */
const uint8_t POT = A0;
const uint8_t LED = 9;
const double THRESHOLD = 2.5;      // ولت

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab10_4: LED on when pot voltage >= 2.5 V"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  bool on = (v >= THRESHOLD);        // شرط مسئله
  digitalWrite(LED, on ? HIGH : LOW);

  Serial.print(F("V = ")); Serial.print(v, 3);
  Serial.print(F(" V -> LED ")); Serial.println(on ? F("ON") : F("OFF"));
  delay(100);
}
