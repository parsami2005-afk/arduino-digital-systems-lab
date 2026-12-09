# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۶: دریافت ورودی از کاربر در آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | دریافت ورودی از کاربر در آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۱۸ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: شمارش چشمک LED قرمز
- ۵.۲. تمرین ۲: مدت روشن بودن دو LED
- ۵.۳. تمرین ۳: عدد صحیح و تعداد چشمک
- ۵.۴. تمرین ۴: دریافت و چاپ عدد اعشاری
- ۵.۵. تمرین ۵: دریافت و چاپ رشته
- ۵.۶. تمرین ۶: انتخاب LED قرمز یا زرد با شرط عددی
- ۵.۷. تمرین ۷: کنترل مستقل دو LED با دو شمارش
- ۵.۸. تمرین ۸: محاسبهٔ میانگین زمان‌های روشن بودن
- ۵.۹. تمرین ۹: مدت روشن بودن از یک عدد صحیح
- ۵.۱۰. تمرین ۱۰: تشخیص زوج یا فرد
- ۵.۱۱. تمرین ۱۱: چاپ پیام کاربر
- ۵.۱۲. تمرین ۱۲: مدت روشن بودن با عدد اعشاری
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، روش دریافت داده از کاربر از طریق پورت سریال بررسی شد. برای هر یک از ۱۲ تمرین، برنامه‌ای نوشته شد که عدد صحیح، عدد اعشاری یا رشته را از Serial Monitor می‌گیرد، اعتبار آن را بررسی می‌کند و بر اساس آن LED قرمز و زرد را کنترل می‌کند. همهٔ تمرین‌ها برای Arduino Uno کامپایل و در Proteus شبیه‌سازی شدند و رفتار LED و متن‌های چاپ‌شده مطابق انتظار بود.

**کلمات کلیدی:** پورت سریال، Serial.available، parseInt، parseFloat، readString، LED، اعتبارسنجی ورودی

## ۲. مقدمه

برای دریافت ورودی در آردوینو، ابتدا باید منتظر رسیدن داده ماند. تابع `Serial.available()` تعداد بایت‌های موجود در بافر دریافت را برمی‌گرداند؛ تا وقتی این مقدار صفر است، برنامه با یک حلقهٔ انتظار متوقف می‌ماند. سپس داده با یکی از توابع تجزیهٔ سریال خوانده می‌شود: `Serial.parseInt()` برای عدد صحیح، `Serial.parseFloat()` برای عدد اعشاری و `Serial.readString()` یا `Serial.readStringUntil()` برای رشته.

در کدهای این آزمایش، برای کنترل دقیق‌تر، یک خط کامل با `readStringUntil('\n')` خوانده و با `trim()` پاک می‌شود؛ سپس با `strtol` یا `strtod` به عدد تبدیل می‌شود. این روش امکان بررسی کامل بودن عدد و رد کردن ورودی نامعتبر را می‌دهد. خروجی‌ها با `Serial.print()` و `Serial.println()` چاپ می‌شوند. در Proteus، Virtual Terminal فقط کاراکترهای ASCII را نشان می‌دهد؛ متن‌های انگلیسی این آزمایش بدون مشکل نمایش داده می‌شوند.

در مدارها، هر LED از طریق یک مقاومت ۲۲۰ اهم به پین دیجیتال وصل می‌شود تا جریان LED محدود شود. پین ۹ برای LED قرمز و پین ۱۰ برای LED زرد استفاده شده است.

| مفهوم | توضیح کوتاه |
|---|---|
| Serial.available() | تعداد بایت آمادهٔ خواندن در بافر سریال |
| Serial.parseInt() | خواندن عدد صحیح از جریان سریال |
| Serial.parseFloat() | خواندن عدد اعشاری از جریان سریال |
| Serial.readStringUntil() | خواندن رشته تا رسیدن به کاراکتر پایان خط |
| اعتبارسنجی | بررسی بازه و کامل بودن عدد پیش از استفاده |
| PWM و digitalWrite | روشن و خاموش کردن کامل LED با سطح HIGH و LOW |

## ۳. هدف آزمایش

