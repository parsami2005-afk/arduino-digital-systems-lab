#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
const uint8_t POT = A0;

void setup() {
  lcd.begin(16, 2);
  lcd.print(F("lab11_4 pot"));
  Serial.begin(9600);
  Serial.println(F("lab11_4: pot value on LCD"));
  delay(800);
  lcd.clear();
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  lcd.setCursor(0, 0);
  lcd.print(F("ADC: "));
  lcd.print(raw);
  lcd.print(F("     "));

  lcd.setCursor(0, 1);
  lcd.print(F("V: "));
  lcd.print(v, 3);
  lcd.print(F("      "));

  Serial.print(F("ADC=")); Serial.print(raw);
  Serial.print(F(" V=")); Serial.println(v, 3);
  delay(250);
}
