const uint8_t LDR = A1;
const uint8_t LED = 9;
const int THRESHOLD = 400;

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab14_3: low-light warning below ADC 400"));
}

void loop() {
  int light = analogRead(LDR);

  if (light < THRESHOLD) {               // warning condition
    digitalWrite(LED, HIGH);
    Serial.print(F("WARNING: low light! ADC = "));
    Serial.println(light);
  } else {
    digitalWrite(LED, LOW);
    Serial.print(F("light OK, ADC = "));
    Serial.println(light);
  }
  delay(300);
}
