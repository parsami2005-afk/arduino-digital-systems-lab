const uint8_t POT = A0;
const uint8_t LED = 9;

unsigned long lastToggle = 0;
bool ledState = false;
unsigned long interval = 500;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab11_10: pot sets blink rate (100..2000 ms)"));
}

void loop() {
  int raw = analogRead(POT);
  interval = map(raw, 0, 1023, 100, 2000);   // blink half-period

  if (millis() - lastToggle >= interval) {   // timing without delay()
    lastToggle = millis();
    ledState = !ledState;
    digitalWrite(LED, ledState ? HIGH : LOW);

    Serial.print(F("interval=")); Serial.print(interval);
    Serial.print(F(" ms  state=")); Serial.println(ledState ? F("ON") : F("OFF"));
  }
}
