/*
 * lab13_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با پتانسیومتر و دکمه فشاری، رنگ LED RGB را تغییر بده.
 *
 * عملکرد: دکمه بین شش رنگ از پیش تعریف‌شده می‌چرخد و پتانسیومتر
 * روشنایی (مقدار) رنگ انتخاب‌شده را تنظیم می‌کند.
 *
 * سیم‌بندی: R->3 ، G->5 ، B->6 (220 اهم) ؛ کاتد -> GND
 *           پتانسیومتر: 5V / GND / وسط -> A0
 *           دکمه: D2 -> GND (INPUT_PULLUP)
 */
const uint8_t R = 3, G = 5, B = 6;
const uint8_t POT = A0;
const uint8_t BUTTON = 2;

const uint8_t BASE[][3] = {
  {255, 0, 0}, {0, 255, 0}, {0, 0, 255},
  {255, 255, 0}, {0, 255, 255}, {255, 0, 255}
};
const uint8_t N = 6;
uint8_t selected = 0;

void showScaled(uint8_t idx, uint8_t scale) {
  uint8_t r = (uint16_t)BASE[idx][0] * scale / 255;
  uint8_t g = (uint16_t)BASE[idx][1] * scale / 255;
  uint8_t b = (uint16_t)BASE[idx][2] * scale / 255;
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  analogWrite(R, 0); analogWrite(G, 0); analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_4: button selects color, pot sets brightness"));
}

void loop() {
  static bool lastBtn = false;
  bool nowBtn = (digitalRead(BUTTON) == LOW);

  if (nowBtn && !lastBtn) {                 // لبه فشرده شدن
    selected = (selected + 1) % N;
    Serial.print(F("selected color #")); Serial.println(selected + 1);
    delay(30);                              // debounce
  }
  lastBtn = nowBtn;

  int raw = analogRead(POT);
  uint8_t bright = map(raw, 0, 1023, 0, 255);
  showScaled(selected, bright);

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  brightness=")); Serial.println(bright);
  delay(80);
}
