const uint8_t SENSOR = A2;
const uint8_t LED = 9;
const double LIMIT = 30.0;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_2: LED on above 30 C"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double v = raw * 5.0 / 1023.0;
  double t = (v - 0.5) * 100.0;         // TMP36 conversion

  bool hot = (t > LIMIT);                // condition
  digitalWrite(LED, hot ? HIGH : LOW);

  Serial.print(F("T = ")); Serial.print(t, 1);
  Serial.print(F(" C -> LED ")); Serial.println(hot ? F("ON") : F("OFF"));
  delay(300);
}
