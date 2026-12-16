const uint8_t LED = 9;
const unsigned long MIN_MS = 500, MAX_MS = 3000;

unsigned long interval = 500;
unsigned long lastToggle = 0;
bool ledOn = false;
String rx;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_11: variable blink rate, send 500..3000 ms"));
}

void loop() {
  while (Serial.available()) {              // read without stopping blinking
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) {
        long v = rx.toInt();
        if (v < (long)MIN_MS) v = (long)MIN_MS;
        if (v > (long)MAX_MS) v = (long)MAX_MS;
        interval = (unsigned long)v;
        Serial.print(F("new interval = ")); Serial.print(interval);
        Serial.println(F(" ms"));
        rx = "";
      }
    } else if (rx.length() < 16) {
      rx += c;
    }
  }

  if (millis() - lastToggle >= interval) {
    lastToggle = millis();
    ledOn = !ledOn;
    digitalWrite(LED, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? F("LED ON") : F("LED OFF"));
  }
}
