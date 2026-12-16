const uint8_t SOUND = A1;
const uint8_t R = 3, G = 5, B = 6;

const uint8_t COLORS[][3] = {
  {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {255, 0, 255}
};
const uint8_t N = 5;
uint8_t idx = 0;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(255, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_11: clap to change RGB color"));
  Serial.println(F("adjust threshold in code for your sensor"));
}

void loop() {
  static unsigned long lastClap = 0;
  static bool armed = true;

  int level = analogRead(SOUND);
  const int THRESHOLD = 550;
  const int QUIET = 300;

  if (armed && level > THRESHOLD && millis() - lastClap > 400) {
    idx = (idx + 1) % N;
    showColor(COLORS[idx][0], COLORS[idx][1], COLORS[idx][2]);
    lastClap = millis();
    armed = false;                        // wait for sound to decay
    Serial.print(F("CLAP detected (level "));
    Serial.print(level);
    Serial.print(F(") -> color #"));
    Serial.println(idx + 1);
  }
  if (!armed && level < QUIET) armed = true;   // ready for next clap

  delay(5);
}
