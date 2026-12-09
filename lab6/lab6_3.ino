/*
 * lab6_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک عدد صحیح بگیر، در سریال چاپ کن و از آن برای تعیین
 * تعداد دفعات چشمک زدن LED استفاده کن.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_3: integer -> blink count"));
}

void loop() {
  Serial.println(F("Enter an integer (0-50):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long n = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0' || n < 0 || n > 50) {
    Serial.println(F("Not a valid integer in 0..50, ignored."));
    return;
  }

  Serial.print(F("Received integer: "));
  Serial.println(n);

  for (long i = 0; i < n; i++) {         // تعداد چشمک = عدد ورودی
    digitalWrite(RED, HIGH);
    delay(250);
    digitalWrite(RED, LOW);
    delay(250);
  }
  Serial.println(F("Blinking finished."));
}
