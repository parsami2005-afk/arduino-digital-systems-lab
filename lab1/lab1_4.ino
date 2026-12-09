/*
 * lab1_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك مدار بسازيد كه از دو LED استفاده كند: يكي براي نشان
 * دادن وضعيت "روشن" و ديگري براي نشان دادن وضعيت "خاموش". هر بار كه
 * دكمه فشرده مي‌شود، وضعيت بين روشن و خاموش تغيير كند.
 *
 * سیم‌بندی:
 *   کلید: D2 -> GND (INPUT_PULLUP)
 *   LED سبز (وضعیت روشن): D10 -> مقاومت 220 اهم -> GND
 *   LED قرمز (وضعیت خاموش): D9 -> مقاومت 220 اهم -> GND
 *
 * در هر لحظه فقط یکی از دو LED روشن است و وضعیت در سریال چاپ می‌شود.
 */
const uint8_t BUTTON = 2;
const uint8_t RED = 9;      // نشانگر وضعیت خاموش
const uint8_t GREEN = 10;   // نشانگر وضعیت روشن

bool systemOn = false;
bool lastButton = false;

void showState() {
  digitalWrite(GREEN, systemOn ? HIGH : LOW);
  digitalWrite(RED,   systemOn ? LOW  : HIGH);
  Serial.print(F("state = "));
  Serial.println(systemOn ? F("ON (green LED)") : F("OFF (red LED)"));
}

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab1_4: two status LEDs, button toggles state"));
  showState();
}

void loop() {
  bool now = (digitalRead(BUTTON) == LOW);

  if (now && !lastButton) {          // فقط لبه فشردن
    systemOn = !systemOn;
    showState();
    delay(30);                       // پرش تماس کلید
  }
  lastButton = now;
}
