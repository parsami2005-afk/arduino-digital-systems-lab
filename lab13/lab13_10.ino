/*
 * lab13_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از بلوتوث و اپلیکیشن موبایل، رنگ LED را
 * تغییر بده.
 *
 * ماژول HC-05/HC-06 در حالت UART:
 *   TX ماژول -> D2 (RX نرم‌افزاری)
 *   RX ماژول -> D3 (TX نرم‌افزاری)
 *   VCC -> 5V ، GND -> GND
 * توجه: RX ماژول 3.3V است؛ برای امنیت از تقسیم‌کننده (1k/2k) استفاده کنید.
 *
 * دستورات (از اپلیکیشن Serial Bluetooth Terminal):
 *   R,G,B    → مثلاً 255,0,128
 *   OFF      → خاموش
 *   RANDOM   → رنگ تصادفی
 *
 * چون D2/D3 برای بلوتوث استفاده شده‌اند، کانال‌های RGB به پین‌های
 * PWM 9، 10 و 11 منتقل شده‌اند.
 */
#include <SoftwareSerial.h>

SoftwareSerial bt(2, 3);        // RX, TX
const uint8_t R = 9, G = 10, B = 11;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  bt.begin(9600);                       // نرخ پیش‌فرض HC-05/06
  randomSeed(analogRead(A5) + micros());
  Serial.println(F("lab13_10: Bluetooth RGB control"));
  Serial.println(F("commands: R,G,B | OFF | RANDOM"));
  bt.println(F("RGB ready. Send R,G,B | OFF | RANDOM"));
}

void loop() {
  if (!bt.available()) return;

  String cmd = bt.readStringUntil('\n');
  cmd.trim();
  cmd.toUpperCase();
  Serial.print(F("BT cmd: ")); Serial.println(cmd);

  if (cmd == "OFF") {
    showColor(0, 0, 0);
    bt.println(F("OFF"));
    return;
  }
  if (cmd == "RANDOM") {
    uint8_t r = random(0, 256), g = random(0, 256), b = random(0, 256);
    showColor(r, g, b);
    bt.print(F("RANDOM ")); bt.print(r); bt.print(','); bt.print(g);
    bt.print(','); bt.println(b);
    return;
  }

  int r, g, b;
  if (sscanf(cmd.c_str(), "%d,%d,%d", &r, &g, &b) == 3 &&
      r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255) {
    showColor(r, g, b);
    bt.print(F("OK ")); bt.print(r); bt.print(','); bt.print(g);
    bt.print(','); bt.println(b);
  } else {
    bt.println(F("ERR: use R,G,B | OFF | RANDOM"));
  }
}