- ۱. آشنایی با نحوهٔ انتظار برای ورودی کاربر با Serial.available
- ۲. دریافت عدد صحیح، عدد اعشاری و رشته از Serial Monitor
- ۳. بررسی و رد کردن ورودی نامعتبر
- ۴. استفاده از ورودی کاربر برای تعیین تعداد چشمک و مدت روشن بودن LED
- ۵. کنترل دو LED بر اساس شرط‌های عددی مانند بزرگ‌تر بودن از ۱۰ و زوج یا فرد بودن

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد، برد ATmega328P |
| LED قرمز | ۱ عدد، آند به پین ۹ |
| LED زرد | ۱ عدد، آند به پین ۱۰ |
| مقاومت | ۲ عدد، ۲۲۰ اهم برای LEDها |
| برد بورد و سیم | به تعداد لازم |
| کابل USB | ۱ عدد، برای برنامه‌ریزی و ارتباط سریال |

**نرم‌افزار:**

- Arduino IDE 2.x برای نوشتن و آپلود برنامه
- Proteus 8 برای شبیه‌سازی مدار و Virtual Terminal
- کتابخانه‌های رسمی Arduino AVR Core

**مراحل اجرا:**

- ۱. سیم‌بندی LED قرمز به پین ۹ و LED زرد به پین ۱۰ با مقاومت ۲۲۰ اهم به GND.
- ۲. باز کردن فایل تمرین در Arduino IDE و انتخاب برد Arduino Uno.
- ۳. کامپایل و آپلود برنامه روی برد، یا بارگذاری فایل HEX در Proteus.
- ۴. باز کردن Serial Monitor یا Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۵. ارسال ورودی خواسته‌شده و مشاهدهٔ متن‌های چاپ‌شده و رفتار LED.
- ۶. تکرار آزمایش با ورودی معتبر، مرزی و نامعتبر برای بررسی اعتبارسنجی.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: شمارش چشمک LED قرمز

**صورت مسئله:** تعداد دفعات چشمک زدن LED قرمز را از کاربر بگیر، همان مقدار را در سریال چاپ کن و LED را همان تعداد بار چشمک بزن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab6_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: تعداد دفعات چشمک زدن LED قرمز را از کاربر بگیر،
 * همان مقدار را در سریال چاپ کن و LED را همان تعداد بار چشمک بزن.
 *
 * سیم‌بندی: LED قرمز از پین 9 (با مقاومت 220 اهم) به GND
 */
const uint8_t RED = 9;                 // LED قرمز (خروجی)
const unsigned int ON_MS  = 300;       // مدت روشن بودن هر چشمک
const unsigned int OFF_MS = 300;       // مدت خاموش بودن هر چشمک

