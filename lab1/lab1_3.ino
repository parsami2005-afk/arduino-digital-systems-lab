/*
 * lab1_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك دكمه را به پين 2 آردوينو متصل كرده و به طوري برنامه
 * بنويسيد كه با فشردن دكمه، LED روشن شود و با رها كردن دكمه، LED خاموش شود.
 *
 * سیم‌بندی:
 *   کلید: یک پایه -> D2 ، پایه دیگر -> GND  (INPUT_PULLUP)
 *   LED:  آند -> D9 ، کاتد -> مقاومت 220 اهم -> GND
 *
 * منطق: پین با پول‌آپ داخلی HIGH است؛ فشردن کلید آن را LOW می‌کند.
 */
const uint8_t BUTTON = 2;
const uint8_t LED = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_3: hold button to light the LED"));
}

void loop() {
  bool pressed = (digitalRead(BUTTON) == LOW);   // فعال-پایین

  digitalWrite(LED, pressed ? HIGH : LOW);
  Serial.println(pressed ? F("button pressed  -> LED ON")
                         : F("button released -> LED OFF"));
  delay(50);                                     // کاهش نویز و حجم چاپ
}
