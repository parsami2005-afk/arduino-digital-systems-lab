/*
 * lab10_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مقدار ولتاژ خوانده‌شده از پتانسیومتر را روی LCD 2x16
 * نمایش بده.
 *
 * سیم‌بندی LCD (حالت 4 بیتی):
 *   VSS->GND  VDD->5V  VO->وسط پتانسیومتر 10k برای کنتراست
 *   RS->12  RW->GND  E->11  D4->5  D5->4  D6->3  D7->2
 *   A(15)->5V با 220 اهم   K(16)->GND
 * پتانسیومتر اندازه‌گیری: وسط -> A0
 */
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);   // RS, E, D4, D5, D6, D7
const uint8_t POT = A0;

void setup() {
  lcd.begin(16, 2);                     // 16 ستون، 2 سطر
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
  lcd.print(F(" V   "));                // فاصله‌های انتهایی برای پاک کردن باقی‌مانده

  lcd.setCursor(0, 1);
  lcd.print(F("ADC = "));
  lcd.print(raw);
  lcd.print(F("     "));

  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F("  ADC = ")); Serial.println(raw);
  delay(300);
}
