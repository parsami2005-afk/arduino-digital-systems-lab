/*
 * lab14_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با یک کلید فشاری رنگ LED RGB را بین قرمز و آبی تغییر
 * بده.
 *
 * سیم‌بندی: کلید بین D2 و GND (INPUT_PULLUP)
 *           R->3 ، G->5 ، B->6 (هر کدام 220 اهم) ، کاتد -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t R = 3, G = 5, B = 6;

bool isRed = true;

void showRed()  { analogWrite(R, 255); analogWrite(G, 0); analogWrite(B, 0); }
void showBlue() { analogWrite(R, 0);   analogWrite(G, 0); analogWrite(B, 255); }

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showRed();
  Serial.begin(9600);
  Serial.println(F("lab14_4: button toggles red / blue"));
}

void loop() {
  static bool last = false;
  bool now = (digitalRead(BUTTON) == LOW);

  if (now && !last) {                    // فقط لبه فشرده شدن
    isRed = !isRed;
    if (isRed) { showRed();  Serial.println(F("color = RED")); }
    else       { showBlue(); Serial.println(F("color = BLUE")); }
    delay(30);                            // debounce
  }
  last = now;
}
