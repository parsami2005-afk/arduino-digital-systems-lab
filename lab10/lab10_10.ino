const uint8_t POT = A0;
const uint8_t BAR[] = {8, 9, 10, 11, 12};
const uint8_t N = 5;

void setup() {
  for (uint8_t i = 0; i < N; i++) {
    pinMode(BAR[i], OUTPUT);
    digitalWrite(BAR[i], LOW);
  }
  Serial.begin(9600);
  Serial.println(F("lab10_10: 5-LED voltage bar (1 V per LED)"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  /* 0..5 V -> 0..5 LEDs on */
  int level = (int)(v + 0.5);
  if (level < 0) level = 0;
  if (level > N) level = N;

  for (uint8_t i = 0; i < N; i++) {
    digitalWrite(BAR[i], i < level ? HIGH : LOW);
  }

  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F("  level = ")); Serial.print(level);
  Serial.print(F("/5  "));
  for (uint8_t i = 0; i < N; i++) Serial.print(i < level ? '#' : '.');
  Serial.println();
  delay(150);
}
