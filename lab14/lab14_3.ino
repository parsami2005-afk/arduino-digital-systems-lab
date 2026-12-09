/*
 * lab14_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار سنسور نور کمتر از 400 بود، یک پیام هشدار
 * نمایش بده.
 *
 * سیم‌بندی: LDR بین 5V و A1 ؛ مقاومت 10k بین A1 و GND
 *           LED قرمز (اختیاری برای هشدار بصری) -> پین 9 با 220 اهم
 */
const uint8_t LDR = A1;
const uint8_t LED = 9;
const int THRESHOLD = 400;

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab14_3: low-light warning below ADC 400"));
}

void loop() {
  int light = analogRead(LDR);

  if (light < THRESHOLD) {               // شرط هشدار
    digitalWrite(LED, HIGH);
    Serial.print(F("WARNING: low light! ADC = "));
    Serial.println(light);
  } else {
    digitalWrite(LED, LOW);
    Serial.print(F("light OK, ADC = "));
    Serial.println(light);
  }
  delay(300);
}
