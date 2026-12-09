/*
 * lab7_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while تعداد دفعات چشمک LED قرمز را بشمار و
 * شمارش را در سریال چاپ کن.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;
const int TOTAL = 10;                  // تعداد چشمک‌های این دور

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
    count++;                           // شمارش هر چشمک
    Serial.print(F("Blink #"));
    Serial.println(count);             // چاپ شمارش
  }
  Serial.print(F("Total blinks counted: "));
  Serial.println(count);
  Serial.println(F("New round starts in 2 s..."));
  delay(2000);
}
