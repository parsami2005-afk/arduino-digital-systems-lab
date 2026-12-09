/*
 * lab4_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: LED قرمز بايد هر ٢ ثانيه چشمك بزند و وضعيت آن در صفحه
 * سريال نمايش داده شود. پس از آن، LED زرد به مدت ٣ ثانيه روشن بماند.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * تفسیر: یک چشمک هر ۲ ثانیه (۱ ثانیه روشن + ۱ ثانیه خاموش). بعد از
 * ۵ چشمک قرمز، زرد ۳ ثانیه روشن می‌ماند و سپس چرخه تکرار می‌شود.
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;
const uint8_t RED_BLINKS = 5;
const unsigned long HALF_MS = 1000;     // 1 s on + 1 s off = blink every 2 s
const unsigned long YELLOW_MS = 3000;

enum Stage { RED_BLINK, YELLOW_ON, PAUSE };
Stage stage = RED_BLINK;
uint8_t blinkCount = 0;
bool ledOn = false;
unsigned long lastChange = 0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_11: red blinks every 2 s x5, then yellow on 3 s"));
}

void loop() {
  if (stage == PAUSE) {
    if (millis() - lastChange >= 1000) {   // ۱ ثانیه مکث پیش از چرخه بعد
      stage = RED_BLINK;
      blinkCount = 0;
      ledOn = false;
      lastChange = millis();
      Serial.println(F("--- new cycle ---"));
    }
    return;
  }

  if (stage == YELLOW_ON) {
    if (millis() - lastChange >= YELLOW_MS) {
      digitalWrite(YELLOW, LOW);
      Serial.println(F("YELLOW OFF (3 s finished)"));
      stage = PAUSE;
      lastChange = millis();
    }
    return;
  }

  if (millis() - lastChange < HALF_MS) return;
  lastChange = millis();
  ledOn = !ledOn;
  digitalWrite(RED, ledOn ? HIGH : LOW);

  if (ledOn) {
    blinkCount++;
    Serial.print(F("RED blink ")); Serial.print(blinkCount);
    Serial.print(F("/")); Serial.print(RED_BLINKS);
    Serial.println(F(" (LED ON)"));
  } else {
    Serial.println(F("RED LED OFF"));
    if (blinkCount >= RED_BLINKS) {
      digitalWrite(YELLOW, HIGH);
      Serial.println(F("YELLOW ON for 3 s"));
      stage = YELLOW_ON;
      lastChange = millis();
    }
  }
}
