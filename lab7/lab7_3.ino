/*
 * lab7_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while از دکمه بخوان و برنامه را تا زمانی که
 * دکمه فشرده نشده متوقف کن.
 *
 * سیم‌بندی: یک پایه کلید -> پین 2 ، پایه دیگر -> GND
 * (پین 2 با INPUT_PULLUP فعال می‌شود؛ کلید فعال-پایین است)
 *
 * LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t RED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_3: program is halted until the button is pressed"));
}

void loop() {
  digitalWrite(RED, LOW);
  Serial.println(F("Waiting for button (pin 2 to GND)..."));

  while (digitalRead(BUTTON) == HIGH) {
    // حلقه انتظار: تا فشرده شدن کلید کاری انجام نمی‌شود
  }

  Serial.println(F("Button pressed -> continuing"));
  digitalWrite(RED, HIGH);             // نشانه ادامه برنامه
  delay(1000);
  digitalWrite(RED, LOW);

  while (digitalRead(BUTTON) == LOW) { // انتظار رها شدن کلید
  }
  Serial.println(F("Button released. Waiting again."));
  delay(200);
}
