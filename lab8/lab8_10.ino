/*
 * lab8_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: در یک پروژه، مقدار ولتاژ ورودی را از کاربر بگیر و آن را
 * به مقدار مناسب برای analogWrite تبدیل کن.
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

/* تبدیل خطی ولتاژ مرجع 5V به بازه 8 بیتی */
uint8_t voltageToDuty(double volts) {
  const double VREF = 5.0;
  if (volts <= 0.0)    return 0;
  if (volts >= VREF)   return 255;
  return (uint8_t)((volts / VREF) * 255.0 + 0.5);
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_10: voltage to analogWrite conversion"));
}

void loop() {
  Serial.println(F("Input voltage (V):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  if (v < 0.0 || v > 5.0) { Serial.println(F("Range is 0..5 V.")); return; }

  uint8_t duty = voltageToDuty(v);
  analogWrite(LED, duty);

  Serial.print(F("V_in = ")); Serial.print(v, 3);
  Serial.print(F(" V  =>  analogWrite(")); Serial.print(duty);
  Serial.print(F(")  =>  V_avg = "));
  Serial.print(duty * 5.0 / 255.0, 3);
  Serial.println(F(" V"));
}
