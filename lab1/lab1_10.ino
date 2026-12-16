const uint8_t LDR = A1;
const uint8_t LED = 9;
const int DARK_THRESHOLD = 400;    // ADC below this = low light

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_10: LDR night light on D9"));
  Serial.print(F("dark threshold ADC < "));
  Serial.println(DARK_THRESHOLD);
}

void loop() {
  int light = analogRead(LDR);
  bool dark = (light < DARK_THRESHOLD);

  digitalWrite(LED, dark ? HIGH : LOW);

  Serial.print(F("light ADC=")); Serial.print(light);
  Serial.print(F(" -> LED ")); Serial.println(dark ? F("ON (dark)") : F("OFF (bright)"));
  delay(200);
}
