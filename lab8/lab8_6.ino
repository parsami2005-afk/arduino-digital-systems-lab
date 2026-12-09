/*
 * lab8_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: ولتاژ اورجینال را از کاربر بگیر و آن را به LED اعمال کن
 * تا شدت روشنایی LED تغییر کند.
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
  Serial.println(F("lab8_6: apply a voltage to the LED (PWM approximation)"));
}

void loop() {
  Serial.println(F("Enter voltage 0..5.0 V:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  if (v < 0.0 || v > 5.0) { Serial.println(F("Invalid voltage.")); return; }

  /* ولتاژ متوسط خروجی PWM = duty × 5 V */
  int pwm = (int)(v / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);

  double outV = pwm * 5.0 / 255.0;
  Serial.print(F("Requested ")); Serial.print(v, 2);
  Serial.print(F(" V -> PWM ")); Serial.print(pwm);
  Serial.print(F(" -> average output ")); Serial.print(outV, 2);
  Serial.println(F(" V"));
}
