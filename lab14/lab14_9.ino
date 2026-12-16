const uint8_t SENSOR = A3;
const uint8_t PUMP = 7;
const bool PUMP_ACTIVE_LOW = true;
const int DRY_RAW = 700;      // must be calibrated for your sensor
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

  if (pct < 30) {                        // pump-on condition
    pumpWrite(true);
    Serial.print(F("moisture ")); Serial.print(pct);
    Serial.println(F("% < 30% -> PUMP ON"));
  } else if (pct > 40) {                 // hysteresis prevents rapid on/off switching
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
