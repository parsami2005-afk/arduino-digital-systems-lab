const uint8_t POT = A0;
const uint8_t LED = 9;
const double VMIN = 1.5, VMAX = 3.0;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab10_9: LED on only inside the 1.5-3.0 V window"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  bool inside = (v >= VMIN && v <= VMAX);
  digitalWrite(LED, inside ? HIGH : LOW);

  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F(" V -> "));
  Serial.println(inside ? F("INSIDE window, LED ON") : F("OUTSIDE window, LED OFF"));
  delay(100);
}