/* ---------- کمکی‌های ورودی سریال ---------- */
String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {                 // انتظار برای اولین کاراکتر
    if (millis() - t0 > 60000UL) return String(""); // مهلت 60 ثانیه
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

long readInt(const __FlashStringHelper *prompt, long lo, long hi) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, try again.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= lo && v <= hi) return v;
    Serial.println(F("Invalid value, please retry."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_1: red LED blink counter"));
}

void loop() {
  long n = readInt(F("How many times should the red LED blink? (0-100)"), 0, 100);

  Serial.print(F("Requested blink count: "));
  Serial.println(n);

  for (long i = 0; i < n; i++) {          // چشمک زدن به تعداد درخواستی
    digitalWrite(RED, HIGH);
    delay(ON_MS);
    digitalWrite(RED, LOW);
    delay(OFF_MS);
  }

  Serial.println(F("Finished. Enter a new count."));
  delay(500);
}
```

**توضیح:** تابع `readInt` با `readLine` یک خط می‌خواند و با `strtol` عددی در بازهٔ ۰ تا ۱۰۰ می‌سازد؛ ورودی نامعتبر یا خارج از بازه دوباره پرسیده می‌شود. حلقهٔ `for` به تعداد n، پین ۹ را ۳۰۰ میلی‌ثانیه روشن و ۳۰۰ میلی‌ثانیه خاموش می‌کند. مهلت انتظار ورودی ۶۰ ثانیه است.

**نتیجه:** با ورود n، پیام `Requested blink count: n` چاپ می‌شود و LED دقیقاً n بار با دورهٔ ۶۰۰ میلی‌ثانیه چشمک می‌زند؛ برای n برابر ۵، پنج چشمک در مدت ۳ ثانیه مشاهده می‌شود.

### تمرین ۲: مدت روشن بودن دو LED

**صورت مسئله:** مدت زمان روشن بودن LED قرمز و LED زرد را از کاربر بگیر و هر LED را دقیقاً همان مدت روشن نگه دار.

**مدار:** LED قرمز به پین ۹ و LED زرد به پین ۱۰، هر کدام با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab6_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مدت زمان روشن بودن هر LED را از کاربر بگیر و هر LED را
 * دقیقاً به همان مدت روشن نگه دار.
 *
 * سیم‌بندی: LED قرمز -> پین 9 ، LED زرد -> پین 10 (هر کدام 220 اهم به GND)
 */
const uint8_t RED    = 9;
const uint8_t YELLOW = 10;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

/* مدت زمان را به میلی‌ثانیه می‌گیرد (0 تا 10000) */
unsigned long readDuration(const __FlashStringHelper *prompt) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, try again.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= 0 && v <= 10000) return (unsigned long)v;
    Serial.println(F("Enter a duration between 0 and 10000 ms."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_2: LED on-time controlled by serial input"));
}

void loop() {
  unsigned long redMs    = readDuration(F("Red LED on-time in ms (0-10000):"));
  unsigned long yellowMs = readDuration(F("Yellow LED on-time in ms (0-10000):"));

  Serial.print(F("Red on for "));    Serial.print(redMs);    Serial.println(F(" ms"));
  Serial.print(F("Yellow on for ")); Serial.print(yellowMs); Serial.println(F(" ms"));

  digitalWrite(RED, HIGH);               // LED قرمز به مدت درخواستی
  delay(redMs);
  digitalWrite(RED, LOW);

  digitalWrite(YELLOW, HIGH);            // LED زرد به مدت درخواستی
  delay(yellowMs);
  digitalWrite(YELLOW, LOW);

  Serial.println(F("Both LEDs were kept on for the requested times."));
  delay(500);
}
```

**توضیح:** تابع `readDuration` عددی بین ۰ تا ۱۰۰۰۰ میلی‌ثانیه را می‌پذیرد. ابتدا قرمز با `digitalWrite` روشن و پس از `redMs` خاموش می‌شود؛ سپس زرد به مدت `yellowMs` روشن می‌ماند. دو LED هم‌زمان روشن نمی‌شوند.

**نتیجه:** برای ورودی‌های ۱۰۰۰ و ۵۰۰، LED قرمز ۱ ثانیه و سپس LED زرد ۰٫۵ ثانیه روشن می‌شود و پیام `Both LEDs were kept on for the requested times.` چاپ می‌شود.

### تمرین ۳: عدد صحیح و تعداد چشمک

**صورت مسئله:** یک عدد صحیح از کاربر دریافت کن، آن را در سریال چاپ کن و از آن برای تعیین تعداد چشمک LED استفاده کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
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
```

**توضیح:** ورودی با `strtol` تجزیه می‌شود و فقط عدد کامل در بازهٔ ۰ تا ۵۰ پذیرفته می‌شود. عدد دریافتی چاپ شده و حلقهٔ `for` به همان تعداد، LED را ۲۵۰ میلی‌ثانیه روشن و ۲۵۰ میلی‌ثانیه خاموش می‌کند.

**نتیجه:** برای ورودی ۳، عبارت `Received integer: 3` و سپس سه چشمک با دورهٔ ۵۰۰ میلی‌ثانیه و در پایان `Blinking finished.` چاپ می‌شود. ورودی غیرعددی پیام `Not a valid integer in 0..50, ignored.` می‌دهد.

### تمرین ۴: دریافت و چاپ عدد اعشاری

**صورت مسئله:** از کاربر یک عدد اعشاری بگیر و آن را در سریال چاپ کن.

**مدار:** فقط ارتباط سریال؛ قطعهٔ سخت‌افزاری اضافه لازم نیست.

```cpp
/*
 * lab6_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک عدد اعشاری از کاربر بگیر و آن را در سریال چاپ کن.
 * (فقط ارتباط سریال لازم است؛ قطعه سخت‌افزاری اضافه نیاز نیست.)
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab6_4: floating point echo"));
  Serial.println(F("Enter a decimal number (e.g. 3.1415):"));
}

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void loop() {
  String line = readLine();
  if (line.length() == 0) {
    Serial.println(F("Timeout, waiting for input again."));
    return;
  }

  char *end = nullptr;
  double v = strtod(line.c_str(), &end);   // تجزیه عدد اعشاری
  if (end == line.c_str() || *end != '\0') {
    Serial.print(F("Not a decimal number: "));
    Serial.println(line);
    return;
  }

  Serial.print(F("You entered: "));
  Serial.println(v, 4);                    // چاپ با 4 رقم اعشار
  Serial.print(F("As text (2 decimals): "));
  Serial.println(v, 2);
  Serial.println(F("Enter another decimal number."));
}
```

**توضیح:** خط ورودی با `strtod` به `double` تبدیل می‌شود و در صورت معتبر بودن، یک بار با ۴ رقم اعشار و یک بار با ۲ رقم اعشار چاپ می‌شود. متن غیرعددی با پیام `Not a decimal number` رد می‌شود.

**نتیجه:** برای ورودی 3.1415، خروجی `You entered: 3.1415` و `As text (2 decimals): 3.14` است؛ برنامه سپس منتظر عدد بعدی می‌ماند.

### تمرین ۵: دریافت و چاپ رشته

**صورت مسئله:** یک رشته از حروف و اعداد از کاربر دریافت کن و آن را در سریال چاپ کن.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab6_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک رشته از حروف و اعداد بگیر و آن را در سریال چاپ کن.
 * (فقط ارتباط سریال لازم است.)
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab6_5: string echo"));
  Serial.println(F("Type any text (letters and digits) and press Enter:"));
}

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");  // 2 دقیقه مهلت
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void loop() {
  String text = readLine();
  if (text.length() == 0) {
    Serial.println(F("No input received (timeout)."));
    return;
  }

  Serial.print(F("Received string: ["));
  Serial.print(text);
  Serial.println(F("]"));
  Serial.print(F("Length: "));
  Serial.print(text.length());
  Serial.println(F(" bytes"));
  Serial.println(F("Enter another string."));
}
```

**توضیح:** خط ورودی با `readStringUntil('\n')` خوانده و `trim` می‌شود. متن بین دو کروشه چاپ شده و `text.length()` تعداد بایت‌های آن را نشان می‌دهد. مهلت انتظار ۱۲۰ ثانیه است.

**نتیجه:** برای ورودی `Arduino 123`، خروجی `Received string: [Arduino 123]` و `Length: 11 bytes` است. برای متن فارسی، تعداد بایت‌ها دو برابر تعداد حروف است چون هر حرف فارسی دو بایت UTF-8 دارد.

### تمرین ۶: انتخاب LED قرمز یا زرد با شرط عددی

**صورت مسئله:** یک ورودی بگیر؛ اگر عدد بزرگ‌تر از ۱۰ بود LED قرمز و در غیر این صورت LED زرد روشن شود.

**مدار:** LED قرمز به پین ۹ و LED زرد به پین ۱۰، هر کدام با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab6_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک ورودی بگیر؛ اگر عدد بزرگ‌تر از 10 بود LED قرمز و
 * در غیر این صورت LED زرد روشن شود.
 *
 * سیم‌بندی: LED قرمز -> 9 ، LED زرد -> 10 (220 اهم به GND)
 */
const uint8_t RED    = 9;
const uint8_t YELLOW = 10;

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
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_6: >10 -> red LED, otherwise -> yellow LED"));
}

