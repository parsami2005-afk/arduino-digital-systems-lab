/*
 * lab7_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while کاری کن LED قرمز مدت مشخصی روشن بماند و
 * سپس خاموش شود؛ این عملیات 5 بار تکرار شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;
const unsigned long ON_MS  = 700;   // مدت روشن بودن در هر تکرار
const unsigned long OFF_MS = 400;   // فاصله بین تکرارها

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_2: 5 on/off cycles with a while loop"));
}

void loop() {
  int cycle = 0;
  while (cycle < 5) {                  // دقیقاً 5 بار
    digitalWrite(RED, HIGH);
    delay(ON_MS);                      // روشن ماندن مشخص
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
