const uint8_t SENSOR = A2;
const uint8_t RED = 9;
const uint8_t GREEN = 10;
const double LIMIT_C = 30.0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(GREEN, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_9: LM35 on A2, red LED above 30 C"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double volts = raw * 5.0 / 1023.0;
  double tempC = volts * 100.0;          // LM35 conversion
  bool hot = (tempC > LIMIT_C);

  digitalWrite(RED,   hot ? HIGH : LOW);
  digitalWrite(GREEN, hot ? LOW  : HIGH);

  Serial.print(F("LM35 ADC=")); Serial.print(raw);
  Serial.print(F("  V="));      Serial.print(volts, 3);
  Serial.print(F("  T="));      Serial.print(tempC, 1);
  Serial.print(F(" C -> "));
  Serial.println(hot ? F("RED LED (hot)") : F("GREEN LED (normal)"));
  delay(300);
}