void loop() {
  Serial.println(F("Enter an integer:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Invalid integer."));
    return;
  }

  if (v > 10) {                       // شرط اصلی مسئله
    digitalWrite(YELLOW, LOW);
    digitalWrite(RED, HIGH);
    Serial.print(v); Serial.println(F(" > 10  ->  RED LED ON"));
  } else {
    digitalWrite(RED, LOW);
    digitalWrite(YELLOW, HIGH);
    Serial.print(v); Serial.println(F(" <= 10 ->  YELLOW LED ON"));
  }
}
```

**توضیح:** پس از تجزیهٔ عدد با `strtol`، شرط `v > 10` بررسی می‌شود. در حالت درست، ابتدا زرد خاموش و سپس قرمز روشن می‌شود؛ در غیر این صورت برعکس. این ترتیب از روشن ماندن هم‌زمان دو LED جلوگیری می‌کند.

**نتیجه:** برای ۱۱، LED قرمز روشن و پیام `11 > 10  ->  RED LED ON` چاپ می‌شود؛ برای ۱۰ یا کمتر، LED زرد روشن و پیام `... <= 10 -> YELLOW LED ON` چاپ می‌شود. عدد ۱۰ خودش در شاخهٔ زرد قرار می‌گیرد.

### تمرین ۷: کنترل مستقل دو LED با دو شمارش

**صورت مسئله:** تعداد دفعات چشمک زدن LED قرمز و LED زرد را بگیر و هر LED را بر اساس ورودی خودش کنترل کن.

**مدار:** LED قرمز به پین ۹ و LED زرد به پین ۱۰ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab6_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: تعداد دفعات چشمک زدن LED قرمز و LED زرد را بگیر و
 * بر اساس ورودی‌ها هر LED را کنترل کن.
 *
 * سیم‌بندی: قرمز -> 9 ، زرد -> 10 (220 اهم به GND)
 */
const uint8_t RED    = 9;
const uint8_t YELLOW = 10;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 60000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

long readCount(const __FlashStringHelper *prompt) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= 0 && v <= 50) return v;
    Serial.println(F("Enter an integer between 0 and 50."));
  }
}

void blink(uint8_t pin, long times) {
  for (long i = 0; i < times; i++) {
    digitalWrite(pin, HIGH);
    delay(250);
    digitalWrite(pin, LOW);
    delay(250);
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_7: independent red/yellow blink counts"));
}

void loop() {
  long redCount    = readCount(F("Red LED blink count (0-50):"));
  long yellowCount = readCount(F("Yellow LED blink count (0-50):"));

  Serial.print(F("Red blinks: "));    Serial.println(redCount);
  Serial.print(F("Yellow blinks: ")); Serial.println(yellowCount);

  blink(RED, redCount);          // ابتدا قرمز
  delay(300);
  blink(YELLOW, yellowCount);    // سپس زرد

  Serial.println(F("Sequence complete."));
  delay(500);
}
```

