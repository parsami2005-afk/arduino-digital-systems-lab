/*
 * lab11_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از پتانسیومتر برای تنظیم نور یک لامپ با استفاده از رله
 * استفاده کن.
 *
 * محدودیت مهم: رله فقط روشن/خاموش می‌کند و دیمر واقعی نیست. برای
 * «تنظیم نور» از کنترل تناسبی زمانی (PWM آهسته) استفاده می‌شود:
 * در هر پنجره 1 ثانیه‌ای، رله به نسبت مقدار پتانسیومتر روشن می‌ماند.
 *
 * سیم‌بندی: پتانسیومتر: 5V / GND / وسط -> A0
 *           ماژول رله: IN -> D7 ، VCC -> 5V ، GND -> GND
 *           کنتاکت NO رله سری با لامپ و منبع لامپ قرار می‌گیرد.
 *
 * هشدار ایمنی: اگر لامپ با برق شهر کار می‌کند، کار با آن بسیار خطرناک
 * است و باید فقط زیر نظر مربی و با عایق‌بندی مناسب انجام شود.
 */
const uint8_t POT = A0;
const uint8_t RELAY = 7;
const bool RELAY_ACTIVE_LOW = true;   // ماژول‌های رله رایج فعال-پایین‌اند
const unsigned long WINDOW_MS = 1000;

void relayWrite(bool on) {
  if (RELAY_ACTIVE_LOW) digitalWrite(RELAY, on ? LOW : HIGH);
  else                  digitalWrite(RELAY, on ? HIGH : LOW);
}

void setup() {
  pinMode(RELAY, OUTPUT);
  relayWrite(false);
  Serial.begin(9600);
  Serial.println(F("lab11_12: pot -> relay (time-proportional dimming)"));
  Serial.println(F("WARNING: mains wiring only under supervision"));
}

void loop() {
  int raw = analogRead(POT);
  unsigned long onMs = map(raw, 0, 1023, 0, WINDOW_MS);  // 0..1000 ms

  unsigned long t0 = millis();
  if (onMs > 0) {
    relayWrite(true);
    while (millis() - t0 < onMs) { }        // روشن در ابتدای پنجره
    relayWrite(false);
  }
  while (millis() - t0 < WINDOW_MS) { }     // بقیه پنجره خاموش

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  duty=")); Serial.print(onMs);
  Serial.println(F(" ms/s"));
}
