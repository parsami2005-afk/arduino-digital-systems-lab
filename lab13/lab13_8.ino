/*
 * lab13_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای بنویس که اگر ولتاژ باتری کمتر از 3.5 ولت شد،
 * LED RGB قرمز شود.
 *
 * اندازه‌گیری باتری با تقسیم‌کننده مقاومتی (دو مقاومت 10k):
 *   Vbat --10k-- A4 --10k-- GND
 *   ولتاژ A4 = Vbat / 2  →  Vbat = 2 × V_A4
 * (برای باتری تا 10 ولت ایمن است)
 *
 * سیم‌بندی: R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t VBAT_PIN = A4;
const uint8_t R = 3, G = 5, B = 6;
const double LOW_LIMIT = 3.5;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_8: battery monitor (<3.5 V -> red)"));
}

void loop() {
  int raw = analogRead(VBAT_PIN);
  double vAdc = raw * 5.0 / 1023.0;
  double vBat = vAdc * 2.0;                 // نسبت تقسیم 1:2

  if (vBat < LOW_LIMIT) {
    showColor(255, 0, 0);                   // قرمز: باتری کم
    Serial.print(F("LOW BATTERY  "));
  } else {
    showColor(0, 255, 0);                   // سبز: سالم
    Serial.print(F("battery OK   "));
  }
  Serial.print(F("Vbat = ")); Serial.print(vBat, 2);
  Serial.println(F(" V"));
  delay(500);
}
