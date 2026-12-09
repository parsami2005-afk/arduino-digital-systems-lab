/*
 * lab4_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED قرمز و LED زرد به طور مجزا با
 * استفاده از آردوينو روشن و خاموش شوند. وضعيت هر LED بايد در صفحه سريال
 * چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * دستورهای سریال (هر دستور با Enter):
 *   R1 / R0 : روشن / خاموش کردن LED قرمز
 *   Y1 / Y0 : روشن / خاموش کردن LED زرد
 *   S       : چاپ وضعیت فعلی هر دو LED
 * پس از هر دستور، وضعیت هر دو LED چاپ می‌شود.
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;

bool redOn = false, yellowOn = false;
String rx;

void printStatus() {
  Serial.print(F("RED=")); Serial.print(redOn ? F("ON") : F("OFF"));
  Serial.print(F("   YELLOW=")); Serial.println(yellowOn ? F("ON") : F("OFF"));
}

void apply() {
  digitalWrite(RED, redOn ? HIGH : LOW);
  digitalWrite(YELLOW, yellowOn ? HIGH : LOW);
  printStatus();
}

void handle(const String &cmd) {
  if (cmd == "R1") redOn = true;
  else if (cmd == "R0") redOn = false;
  else if (cmd == "Y1") yellowOn = true;
  else if (cmd == "Y0") yellowOn = false;
  else if (cmd != "S") {
    Serial.print(F("unknown command: ")); Serial.println(cmd);
    return;
  }
  apply();
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab4_1: independent red/yellow LEDs"));
  Serial.println(F("commands: R1 R0 Y1 Y0 S"));
  apply();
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
