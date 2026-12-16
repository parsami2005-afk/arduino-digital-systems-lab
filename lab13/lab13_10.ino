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
  bt.begin(9600);                       // HC-05/06 default baud rate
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