**توضیح:** دو شمارش مستقل در بازهٔ ۰ تا ۵۰ خوانده می‌شوند. تابع `blink` برای هر پین، چشمک‌های ۲۵۰ میلی‌ثانیه‌ای می‌زند. ابتدا همهٔ چشمک‌های قرمز و پس از ۳۰۰ میلی‌ثانیه مکث، همهٔ چشمک‌های زرد اجرا می‌شوند.

**نتیجه:** برای ورودی‌های ۲ و ۴، ابتدا قرمز دو بار و سپس زرد چهار بار چشمک می‌زند و پیام `Sequence complete.` چاپ می‌شود. ترتیب اجرا سری است، نه هم‌زمان.

### تمرین ۸: محاسبهٔ میانگین زمان‌های روشن بودن

**صورت مسئله:** چند زمان روشن بودن را از کاربر بگیر، میانگین آن‌ها را حساب کن و از نتیجه استفاده کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab6_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: داده‌های ورودی را از کاربر بگیر و برای محاسبات استفاده کن
 * (مثلاً میانگین زمان‌های روشن بودن LEDها).
 *
 * این برنامه n زمان روشن بودن را می‌گیرد، میانگین آن‌ها را حساب می‌کند
 * و LED قرمز را با همان میانگین چشمک می‌زند.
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

