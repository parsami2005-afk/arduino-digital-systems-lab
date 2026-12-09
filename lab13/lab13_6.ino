/*
 * lab13_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از پورت سریال مقدار RGB را دریافت کن و رنگ LED را
 * تنظیم کن.
 *
 * قالب ورودی:  R,G,B   مثلاً  255,0,128
 * سیم‌بندی: R->3 ، G->5 ، B->6 (هر کدام 220 اهم) ، کاتد -> GND
 */
const uint8_t R = 3, G = 5, B = 6;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  analogWrite(R, 0); analogWrite(G, 0); analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_6: send R,G,B (0..255 each)"));
}

void loop() {
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  int r, g, b;
  int n = sscanf(line.c_str(), "%d,%d,%d", &r, &g, &b);
  if (n != 3 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
    Serial.println(F("Invalid format. Use R,G,B with values 0..255."));
    return;
  }

  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);

  Serial.print(F("RGB set to "));
  Serial.print(r); Serial.print(F(", "));
  Serial.print(g); Serial.print(F(", "));
  Serial.println(b);
}
