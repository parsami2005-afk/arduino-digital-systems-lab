/*
 * lab11_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار پتانسیومتر از 512 بیشتر شد LED روشن شود،
 * در غیر این صورت خاموش بماند.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED -> پین 9 با مقاومت 220 اهم -> GND
 */
const uint8_t POT = A0;
const uint8_t LED = 9;
const int THRESHOLD = 512;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab11_3: LED on when ADC > 512"));
}

void loop() {
  int raw = analogRead(POT);
  bool on = (raw > THRESHOLD);       // شرط دقیق مسئله
  digitalWrite(LED, on ? HIGH : LOW);

  Serial.print(F("ADC=")); Serial.print(raw);
  Serial.print(F("  LED=")); Serial.println(on ? F("ON") : F("OFF"));
  delay(80);
}