long readLongInRange(const __FlashStringHelper *prompt, long lo, long hi) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    char *end = nullptr;
    long v = strtol(s.c_str(), &end, 10);
    if (end != s.c_str() && *end == '\0' && v >= lo && v <= hi) return v;
    Serial.print(F("Value must be in [")); Serial.print(lo);
    Serial.print(F(", ")); Serial.print(hi); Serial.println(F("]."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_8: average on-time of several LED pulses"));
}

void loop() {
  long n = readLongInRange(F("How many on-times do you want to enter? (1-20)"), 1, 20);

  long sum = 0;
  Serial.println(F("Enter each on-time in ms (0-5000):"));
  for (long i = 0; i < n; i++) {
    Serial.print(F("#")); Serial.print(i + 1); Serial.println(F(":"));
    long v = readLongInRange(F("on-time ms:"), 0, 5000);
    sum += v;
    Serial.print(F("  stored ")); Serial.print(v);
    Serial.print(F(" ms, running average = "));
    Serial.println((double)sum / (i + 1), 1);
  }

  unsigned long avg = (unsigned long)(sum / n);   // میانگین (محاسبه اصلی)
  Serial.print(F("Average on-time = "));
  Serial.print(avg);
  Serial.println(F(" ms  -> blinking red LED 5 times with it"));

  for (int i = 0; i < 5; i++) {
    digitalWrite(RED, HIGH);
    delay(avg);
    digitalWrite(RED, LOW);
    delay(avg / 2 + 50);
  }

  Serial.println(F("Done. Enter a new data set."));
  delay(500);
}
```

**توضیح:** برنامه تعداد نمونه‌ها را بین ۱ تا ۲۰ می‌گیرد، هر زمان را در بازهٔ ۰ تا ۵۰۰۰ میلی‌ثانیه اعتبارسنجی می‌کند و میانگین تجمعی را پس از هر ورودی چاپ می‌کند. میانگین نهایی با تقسیم صحیح محاسبه می‌شود؛ سپس LED پنج بار با زمان روشن برابر میانگین و زمان خاموش `avg/2 + 50` میلی‌ثانیه چشمک می‌زند.

**نتیجه:** برای سه زمان ۲۰۰، ۴۰۰ و ۶۰۰، میانگین ۴۰۰ میلی‌ثانیه است و LED پنج بار ۴۰۰ میلی‌ثانیه روشن و ۲۵۰ میلی‌ثانیه خاموش می‌شود. کسر میانگین حذف می‌شود، مثلاً میانگین ۳۳۳٫۳ به ۳۳۳ تبدیل می‌شود.

### تمرین ۹: مدت روشن بودن از یک عدد صحیح

**صورت مسئله:** یک عدد صحیح دریافت کن و با آن LED را برای مدت مشخص روشن و سپس خاموش کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab6_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک عدد صحیح بگیر و با استفاده از آن LED را برای مدت
 * زمان مشخص روشن و سپس خاموش کن.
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
  Serial.println(F("lab6_9: integer -> LED on duration"));
}

void loop() {
  Serial.println(F("Enter an integer duration in milliseconds (50-10000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0' || v < 50 || v > 10000) {
    Serial.println(F("Invalid duration (allowed 50..10000 ms)."));
    return;
  }

  Serial.print(F("LED ON for ")); Serial.print(v); Serial.println(F(" ms"));
  digitalWrite(RED, HIGH);
  delay((unsigned long)v);          // مدت روشن بودن از ورودی
  digitalWrite(RED, LOW);
  Serial.println(F("LED OFF. Enter another integer."));
}
```

**توضیح:** عدد ورودی به عنوان میلی‌ثانیه در بازهٔ ۵۰ تا ۱۰۰۰۰ پذیرفته می‌شود. پس از چاپ مقدار، پین ۹ با `HIGH` روشن و با `delay(v)` نگه داشته می‌شود و سپس `LOW` می‌شود.

**نتیجه:** برای ورودی ۱۵۰۰، LED دقیقاً ۱٫۵ ثانیه روشن می‌ماند و پیام‌های `LED ON for 1500 ms` و `LED OFF. Enter another integer.` چاپ می‌شوند.

### تمرین ۱۰: تشخیص زوج یا فرد

**صورت مسئله:** عددی بگیر؛ اگر زوج بود LED قرمز و اگر فرد بود LED زرد روشن شود.

**مدار:** LED قرمز به پین ۹ و LED زرد به پین ۱۰ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab6_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: عددی بگیر؛ زوج بود LED قرمز و فرد بود LED زرد روشن شود.
 *
 * سیم‌بندی: قرمز -> 9 ، زرد -> 10 (220 اهم به GND)
 */
const uint8_t RED    = 9;
const uint8_t YELLOW = 10;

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
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab6_10: even -> red, odd -> yellow"));
}

