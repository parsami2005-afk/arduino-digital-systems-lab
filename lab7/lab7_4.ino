const uint8_t RED = 9;
const int TOTAL = 10;                  // blink count this round

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_4: counting blinks inside a while loop"));
}

void loop() {
  int count = 0;
  while (count < TOTAL) {
    digitalWrite(RED, HIGH);
    delay(250);
    digitalWrite(RED, LOW);
    delay(250);
    count++;                           // count each blink
    Serial.print(F("Blink #"));
    Serial.println(count);             // print count
  }
  Serial.print(F("Total blinks counted: "));
  Serial.println(count);
  Serial.println(F("New round starts in 2 s..."));
  delay(2000);
}
