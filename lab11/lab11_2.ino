/*
 * lab11_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با یک پتانسیومتر و دو LED، یکی را روشن و دیگری را
 * کم‌نور کن.
 *
 * روش: شدت دو LED مکمل یکدیگرند؛ قرمز = مقدار پتانسیومتر و
 * زرد = 255 − همان مقدار. با چرخاندن پتانسیومتر تعادل عوض می‌شود.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           LED قرمز -> 9 ، LED زرد -> 10 ، هر کدام 220 اهم -> GND
 */
const uint8_t POT = A0;
const uint8_t RED = 9;
const uint8_t YELLOW = 10;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  analogWrite(RED, 0);
  analogWrite(YELLOW, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_2: complementary brightness on two LEDs"));
}

void loop() {
  int raw = analogRead(POT);
  int a = map(raw, 0, 1023, 0, 255);

  analogWrite(RED, a);              // یکی روشن‌تر
  analogWrite(YELLOW, 255 - a);     // دیگری کم‌نورتر

  Serial.print(F("RED=")); Serial.print(a);
  Serial.print(F("  YELLOW=")); Serial.println(255 - a);
  delay(100);
}
