const uint8_t RED = 9;
const uint8_t YELLOW = 10;
const unsigned long PERIOD_MS = 700;

unsigned long lastToggle = 0;
bool phase = false;
unsigned long redOn = 0, redOff = 0, yellowOn = 0, yellowOff = 0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab4_10: alternating LEDs with per-LED counters"));
}

void loop() {
  if (millis() - lastToggle < PERIOD_MS) return;
  lastToggle = millis();
  phase = !phase;

  digitalWrite(RED, phase ? HIGH : LOW);
  digitalWrite(YELLOW, phase ? LOW : HIGH);

  if (phase) { redOn++; yellowOff++; }
  else       { redOff++; yellowOn++; }

  Serial.print(F("RED "));
  Serial.print(phase ? F("ON") : F("OFF"));
  Serial.print(F(" (on=")); Serial.print(redOn);
  Serial.print(F(", off=")); Serial.print(redOff); Serial.print(F(")  "));

  Serial.print(F("YELLOW "));
  Serial.print(phase ? F("OFF") : F("ON"));
  Serial.print(F(" (on=")); Serial.print(yellowOn);
  Serial.print(F(", off=")); Serial.print(yellowOff);
  Serial.println(F(")"));
}
