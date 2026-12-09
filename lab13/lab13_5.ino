/*
 * lab13_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک سنسور نور (LDR) به مدار اضافه کن تا شدت روشنایی
 * LED بر اساس نور محیط تنظیم شود.
 *
 * منطق: در تاریکی LED روشن‌تر و در روشنایی LED کم‌نورتر می‌شود
 * (چراغ شب).
 *
 * سیم‌بندی: LDR بین 5V و A1 ؛ مقاومت 10k بین A1 و GND (تقسیم‌کننده)
 *           LED قرمز -> پین 9 (PWM) با 220 اهم -> GND
 */
const uint8_t LDR = A1;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_5: LDR-controlled night light"));
}

void loop() {
  int light = analogRead(LDR);        // نور بیشتر -> عدد بزرگ‌تر

  /* نور 0..1023 -> روشنایی 255..0 (معکوس) */
  int brightness = map(light, 0, 1023, 255, 0);
  analogWrite(LED, brightness);

  Serial.print(F("light ADC=")); Serial.print(light);
  Serial.print(F("  LED PWM=")); Serial.println(brightness);
  delay(120);
}
