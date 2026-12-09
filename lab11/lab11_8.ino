/*
 * lab11_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با چرخاندن پتانسیومتر، رنگ یک LED RGB تغییر کند.
 *
 * روش: پتانسیومتر زاویه رنگ (Hue) را از 0 تا 360 درجه انتخاب می‌کند
 * و تبدیل HSV->RGB سه مقدار PWM تولید می‌کند.
 *
 * سیم‌بندی: LED RGB کاتد مشترک:
 *   R -> پین 3 با 220 اهم
 *   G -> پین 5 با 220 اهم
 *   B -> پین 6 با 220 اهم
 *   کاتد مشترک -> GND
 * پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;
const uint8_t R = 3, G = 5, B = 6;

void hsvToRgb(float h, float s, float v, uint8_t &r, uint8_t &g, uint8_t &b) {
  float c = v * s;
  float hp = h / 60.0;
  float x = c * (1 - fabs(fmod(hp, 2) - 1));
  float m = v - c;
  float rr = 0, gg = 0, bb = 0;

  if      (hp < 1) { rr = c; gg = x; }
  else if (hp < 2) { rr = x; gg = c; }
  else if (hp < 3) { gg = c; bb = x; }
  else if (hp < 4) { gg = x; bb = c; }
  else if (hp < 5) { rr = x; bb = c; }
  else             { rr = c; bb = x; }

  r = (uint8_t)((rr + m) * 255.0 + 0.5);
  g = (uint8_t)((gg + m) * 255.0 + 0.5);
  b = (uint8_t)((bb + m) * 255.0 + 0.5);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  analogWrite(R, 0); analogWrite(G, 0); analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_8: pot -> RGB hue"));
}

void loop() {
  int raw = analogRead(POT);
  float hue = map(raw, 0, 1023, 0, 359);   // 0..359 درجه

  uint8_t r, g, b;
  hsvToRgb(hue, 1.0, 1.0, r, g, b);        // اشباع و روشنایی کامل
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);

  Serial.print(F("hue=")); Serial.print(hue, 0);
  Serial.print(F("  R=")); Serial.print(r);
  Serial.print(F(" G=")); Serial.print(g);
  Serial.print(F(" B=")); Serial.println(b);
  delay(80);
}
