const uint8_t RED    = 9;
const uint8_t YELLOW = 10;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_5: alternate blinking with a while loop"));
}

void loop() {
  Serial.println(F("Enter blink count for the pair (1-40):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long n = line.toInt();
  if (n < 1 || n > 40) { Serial.println(F("Invalid count (1..40).")); return; }

  long i = 0;
  while (i < n) {
    digitalWrite(RED, HIGH);           // red's turn
    digitalWrite(YELLOW, LOW);
    delay(250);
    digitalWrite(RED, LOW);
    digitalWrite(YELLOW, HIGH);        // yellow's turn
    delay(250);
    digitalWrite(YELLOW, LOW);
    i++;
  }
  Serial.print(F("Alternating blinks completed: "));
  Serial.println(n);
}
