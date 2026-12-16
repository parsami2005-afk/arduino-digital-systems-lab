const uint8_t RED1 = 3, GRN1 = 5,  BLU1 = 6;
const uint8_t RED2 = 9, GRN2 = 10, BLU2 = 11;

const unsigned long TIME1_MS = 700;    // on duration of RGBLU1 (red)
const unsigned long TIME2_MS = 1300;   // on duration of RGBLU2 (green)

unsigned long lastSwitch = 0;
bool firstActive = true;

void rgb1(bool on) {
  analogWrite(RED1, on ? 255 : 0);
  analogWrite(GRN1, 0);
  analogWrite(BLU1, 0);
}
void rgb2(bool on) {
  analogWrite(RED2, 0);
  analogWrite(GRN2, on ? 255 : 0);
  analogWrite(BLU2, 0);
}

void setup() {
  pinMode(RED1, OUTPUT); pinMode(GRN1, OUTPUT); pinMode(BLU1, OUTPUT);
  pinMode(RED2, OUTPUT); pinMode(GRN2, OUTPUT); pinMode(BLU2, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab1_8: two RGB LEDs blink alternately"));
  Serial.print(F("time1 = ")); Serial.print(TIME1_MS);
  Serial.print(F(" ms, time2 = ")); Serial.print(TIME2_MS);
  Serial.println(F(" ms"));
  rgb1(true);
  rgb2(false);
}

void loop() {
  unsigned long interval = firstActive ? TIME1_MS : TIME2_MS;

  if (millis() - lastSwitch >= interval) {
    lastSwitch = millis();
    firstActive = !firstActive;

    rgb1(firstActive);
    rgb2(!firstActive);

    Serial.println(firstActive ? F("RGBLU1 red ON, RGBLU2 green OFF")
                               : F("RGBLU1 red OFF, RGBLU2 green ON"));
  }
}
