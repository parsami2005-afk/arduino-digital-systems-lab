/*
 * lab8_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با دستور analogWrite، LED را برای مدت مشخص روشن و خاموش
 * کن؛ در هر بار چشمک زدن شدت روشنایی را تغییر بده.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const unsigned long ON_MS  = 400;
const unsigned long OFF_MS = 250;

/* شدت روشنایی هر چشمک؛ از کم به زیاد */
const uint8_t LEVELS[] = {30, 80, 140, 200, 255};
const uint8_t N_LEVELS = sizeof(LEVELS) / sizeof(LEVELS[0]);

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_2: blinking with a different brightness each time"));
}

void loop() {
  for (uint8_t i = 0; i < N_LEVELS; i++) {
    Serial.print(F("Blink "));
    Serial.print(i + 1);
    Serial.print(F("/"));
    Serial.print(N_LEVELS);
    Serial.print(F(" at brightness "));
    Serial.println(LEVELS[i]);

    analogWrite(LED, LEVELS[i]);       // روشن با شدت این دور
    delay(ON_MS);
    analogWrite(LED, 0);               // خاموش (duty = 0)
    delay(OFF_MS);
  }
  Serial.println(F("Sequence finished. Repeating..."));
  delay(1500);
}