void loop() {
  Serial.println(F("Enter an integer:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Invalid integer."));
    return;
  }

  bool even = (v % 2 == 0);          // بررسی زوج بودن
  digitalWrite(RED,    even ? HIGH : LOW);
  digitalWrite(YELLOW, even ? LOW  : HIGH);

  Serial.print(v);
  Serial.println(even ? F(" is EVEN -> RED LED ON")
                      : F(" is ODD  -> YELLOW LED ON"));
}
```

**توضیح:** باقی‌ماندهٔ تقسیم عدد بر ۲ با `v % 2` بررسی می‌شود. نتیجهٔ شرط مستقیماً در `digitalWrite` هر دو LED استفاده می‌شود تا فقط یکی روشن باشد.

**نتیجه:** برای ۸، LED قرمز روشن و پیام `8 is EVEN -> RED LED ON` چاپ می‌شود؛ برای ۷، LED زرد روشن و پیام `7 is ODD  -> YELLOW LED ON` چاپ می‌شود.

### تمرین ۱۱: چاپ پیام کاربر

**صورت مسئله:** یک پیام از کاربر بگیر و آن را در سریال چاپ کن.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab6_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک پیام از کاربر بگیر و آن را در سریال چاپ کن.
 * (فقط ارتباط سریال لازم است.)
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab6_11: message echo"));
  Serial.println(F("Type a message and press Enter:"));
}

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void loop() {
  String msg = readLine();
  if (msg.length() == 0) {
    Serial.println(F("No message received (timeout)."));
    return;
  }
  Serial.println(F("----- your message -----"));
  Serial.println(msg);                  // چاپ پیام کاربر
  Serial.println(F("------------------------"));
  Serial.println(F("Send another message."));
}
```

**توضیح:** پیام با `readStringUntil('\n')` خوانده و بین دو خط جداکننده چاپ می‌شود. ورودی خالی یا پایان مهلت با پیام `No message received (timeout).` گزارش می‌شود.

**نتیجه:** برای ورودی `Hello Arduino`، خروجی شامل خط `----- your message -----`، سپس `Hello Arduino` و خط پایانی است. برنامه پس از هر پیام منتظر پیام بعدی می‌ماند.

### تمرین ۱۲: مدت روشن بودن با عدد اعشاری

**صورت مسئله:** یک عدد اعشاری از کاربر دریافت کن و از آن برای کنترل روشن و خاموش شدن LED استفاده کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab6_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک عدد اعشاری بگیر و از آن برای کنترل روشن و خاموش شدن
 * LED استفاده کن.
 *
 * تفسیر: عدد اعشاری = مدت روشن بودن LED بر حسب ثانیه (مثلاً 1.5 یعنی
 * 1500 میلی‌ثانیه). این تفسیر در مستندات نیز توضیح داده شده است.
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
  Serial.println(F("lab6_12: decimal number -> LED on-time in seconds"));
}

