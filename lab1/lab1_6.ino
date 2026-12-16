const uint8_t LED = 9;
const unsigned long ON_MS  = 2000;   // 2 s on
const unsigned long OFF_MS = 1000;   // 1 s off between repeats

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_6: LED on for 2 s with 220 ohm series resistor"));
}

void loop() {
  digitalWrite(LED, HIGH);
  Serial.println(F("LED ON  (2 s)"));
  delay(ON_MS);

  digitalWrite(LED, LOW);
  Serial.println(F("LED OFF"));
  delay(OFF_MS);
}
