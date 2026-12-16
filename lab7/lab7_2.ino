const uint8_t RED = 9;
const unsigned long ON_MS  = 700;   // on duration per repeat
const unsigned long OFF_MS = 400;   // gap between repeats

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_2: 5 on/off cycles with a while loop"));
}

void loop() {
  int cycle = 0;
  while (cycle < 5) {                  // exactly 5 times
    digitalWrite(RED, HIGH);
    delay(ON_MS);                      // specified on-time
    digitalWrite(RED, LOW);
    delay(OFF_MS);
    cycle++;
    Serial.print(F("Cycle "));
    Serial.print(cycle);
    Serial.println(F(" of 5 done"));
  }
  Serial.println(F("All 5 cycles finished. Restarting in 2 s..."));
  delay(2000);
}