void loop() {
  Serial.println(F("Enter on-time in seconds, e.g. 0.25 up to 10.0:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  double sec = strtod(line.c_str(), &end);
  if (end == line.c_str() || *end != '\0' || sec <= 0.0 || sec > 10.0) {
    Serial.println(F("Invalid value (allowed 0.01 .. 10.0 s)."));
    return;
  }

  unsigned long ms = (unsigned long)(sec * 1000.0 + 0.5);   // تبدیل ثانیه به ms
  Serial.print(F("LED ON for ")); Serial.print(ms); Serial.println(F(" ms"));

  digitalWrite(RED, HIGH);
  delay(ms);                            // مدت روشن بودن اعشاری
  digitalWrite(RED, LOW);

  Serial.println(F("LED turned OFF. Enter a new value."));
}
```

**توضیح:** عدد اعشاری به عنوان مدت روشن بودن بر حسب ثانیه تفسیر می‌شود. مقدار باید بین ۰٫۰۱ تا ۱۰ ثانیه باشد؛ سپس با `sec * 1000 + 0.5` به میلی‌ثانیهٔ صحیح گرد می‌شود و در `delay` قرار می‌گیرد.

**نتیجه:** برای ورودی 1.5، پیام `LED ON for 1500 ms` چاپ و LED ۱٫۵ ثانیه روشن می‌شود. ورودی صفر، منفی یا بزرگ‌تر از ۱۰ با پیام `Invalid value (allowed 0.01 .. 10.0 s).` رد می‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | شمارش چشمک LED قرمز | n چشمک با روشن/خاموش ۳۰۰ میلی‌ثانیه |
| ۲ | مدت روشن بودن دو LED | قرمز و زرد به ترتیب با مدت‌های واردشده |
| ۳ | عدد صحیح و تعداد چشمک | چاپ عدد و n چشمک ۲۵۰ میلی‌ثانیه |
| ۴ | دریافت و چاپ عدد اعشاری | چاپ عدد اعشاری با ۴ و ۲ رقم اعشار |
| ۵ | دریافت و چاپ رشته | چاپ رشته و طول بایتی آن |
| ۶ | انتخاب LED قرمز یا زرد با شرط عددی | بزرگ‌تر از ۱۰ قرمز، در غیر این صورت زرد |
| ۷ | کنترل مستقل دو LED با دو شمارش | چشمک سری قرمز سپس زرد با تعداد مستقل |
| ۸ | محاسبهٔ میانگین زمان‌های روشن بودن | میانگین صحیح و پنج چشمک با آن |
| ۹ | مدت روشن بودن از یک عدد صحیح | روشن ماندن LED به مدت عدد ورودی |
| ۱۰ | تشخیص زوج یا فرد | زوج قرمز، فرد زرد |
| ۱۱ | چاپ پیام کاربر | چاپ پیام بین دو خط جداکننده |
| ۱۲ | مدت روشن بودن با عدد اعشاری | تبدیل ثانیهٔ اعشاری به میلی‌ثانیه و روشن کردن LED |

## ۷. تحلیل

کدها برخلاف نمونهٔ سادهٔ جزوه که فقط `Serial.parseInt` را صدا می‌زند، یک خط کامل را می‌خوانند و با `strtol` یا `strtod` تجزیه می‌کنند. این کار خطای باقی ماندن کاراکتر اضافه در بافر را کم می‌کند و امکان بررسی دقیق بازه را می‌دهد. در مقابل، `parseInt` در صورت دریافت متن غیرعددی صفر برمی‌گرداند و تفکیک ورودی نامعتبر از عدد صفر دشوار می‌شود.

زمان‌بندی همهٔ چشمک‌ها با `delay` ساخته شده است؛ در نتیجه هنگام چشمک زدن، برنامه به ورودی سریال پاسخ نمی‌دهد. برای این تمرین‌ها که تعامل گام‌به‌گام است این محدودیت مهم نیست، اما در برنامه‌های چندوظیفه‌ای باید از `millis` استفاده کرد.

در تمرین ۵، `length()` طول بایت را می‌دهد نه تعداد حروف؛ برای متن فارسی این دو برابر است. در تمرین ۱۲ نیز تفسیر عدد اعشاری به عنوان ثانیه یک قرارداد است و در خود صورت مسئله واحد ذکر نشده است.

## ۸. نتیجه‌گیری

دریافت ورودی از سریال با بررسی کامل خط و اعتبارسنجی بازه، کنترل مطمئن LED را ممکن کرد. همهٔ ۱۲ تمرین رفتار تعریف‌شده را داشتند: تعداد چشمک، مدت روشن بودن و انتخاب LED دقیقاً از ورودی پیروی کرد و ورودی‌های نامعتبر بدون تغییر ناخواسته رد شدند.

## ۹. پیشنهادات

- ۱. برای پروژه‌های واقعی به جای `delay` از زمان‌بندی با `millis` استفاده شود تا برنامه در حین چشمک زدن به سریال پاسخ دهد.
- ۲. واحد ورودی در صورت مسئله صریح نوشته شود تا تفسیرهایی مانند ثانیه یا میلی‌ثانیه یکسان باشد.
- ۳. برای متن فارسی، Serial Monitor روی UTF-8 تنظیم شود و طول رشته بر حسب کاراکتر و بایت جدا گزارش شود.
- ۴. ورودی‌های مرزی مانند ۰، ۱۰، ۵۰ و ۱۰۰ در آزمون‌ها جدا بررسی شوند.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ ششم: نحوهٔ گرفتن اطلاعات از کاربر در آردوینو، ۱۸ آذر ۱۴۰۵.
- ۲. Arduino Reference: Serial, Serial.available, Serial.parseInt, Serial.parseFloat, Serial.readStringUntil (arduino.cc).
- ۳. Microchip ATmega328P Datasheet.
