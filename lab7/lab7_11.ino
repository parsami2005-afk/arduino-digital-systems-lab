const uint8_t RED = 9;
const unsigned long PERIOD_MS = 2000UL;
const unsigned long PULSE_MS  = 100UL;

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
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_11: pulses per 2-second period"));
}

void loop() {
  Serial.println(F("How many 100 ms pulses per 2 s period? (0-10):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  int pulses = line.toInt();
  if (pulses < 0 || pulses > 10) {
    Serial.println(F("Invalid: 0..10 pulses fit in a 2 s period."));
    return;
  }

  unsigned long gap = pulses > 0 ? (PERIOD_MS - pulses * PULSE_MS) / pulses : PERIOD_MS;
  unsigned long t0 = millis();
  int i = 0;

  while (i < pulses && millis() - t0 < PERIOD_MS) {   // on pulses
    digitalWrite(RED, HIGH);
    delay(PULSE_MS);
    digitalWrite(RED, LOW);
    delay(gap);
    i++;
  }
  while (millis() - t0 < PERIOD_MS) {                 // rest of cycle: off
    digitalWrite(RED, LOW);
  }

  Serial.print(F("Period finished with "));
  Serial.print(i);
  Serial.print(F(" pulses, on-time = "));
  Serial.print(i * PULSE_MS);
  Serial.print(F(" ms, duty = "));
  Serial.print((i * PULSE_MS * 100UL) / PERIOD_MS);
  Serial.println(F("%"));
}
