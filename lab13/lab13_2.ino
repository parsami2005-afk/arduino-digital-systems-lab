/*
 * lab13_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از پتانسیومتر برای تنظیم مقدار یک رنگ در LED RGB
 * استفاده کن.
 *
 * اینجا کانال قرمز با پتانسیومتر کنترل می‌شود و سبز/آبی خاموش‌اند.
 * سیم‌بندی: R->3 ، G->5 ، B->6 (هر کدام 220 اهم) ؛ کاتد -> GND
 *           پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t R = 3, G = 5, B = 6;
const uint8_t POT = A0;
const uint8_t CHANNEL = R;        // رنگ قابل تنظیم

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  analogWrite(G, 0);
  analogWrite(B, 0);
  analogWrite(R, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_2: pot controls the red channel"));
}

void loop() {
  int raw = analogRead(POT);
  int value = map(raw, 0, 1023, 0, 255);

  analogWrite(CHANNEL, value);       // فقط یک کانال
  Serial.print(F("raw=")); Serial.print(raw);
  Serial.print(F("  red=")); Serial.println(value);
  delay(80);
}
