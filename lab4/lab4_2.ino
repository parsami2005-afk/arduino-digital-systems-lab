const uint8_t RED = 9;
const uint8_t YELLOW = 10;
const uint8_t RED_BLINKS = 5;
const uint8_t YELLOW_BLINKS = 3;
const unsigned long HALF_MS = 300;

enum Stage { RED_STAGE, YELLOW_STAGE, DONE };
Stage stage = RED_STAGE;
uint8_t count = 0;
bool ledOn = false;
unsigned long lastToggle = 0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_2: red blinks 5x, then yellow blinks 3x"));
}

void loop() {
  if (stage == DONE) return;

  if (millis() - lastToggle < HALF_MS) return;
  lastToggle = millis();
  ledOn = !ledOn;

  if (stage == RED_STAGE) {
    digitalWrite(RED, ledOn ? HIGH : LOW);
    if (ledOn) {
      count++;
      Serial.print(F("RED blink ")); Serial.print(count);
      Serial.print(F("/")); Serial.println(RED_BLINKS);
    } else if (count >= RED_BLINKS) {
      digitalWrite(RED, LOW);
      stage = YELLOW_STAGE;
      count = 0;
      ledOn = false;
      Serial.println(F("RED finished, starting YELLOW"));
    }
  } else {
    digitalWrite(YELLOW, ledOn ? HIGH : LOW);
    if (ledOn) {
      count++;
      Serial.print(F("YELLOW blink ")); Serial.print(count);
      Serial.print(F("/")); Serial.println(YELLOW_BLINKS);
    } else if (count >= YELLOW_BLINKS) {
      digitalWrite(YELLOW, LOW);
      stage = DONE;
      Serial.print(F("done: RED ")); Serial.print(RED_BLINKS);
      Serial.print(F(" blinks, YELLOW ")); Serial.print(YELLOW_BLINKS);
      Serial.println(F(" blinks"));
    }
  }
}
