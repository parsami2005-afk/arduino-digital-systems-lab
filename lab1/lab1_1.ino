/*
 * lab1_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك مدار ساده طراحي كنيد كه يك LED را به پين 13 آردوينو
 * متصل كرده و با استفاده از كد آردوينو آن را روشن و خاموش كنيد.
 * زمان روشن و خاموش شدن LED را به دلخواه خود تنظيم كنيد.
 *
 * سیم‌بندی:
 *   آند LED -> پین D13
 *   کاتد LED -> مقاومت 220 اهم -> GND
 *
 * زمان‌ها در دو ثابت ON_MS و OFF_MS قابل تغییرند.
 */
const uint8_t LED = 13;
const unsigned long ON_MS  = 500;   // مدت روشن بودن (میلی‌ثانیه)
const unsigned long OFF_MS = 500;   // مدت خاموش بودن (میلی‌ثانیه)

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_1: simple blink on D13"));
  Serial.print(F("on = "));  Serial.print(ON_MS);
  Serial.print(F(" ms, off = ")); Serial.print(OFF_MS);
  Serial.println(F(" ms"));
}

void loop() {
  digitalWrite(LED, HIGH);          // LED روشن
  Serial.println(F("LED ON"));
  delay(ON_MS);

  digitalWrite(LED, LOW);           // LED خاموش
  Serial.println(F("LED OFF"));
  delay(OFF_MS);
}
