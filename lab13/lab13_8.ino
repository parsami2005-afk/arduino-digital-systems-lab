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
  double vBat = vAdc * 2.0;                 // voltage-divider ratio 1:2

  if (vBat < LOW_LIMIT) {
    showColor(255, 0, 0);                   // red: low battery
    Serial.print(F("LOW BATTERY  "));
  } else {
    showColor(0, 255, 0);                   // green: healthy
    Serial.print(F("battery OK   "));
  }
  Serial.print(F("Vbat = ")); Serial.print(vBat, 2);
  Serial.println(F(" V"));
  delay(500);
}
