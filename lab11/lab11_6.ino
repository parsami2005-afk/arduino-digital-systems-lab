/*
 * lab11_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک بیزر را به آردوینو وصل کن و فرکانس آن را با
 * پتانسیومتر تنظیم کن.
 *
 * سیم‌بندی: بیزر پیزو پسیو: پایه مثبت -> D4 (با 100 اهم سری)
 *           پایه منفی -> GND
 *           پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;
const uint8_t BUZZER = 4;

void setup() {
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab11_6: pot sets buzzer frequency (100-2500 Hz)"));
}

void loop() {
  int raw = analogRead(POT);
  int freq = map(raw, 0, 1023, 100, 2500);   // نگاشت به بازه شنیداری

  tone(BUZZER, freq);                        // تولید موج با فرکانس مشخص

  Serial.print(F("freq = ")); Serial.print(freq);
  Serial.println(F(" Hz"));
  delay(100);
}
