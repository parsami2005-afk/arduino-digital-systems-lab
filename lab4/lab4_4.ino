const uint8_t LED = 9;
const unsigned long ON_MS  = 1000;
const unsigned long OFF_MS = 1000;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_4: LED on 1 s, then off (with serial messages)"));
}

void loop() {
  digitalWrite(LED, HIGH);
  Serial.println(F("LED روشن شد"));
  delay(ON_MS);

  digitalWrite(LED, LOW);
  Serial.println(F("LED خاموش شد"));
  delay(OFF_MS);
}
