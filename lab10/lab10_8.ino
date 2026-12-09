/*
 * lab10_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از پتانسیومتر برای کنترل صدای یک اسپیکر استفاده کن.
 *
 * روش: پین 9 با analogWrite یک موج مربعی حدود 490 هرتز تولید می‌کند.
 * با تغییر duty cycle، توان متوسط تحویلی به اسپیکر و در نتیجه بلندی صدا
 * تقریباً تغییر می‌کند.
 *
 * محدودیت مهم: بلندی صدای پیزو با duty رابطه خطی ندارد و برای کنترل
 * واقعی صدا به تقویت‌کننده یا پتانسیومتر دیجیتال نیاز است.
 *
 * سیم‌بندی: اسپیکر/بیزر پیزو: یک پایه -> D9 (با مقاومت 100 اهم سری)
 *           پایه دیگر -> GND
 *           پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;
const uint8_t SPK = 9;

void setup() {
  pinMode(SPK, OUTPUT);
  analogWrite(SPK, 0);
  Serial.begin(9600);
  Serial.println(F("lab10_8: potentiometer controls speaker loudness (PWM duty)"));
}

void loop() {
  int raw = analogRead(POT);
  int duty = map(raw, 0, 1023, 0, 127);   // حداکثر 50% برای کاهش توان

  analogWrite(SPK, duty);

  Serial.print(F("pot = ")); Serial.print(raw);
  Serial.print(F("  speaker duty = ")); Serial.print(duty);
  Serial.println(F("/255"));
  delay(100);
}
