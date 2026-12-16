#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);   // RS, E, D4, D5, D6, D7
const uint8_t POT = A0;

void setup() {
  lcd.begin(16, 2);                     // 16 columns, 2 rows
  lcd.print(F("lab10_3"));
  lcd.setCursor(0, 1);
  lcd.print(F("Voltage meter"));
  Serial.begin(9600);
  Serial.println(F("lab10_3: pot voltage on 16x2 LCD"));
  delay(1000);
  lcd.clear();
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  lcd.setCursor(0, 0);
  lcd.print(F("V = "));
  lcd.print(v, 2);
  lcd.print(F(" V   "));                // trailing spaces to erase leftovers

  lcd.setCursor(0, 1);
  lcd.print(F("ADC = "));
  lcd.print(raw);
  lcd.print(F("     "));

  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F("  ADC = ")); Serial.println(raw);
  delay(300);
}
