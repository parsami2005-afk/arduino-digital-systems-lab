/*
 * lab13_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که LED RGB را هر 2 ثانیه یک رنگ جدید نمایش دهد.
 *
 * سیم‌بندی (کاتد مشترک):
 *   R -> پین 3 با 220 اهم
 *   G -> پین 5 با 220 اهم
 *   B -> پین 6 با 220 اهم
 *   کاتد مشترک -> GND
 */
const uint8_t R = 3, G = 5, B = 6;

/* هر سطر: {R, G, B} */
const uint8_t COLORS[][3] = {
  {255,   0,   0},   // قرمز
  {  0, 255,   0},   // سبز
  {  0,   0, 255},   // آبی
  {255, 255,   0},   // زرد
  {  0, 255, 255},   // فیروزه‌ای
  {255,   0, 255},   // ارغوانی
  {255, 255, 255},   // سفید
};
const uint8_t N = sizeof(COLORS) / sizeof(COLORS[0]);

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_1: new RGB color every 2 seconds"));
}

void loop() {
  for (uint8_t i = 0; i < N; i++) {
    showColor(COLORS[i][0], COLORS[i][1], COLORS[i][2]);
    Serial.print(F("color "));
    Serial.print(i + 1);
    Serial.print(F("/"));
    Serial.print(N);
    Serial.print(F("  R="));
    Serial.print(COLORS[i][0]);
    Serial.print(F(" G="));
    Serial.print(COLORS[i][1]);
    Serial.print(F(" B="));
    Serial.println(COLORS[i][2]);
    delay(2000);                         // هر 2 ثانیه
  }
}
