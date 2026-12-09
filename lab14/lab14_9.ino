/*
 * lab14_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار سنسور رطوبت کمتر از 30٪ بود، یک موتور آب
 * روشن شود.
 *
 * سنسور رطوبت خاک (خازنی یا مقاومتی) -> A3
 * پمپ آب از طریق رله یا ترانزیستور به D7 وصل می‌شود.
 *
 * سیم‌بندی:
 *   سنسور رطوبت: VCC->5V ، GND->GND ، AO->A3
 *   رله: IN->D7 ، VCC->5V ، GND->GND
 *   پمپ: از طریق کنتاکت رله و منبع جداگانه
 *
 * کالیبراسیون: مقدار خام خاک خشک حدود 700 و خاک خیس حدود 300 است؛
 * درصد رطوبت = map(raw, 700, 300, 0, 100) با محدودسازی 0..100.
 */
const uint8_t SENSOR = A3;
const uint8_t PUMP = 7;
const bool PUMP_ACTIVE_LOW = true;
const int DRY_RAW = 700;      // باید برای سنسور خودتان کالیبره شود
const int WET_RAW = 300;

void pumpWrite(bool on) {
  if (PUMP_ACTIVE_LOW) digitalWrite(PUMP, on ? LOW : HIGH);
  else                 digitalWrite(PUMP, on ? HIGH : LOW);
}

int moisturePercent() {
  int raw = analogRead(SENSOR);
  int pct = map(raw, DRY_RAW, WET_RAW, 0, 100);
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return pct;
}

void setup() {
  pinMode(PUMP, OUTPUT);
  pumpWrite(false);
  Serial.begin(9600);
  Serial.println(F("lab14_9: water pump when soil moisture < 30%"));
}

void loop() {
  int pct = moisturePercent();

  if (pct < 30) {                        // شرط روشن شدن پمپ
    pumpWrite(true);
    Serial.print(F("moisture ")); Serial.print(pct);
    Serial.println(F("% < 30% -> PUMP ON"));
  } else if (pct > 40) {                 // هیسترزیس برای جلوگیری از قطع/وصل مکرر
    pumpWrite(false);
    Serial.print(F("moisture ")); Serial.print(pct);
    Serial.println(F("% -> PUMP OFF"));
  } else {
    Serial.print(F("moisture ")); Serial.print(pct);
    Serial.print(F("% -> pump stays "));
    Serial.println(digitalRead(PUMP) == (PUMP_ACTIVE_LOW ? LOW : HIGH) ? F("ON") : F("OFF"));
  }
  delay(1000);
}
