/*
 * lab7_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while دستورات خاصی را تا زمانی که ورودی دکمه
 * تغییر کند اجرا کن.
 *
 * دستور خاص: چشمک آهسته LED (هر 800 میلی‌ثانیه) به همراه پیام ضربان.
 * سیم‌بندی: کلید بین پین 2 و GND (INPUT_PULLUP)، LED -> پین 9 (220 اهم)
 */
const uint8_t BUTTON = 2;
const uint8_t LED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_9: run until the button input changes"));
}

void loop() {
  bool initial = digitalRead(BUTTON);   // وضعیت اولیه دکمه
  Serial.print(F("Initial button state = "));
  Serial.println(initial ? F("RELEASED (HIGH)") : F("PRESSED (LOW)"));
  Serial.println(F("Running heartbeat until the state changes..."));

  unsigned long last = 0;
  int beat = 0;
  while (digitalRead(BUTTON) == initial) {   // شرط تغییر نکردن
    if (millis() - last >= 800) {           // دستور خاص: ضربان
      last = millis();
      beat++;
      digitalWrite(LED, !digitalRead(LED));
      Serial.print(F("heartbeat "));
      Serial.println(beat);
    }
  }

  digitalWrite(LED, LOW);
  Serial.println(F("Button input changed -> leaving the while loop."));
  delay(300);
}
