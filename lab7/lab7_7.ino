const uint8_t RED = 9;

/* read one line from Serial with while (no String); -1 = invalid/timeout */
long readNumberByWhile() {
  unsigned long t0 = millis();
  long value = 0;
  bool started = false, bad = false;

  while (millis() - t0 <= 60000UL) {
    while (Serial.available() > 0) {
      char c = (char)Serial.read();
      if (c == '\r') continue;
      if (c == '\n') {
        if (!started || bad) return -1;   // empty or non-digit line
        return value;
      }
      if (c >= '0' && c <= '9') {
        if (!bad) {
          if (value < 100000) value = value * 10 + (c - '0');
          started = true;
        }
      } else {
        bad = true;                       // consume rest of line, then reject
      }
    }
  }
  return -1;                              // timeout
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_7: read blink count with a while loop"));
}

void loop() {
  Serial.println(F("Enter blink count and press Enter:"));
  long n = readNumberByWhile();
  if (n < 0) { Serial.println(F("Invalid input (enter digits 0..50 and press Enter).")); return; }

  Serial.print(F("Received count = "));
  Serial.println(n);                    // show on Serial

  if (n > 50) { Serial.println(F("Out of range (0..50).")); return; }

  long i = 0;
  while (i < n) {
    digitalWrite(RED, HIGH);
    delay(250);
    digitalWrite(RED, LOW);
    delay(250);
    i++;
  }
  Serial.println(F("Blinking done."));
}
