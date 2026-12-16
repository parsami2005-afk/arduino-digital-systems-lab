const uint8_t SENSOR = A2;
const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_7: temperature -> RGB color"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double volts = raw * 5.0 / 1023.0;
  double tempC = (volts - 0.5) * 100.0;    // TMP36 conversion

  if (tempC < 20.0)       showColor(0, 0, 255);       // blue: cold
  else if (tempC < 25.0)  showColor(0, 200, 255);     // turquoise
  else if (tempC < 30.0)  showColor(0, 255, 0);       // green: moderate
  else if (tempC < 35.0)  showColor(255, 120, 0);     // orange
  else                    showColor(255, 0, 0);       // red: hot

  Serial.print(F("TMP36 ADC=")); Serial.print(raw);
  Serial.print(F("  V=")); Serial.print(volts, 3);
  Serial.print(F("  T=")); Serial.print(tempC, 1);
  Serial.println(F(" C"));
  delay(500);
}
