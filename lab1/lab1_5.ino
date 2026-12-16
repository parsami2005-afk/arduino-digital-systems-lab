const uint8_t LED1 = 9;
const uint8_t LED2 = 10;
const unsigned long PERIOD_MS = 1000;

unsigned long lastToggle = 0;
bool phase = false;

void applyPhase() {
  digitalWrite(LED1, phase ? HIGH : LOW);
  digitalWrite(LED2, phase ? LOW  : HIGH);
  Serial.print(F("phase "));
  Serial.print(phase ? 1 : 0);
  Serial.print(F(": LED1="));
  Serial.print(phase ? F("ON") : F("OFF"));
  Serial.print(F("  LED2="));
  Serial.println(phase ? F("OFF") : F("ON"));
}

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab1_5: two LEDs alternate every 1 s"));
  applyPhase();
}

void loop() {
  if (millis() - lastToggle >= PERIOD_MS) {
    lastToggle = millis();
    phase = !phase;
    applyPhase();
  }
}
