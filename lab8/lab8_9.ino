/*
 * lab8_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که به ازای هر ولتاژ ورودی از کاربر، شدت
 * روشنایی LED تغییر کند.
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
  Serial.println(F("lab8_9: every new voltage updates the brightness"));
}

void loop() {
  Serial.println(F("Enter voltage 0..5.0 V (q to quit is not needed; just keep entering):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  if (v < 0.0 || v > 5.0) { Serial.println(F("Invalid voltage.")); return; }

  int pwm = (int)(v / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);               // اعمال فوری ولتاژ جدید

  Serial.print(F("V = "));  Serial.print(v, 2);
  Serial.print(F("  PWM = ")); Serial.print(pwm);
  Serial.print(F("  duty = ")); Serial.print((pwm * 100) / 255);
  Serial.println(F("%"));
}
