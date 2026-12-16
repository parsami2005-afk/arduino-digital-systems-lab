const uint8_t RED = 9;
const uint8_t YELLOW = 10;
const unsigned long HALF_MS = 300;

bool configured = false;
uint8_t redTarget = 0, yellowTarget = 0;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void blinkLed(uint8_t pin, uint8_t times, const __FlashStringHelper *name) {
  Serial.print(name);
  Serial.print(F(": ")); Serial.print(times); Serial.println(F(" blinks"));
  for (uint8_t i = 1; i <= times; i++) {
    digitalWrite(pin, HIGH);
    Serial.print(F("  ")); Serial.print(name);
    Serial.print(F(" blink ")); Serial.print(i);
    Serial.print(F("/")); Serial.println(times);
    delay(HALF_MS);
    digitalWrite(pin, LOW);
    delay(HALF_MS);
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_5: send red,yellow blink counts"));
}

void loop() {
  if (!configured) {
    Serial.println(F("enter blink counts as red,yellow (e.g. 4,2):"));
    String line = readLine();
    int comma = line.indexOf(',');
    if (comma < 0) { Serial.println(F("invalid, try again")); return; }

    long r = line.substring(0, comma).toInt();
    long y = line.substring(comma + 1).toInt();
    if (r < 0 || r > 20 || y < 0 || y > 20) {
      Serial.println(F("counts must be 0..20, try again"));
      return;
    }

    redTarget = (uint8_t)r;
    yellowTarget = (uint8_t)y;
    configured = true;

    Serial.print(F("received: RED=")); Serial.print(redTarget);
    Serial.print(F("  YELLOW=")); Serial.println(yellowTarget);
    return;
  }

  blinkLed(RED, redTarget, F("RED"));
  blinkLed(YELLOW, yellowTarget, F("YELLOW"));
  Serial.println(F("sequence finished; send new values after reset"));
  configured = false;                 // allow next input
  delay(500);
}
