/*
 * lab8_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از کاربر شدت روشنایی LED را بپرس و LED را با آن روشن کن.
 *
 * برای سادگی ورودی به صورت درصد (0 تا 100) گرفته می‌شود و به بازه
 * PWM (0 تا 255) نگاشت می‌شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_5: brightness in percent"));
}

void loop() {
  Serial.println(F("Enter brightness percent (0-100):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long p = line.toInt();
  if (p < 0 || p > 100) { Serial.println(F("Invalid percent (0..100).")); return; }

  int pwm = map((int)p, 0, 100, 0, 255);   // درصد -> PWM
  analogWrite(LED, pwm);

  Serial.print(F("Requested "));
  Serial.print(p);
  Serial.print(F("%  ->  PWM "));
  Serial.print(pwm);
  Serial.println(F("/255"));
  if (p == 0) Serial.println(F("LED is fully off."));
}
