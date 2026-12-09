/*
 * lab13_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که هر 5 ثانیه یک رنگ تصادفی برای LED RGB
 * انتخاب کند.
 *
 * سیم‌بندی: R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);

  /* بذر تصادفی از نویز پین آنالوگ آزاد + زمان */
  randomSeed(analogRead(A5) + micros());

  Serial.begin(9600);
  Serial.println(F("lab13_9: random color every 5 seconds"));
}

void loop() {
  uint8_t r = random(0, 256);          // 0..255
  uint8_t g = random(0, 256);
  uint8_t b = random(0, 256);

  showColor(r, g, b);
  Serial.print(F("random color  R=")); Serial.print(r);
  Serial.print(F(" G=")); Serial.print(g);
  Serial.print(F(" B=")); Serial.println(b);
  delay(5000);                          // هر 5 ثانیه
}
