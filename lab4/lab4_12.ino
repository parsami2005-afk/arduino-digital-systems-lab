/*
 * lab4_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه ورودي سريال را براي تغيير وضعيت LED
 * ها بررسي كند. وضعيت هر LED بايد در صفحه سريال چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * دستورها (هر خط یک دستور):
 *   R  → معکوس کردن وضعیت LED قرمز
 *   Y  → معکوس کردن وضعیت LED زرد
 *   B  → معکوس کردن هر دو
 *   1  → روشن کردن هر دو
 *   0  → خاموش کردن هر دو
 *   ?  → فقط چاپ وضعیت
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;

bool redOn = false, yellowOn = false;
String rx;

void printStatus() {
  Serial.print(F("RED=")); Serial.print(redOn ? F("ON") : F("OFF"));
  Serial.print(F("  YELLOW=")); Serial.println(yellowOn ? F("ON") : F("OFF"));
}

void applyOutputs() {
  digitalWrite(RED, redOn ? HIGH : LOW);
  digitalWrite(YELLOW, yellowOn ? HIGH : LOW);
}

void handle(const String &cmd) {
  if (cmd == "R") redOn = !redOn;
  else if (cmd == "Y") yellowOn = !yellowOn;
  else if (cmd == "B") { redOn = !redOn; yellowOn = !yellowOn; }
  else if (cmd == "1") { redOn = true;  yellowOn = true; }
  else if (cmd == "0") { redOn = false; yellowOn = false; }
  else if (cmd != "?") {
    Serial.print(F("unknown: ")); Serial.println(cmd);
    return;
  }
  applyOutputs();
  printStatus();
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab4_12: serial changes LED states"));
  Serial.println(F("R / Y / B toggle, 1 = all on, 0 = all off, ? = status"));
  applyOutputs();
  printStatus();
}

void loop() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) { handle(rx); rx = ""; }
    } else if (rx.length() < 16) {
      rx += c;
    }
  }
}
