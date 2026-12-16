const uint8_t RED = 9;

/* read a number from Serial with while (no String) */
long readNumberByWhile() {
  long value = 0;
  bool started = false, done = false;
  while (!done) {
    while (Serial.available() > 0 && !done) {
      char c = (char)Serial.read();
      if (c >= '0' && c <= '9') {
        if (value < 100000) value = value * 10 + (c - '0');
        started = true;
      } else if (c == '\n' || c == '\r') {
        if (started) done = true;        // end of line
      } else if (started) {
        done = true;                     // a non-digit ends the number
      }
    }
  }
  return value;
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

  Serial.print(F("Received count = "));
  Serial.println(n);                    // show on Serial

  if (n < 0 || n > 50) { Serial.println(F("Out of range (0..50).")); return; }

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
