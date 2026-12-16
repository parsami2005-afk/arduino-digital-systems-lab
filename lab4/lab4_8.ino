const uint8_t LED = 9;
const unsigned long ON_MS  = 1000;
const unsigned long OFF_MS = 1000;

unsigned long lastChange = 0;
bool ledOn = false;
unsigned long cycles = 0;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_8: 2-second on/off cycle on D9"));
}

void loop() {
  unsigned long interval = ledOn ? ON_MS : OFF_MS;
  if (millis() - lastChange < interval) return;

  lastChange = millis();
  ledOn = !ledOn;
  digitalWrite(LED, ledOn ? HIGH : LOW);

  if (ledOn) {
    cycles++;
    Serial.print(F("cycle ")); Serial.print(cycles);
    Serial.println(F(": LED ON"));
  } else {
    Serial.println(F("        LED OFF (2 s cycle)"));
  }
}
