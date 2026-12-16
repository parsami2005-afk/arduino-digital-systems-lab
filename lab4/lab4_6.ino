const uint8_t LED = 9;
const unsigned long HALF_MS = 400;

unsigned long counter = 0;
unsigned long lastToggle = 0;
bool ledOn = false;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_6: red LED blink counter"));
}

void loop() {
  if (millis() - lastToggle < HALF_MS) return;
  lastToggle = millis();
  ledOn = !ledOn;
  digitalWrite(LED, ledOn ? HIGH : LOW);

  if (ledOn) {
    counter++;
    Serial.print(F("blink #")); Serial.println(counter);
  }
}
