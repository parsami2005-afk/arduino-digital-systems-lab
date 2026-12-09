/*
 * lab10_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای بنویس که مقدار خوانده‌شده از پتانسیومتر را برای
 * کنترل سرعت موتور DC استفاده کند.
 *
 * مدار درایور موتور (ترانزیستور NPN):
 *   D6 (PWM) --1k-- پایه B ترانزیستور 2N2222
 *   E ترانزیستور -> GND
 *   C ترانزیستور -> پایه منفی موتور
 *   پایه مثبت موتور -> 5V (یا منبع خارجی 5-6V)
 *   دیود 1N4007 موازی موتور: کاتد به + ، آند به - (محافظت از ترانزیستور)
 *
 * پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t POT = A0;
const uint8_t MOTOR = 6;          // پین PWM برای سرعت

void setup() {
  pinMode(MOTOR, OUTPUT);
  analogWrite(MOTOR, 0);
  Serial.begin(9600);
  Serial.println(F("lab10_7: potentiometer controls DC motor speed"));
  Serial.println(F("IMPORTANT: motor must have its own supply / driver"));
}

void loop() {
  int raw = analogRead(POT);
  int speed = map(raw, 0, 1023, 0, 255);
  analogWrite(MOTOR, speed);

  Serial.print(F("pot = ")); Serial.print(raw);
  Serial.print(F("  motor PWM = ")); Serial.print(speed);
  Serial.print(F(" ("));
  Serial.print((speed * 100) / 255);
  Serial.println(F("%)"));
  delay(150);
}
