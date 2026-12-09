/*
 * lab13_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از سنسور فاصله، رنگ LED را بر اساس فاصله
 * جسم تغییر بده.
 *
 * سنسور: HC-SR04 (اولتراسونیک)
 *   VCC->5V ، GND->GND ، Trig->D7 ، Echo->D8
 *   فاصله (cm) = مدت پالس بازگشت (µs) ÷ 58
 *
 * سیم‌بندی RGB: R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t TRIG = 7;
const uint8_t ECHO = 8;
const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

double readDistanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  unsigned long dur = pulseIn(ECHO, HIGH, 30000UL);  // حداکثر 30 ms
  if (dur == 0) return -1.0;                          // بدون اکو
  return dur / 58.0;
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_12: distance -> RGB color"));
}

void loop() {
  double d = readDistanceCm();

  if (d < 0)            showColor(0, 0, 0);        // خطا/بدون جسم
  else if (d < 20.0)    showColor(255, 0, 0);      // نزدیک: قرمز
  else if (d < 50.0)    showColor(255, 255, 0);    // میانی: زرد
  else if (d < 100.0)   showColor(0, 255, 0);      // دور: سبز
  else                  showColor(0, 0, 255);      // خیلی دور: آبی

  Serial.print(F("distance = "));
  if (d < 0) Serial.println(F("no echo"));
  else { Serial.print(d, 1); Serial.println(F(" cm")); }
  delay(200);
}
