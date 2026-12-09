/*
 * lab1_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك سنسور نور (مثل LDR) به آردوينو وصل كنيد و برنامه
 * بنويسيد كه در صورت كم بودن نور محيط، LED روشن شود و در صورت زياد بودن
 * نور، LED خاموش شود.
 *
 * سیم‌بندی (تقسیم‌کننده ولتاژ):
 *   LDR بین 5V و A1
 *   مقاومت 10 کیلواهم بین A1 و GND
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * در تاریکی مقاومت LDR زیاد می‌شود، بنابراین ولتاژ A1 و مقدار ADC کم
 * می‌شود. آستانه پیش‌فرض 400 است و باید برای محیط کالیبره شود.
 */
const uint8_t LDR = A1;
const uint8_t LED = 9;
const int DARK_THRESHOLD = 400;    // ADC کمتر از این مقدار = نور کم

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_10: LDR night light on D9"));
  Serial.print(F("dark threshold ADC < "));
  Serial.println(DARK_THRESHOLD);
}

void loop() {
  int light = analogRead(LDR);
  bool dark = (light < DARK_THRESHOLD);

  digitalWrite(LED, dark ? HIGH : LOW);

  Serial.print(F("light ADC=")); Serial.print(light);
  Serial.print(F(" -> LED ")); Serial.println(dark ? F("ON (dark)") : F("OFF (bright)"));
  delay(200);
}
