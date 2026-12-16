const uint8_t LED = 13;
const unsigned long ON_MS  = 500;   // on duration (milliseconds)
const unsigned long OFF_MS = 500;   // off duration (milliseconds)

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_1: simple blink on D13"));
  Serial.print(F("on = "));  Serial.print(ON_MS);
  Serial.print(F(" ms, off = ")); Serial.print(OFF_MS);
  Serial.println(F(" ms"));
}

void loop() {
  digitalWrite(LED, HIGH);          // LED on
  Serial.println(F("LED ON"));
  delay(ON_MS);

  digitalWrite(LED, LOW);           // LED off
  Serial.println(F("LED OFF"));
  delay(OFF_MS);
}
