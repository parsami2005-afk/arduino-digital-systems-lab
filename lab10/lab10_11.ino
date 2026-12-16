const uint8_t POT = A0;
const uint8_t LED = 9;
const int MID = 512;

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab10_11: analog value -> digital 0/1"));
}

void loop() {
  int raw = analogRead(POT);
  uint8_t digitalValue = (raw >= MID) ? 1 : 0;   // main processing

  digitalWrite(LED, digitalValue ? HIGH : LOW);

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  ->  digital = ")); Serial.println(digitalValue);
  delay(150);
}
