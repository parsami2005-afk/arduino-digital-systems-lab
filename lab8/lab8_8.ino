/*
 * lab8_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با analogWrite، LED را برای مدت مشخص با شدت‌های مختلف
 * روشن و خاموش کن.
 *
 * مدت هر پله از سریال گرفته می‌شود؛ چهار شدت 25%، 50%، 75% و 100%
 * پشت سر هم اعمال می‌شوند.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const uint8_t LEVELS[] = {64, 128, 192, 255};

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
  Serial.println(F("lab8_8: timed pulses at different brightness levels"));
}

void loop() {
  Serial.println(F("Enter the duration of each step in ms (100-3000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long dur = line.toInt();
  if (dur < 100 || dur > 3000) { Serial.println(F("Invalid duration.")); return; }

  for (uint8_t i = 0; i < 4; i++) {
    Serial.print(F("level ")); Serial.print(i + 1);
    Serial.print(F("/4, PWM = ")); Serial.println(LEVELS[i]);

    analogWrite(LED, LEVELS[i]);       // روشن با شدت مشخص
    delay((unsigned long)dur);         // برای مدت مشخص
    analogWrite(LED, 0);               // خاموش
    delay(200);
  }
  Serial.println(F("All four levels completed."));
}
