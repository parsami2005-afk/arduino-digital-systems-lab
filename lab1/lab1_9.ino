/*
 * lab1_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك سنسور دما (مثل LM35) به آردوينو وصل كنيد و برنامه
 * بنويسيد كه وقتي دماي محيط بالاتر از 30 درجه سلسيوس شد، LED قرمز روشن
 * شود و در غير اين صورت، LED سبز روشن باشد.
 *
 * سیم‌بندی:
 *   LM35: پایه ۱ (V+) -> 5V ، پایه ۲ (Vout) -> A2 ، پایه ۳ (GND) -> GND
 *   LED قرمز: D9 -> مقاومت 220 اهم -> GND
 *   LED سبز : D10 -> مقاومت 220 اهم -> GND
 *
 * LM35 خروجی خطی 10 میلی‌ولت بر درجه دارد (بدون آفست):
 *   T(°C) = Vout × 100
 */
const uint8_t SENSOR = A2;
const uint8_t RED = 9;
const uint8_t GREEN = 10;
const double LIMIT_C = 30.0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(GREEN, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_9: LM35 on A2, red LED above 30 C"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double volts = raw * 5.0 / 1023.0;
  double tempC = volts * 100.0;          // تبدیل LM35
  bool hot = (tempC > LIMIT_C);

  digitalWrite(RED,   hot ? HIGH : LOW);
  digitalWrite(GREEN, hot ? LOW  : HIGH);

  Serial.print(F("LM35 ADC=")); Serial.print(raw);
  Serial.print(F("  V="));      Serial.print(volts, 3);
  Serial.print(F("  T="));      Serial.print(tempC, 1);
  Serial.print(F(" C -> "));
  Serial.println(hot ? F("RED LED (hot)") : F("GREEN LED (normal)"));
  delay(300);
}
