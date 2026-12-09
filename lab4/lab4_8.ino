/*
 * lab4_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه هر ٢ ثانيه يك LED روشن شود و سپس
 * خاموش شود. اين عمليات بايد در صفحه سريال چاپ شود.
 *
 * سیم‌بندی:
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * تفسیر «هر ۲ ثانیه»: یک چرخه کامل ۲ ثانیه‌ای (۱ ثانیه روشن + ۱ ثانیه
 * خاموش) که هر دو ثانیه یک بار تکرار می‌شود.
 */
const uint8_t LED = 9;
const unsigned long ON_MS  = 1000;
const unsigned long OFF_MS = 1000;

unsigned long lastChange = 0;
bool ledOn = false;
unsigned long cycles = 0;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_8: 2-second on/off cycle on D9"));
}

void loop() {
  unsigned long interval = ledOn ? ON_MS : OFF_MS;
  if (millis() - lastChange < interval) return;

  lastChange = millis();
  ledOn = !ledOn;
  digitalWrite(LED, ledOn ? HIGH : LOW);

  if (ledOn) {
    cycles++;
    Serial.print(F("cycle ")); Serial.print(cycles);
    Serial.println(F(": LED ON"));
  } else {
    Serial.println(F("        LED OFF (2 s cycle)"));
  }
}
