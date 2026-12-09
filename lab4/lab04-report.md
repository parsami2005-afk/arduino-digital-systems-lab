# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۴: چاپ اطلاعات در Serial Monitor با آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | چاپ اطلاعات در Serial Monitor با آردوینو |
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
- ۵.۱. تمرین ۱: کنترل مستقل دو LED با فرمان سریال
- ۵.۲. تمرین ۲: پنج چشمک قرمز سپس سه چشمک زرد
- ۵.۳. تمرین ۳: روشن و خاموش کردن LED با ۱ و ۰
- ۵.۴. تمرین ۴: روشن و خاموش یک‌ثانیه‌ای با پیام سریال
- ۵.۵. تمرین ۵: دریافت تعداد چشمک‌ها از سریال
- ۵.۶. تمرین ۶: شمارش چشمک‌های LED قرمز
- ۵.۷. تمرین ۷: روشن کردن LED به مدت دلخواه
- ۵.۸. تمرین ۸: چرخهٔ روشن و خاموش هر دو ثانیه
- ۵.۹. تمرین ۹: دریافت زمان روشن و خاموش دو LED
- ۵.۱۰. تمرین ۱۰: چشمک تناوبی با شمارندهٔ هر LED
- ۵.۱۱. تمرین ۱۱: پنج چشمک قرمز سپس سه ثانیه زرد
- ۵.۱۲. تمرین ۱۲: تغییر وضعیت LEDها با فرمان‌های سریال
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، ارسال داده از آردوینو به کامپیوتر از طریق پورت سریال بررسی شد. دوازده برنامه شامل چاپ وضعیت دو LED، شمارش چشمک‌ها، کنترل با فرمان ۱ و ۰، چاپ زمان روشن و خاموش، دریافت تعداد و زمان از سریال، چرخهٔ دوثانیه‌ای، تناوب دو LED و تغییر وضعیت با فرمان‌های متنی اجرا شد. نتیجه نشان داد که `Serial.print` و `Serial.println` با نرخ درست، ابزار اصلی مشاهدهٔ رفتار برنامه هستند و خواندن ورودی سریال می‌تواند مسدودکننده یا غیرمسدودکننده باشد.

**کلمات کلیدی:** Serial.begin، Serial.print، Serial.println، نرخ باد، Serial Monitor، ماشین حالت، millis، UTF-8

## ۲. مقدمه

برای ارتباط آردوینو با کامپیوتر از پورت سریال استفاده می‌شود. با `Serial.begin(9600)` ارتباط با نرخ ۹۶۰۰ باد راه‌اندازی می‌شود و نرخ Serial Monitor نیز باید همین مقدار باشد، وگرنه متن ناخوانا می‌شود. دستور `Serial.print` متن یا مقدار را چاپ می‌کند و در همان خط می‌ماند، اما `Serial.println` پس از چاپ به خط بعد می‌رود.

دریافت داده از سریال با `Serial.available`، `Serial.read` یا `Serial.readStringUntil` انجام می‌شود. در کدهای این آزمایش، فرمان‌ها معمولاً با کاراکتر پایان خط (`\n` یا `\r`) جدا می‌شوند و سپس با `toInt` یا مقایسهٔ رشته پردازش می‌گردند. خواندن مسدودکننده تا رسیدن خط جدید یا پایان مهلت منتظر می‌ماند، در حالی که خواندن غیرمسدودکننده اجازه می‌دهد برنامه به کار خود ادامه دهد.

دو LED قرمز روی پین ۹ و زرد روی پین ۱۰ به کار رفته‌اند و هر کدام مقاومت ۲۲۰ اهم دارند. در چند تمرین از ماشین حالت و `millis` برای شمارش و ترتیب مراحل استفاده شده است تا چاپ وضعیت و زمان‌بندی دقیق باشد. پیام‌های فارسی به صورت UTF-8 ارسال می‌شوند؛ Serial Monitor آن‌ها را درست نشان می‌دهد، اما Virtual Terminal پروتئوس فقط ASCII را پشتیبانی می‌کند.

| مفهوم | توضیح کوتاه |
|---|---|
| Serial.begin | راه‌اندازی پورت سریال با نرخ مشخص |
| Serial.print | چاپ متن یا مقدار بدون رفتن به خط بعد |
| Serial.println | چاپ متن یا مقدار و رفتن به خط بعد |
| نرخ باد | سرعت انتقال که باید در کد و Serial Monitor یکسان باشد |
| Serial.available | بررسی وجود داده در بافر دریافت |
| readStringUntil | خواندن رشته تا رسیدن به کاراکتر پایان |
| ماشین حالت | مدیریت مراحل برنامه با متغیر وضعیت |
| millis | زمان‌بندی بدون توقف برنامه |
| UTF-8 | کدگذاری متن فارسی؛ متفاوت با ASCII |

## ۳. هدف آزمایش

- ۱. راه‌اندازی پورت سریال و هم‌خوان کردن نرخ آن با Serial Monitor
- ۲. چاپ متن، متغیر و وضعیت دو LED با print و println
- ۳. دریافت فرمان و زمان از سریال و کنترل خروجی‌ها
- ۴. شمارش و چاپ تعداد چشمک‌های هر LED
- ۵. زمان‌بندی بدون delay و مدیریت تفاوت UTF-8 و ASCII

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| LED قرمز | ۱ عدد، پین ۹ با مقاومت ۲۲۰ اهم |
| LED زرد | ۱ عدد، پین ۱۰ با مقاومت ۲۲۰ اهم |
| مقاومت ۲۲۰ اهم | ۲ عدد |
| بردبورد و سیم جامپر | به تعداد لازم |
| کابل USB | ۱ عدد برای ارتباط سریال |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با Virtual Terminal
- Arduino AVR Core

**مراحل اجرا:**

- ۱. اتصال LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم.
- ۲. قرار دادن `Serial.begin(9600)` در setup و باز کردن Serial Monitor با نرخ ۹۶۰۰.
- ۳. اجرای هر تمرین و ارسال فرمان یا عدد مطابق قالب خواسته‌شده.
- ۴. مشاهدهٔ پیام‌های وضعیت، شمارش چشمک‌ها و زمان‌های چاپ‌شده.
- ۵. آزمایش ورودی نامعتبر و مقادیر خارج از بازه و بررسی پیام خطا.
- ۶. در تمرین پیام فارسی، نمایش UTF-8 در Serial Monitor و محدودیت ASCII در Virtual Terminal بررسی شود.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: کنترل مستقل دو LED با فرمان سریال

**صورت مسئله:** مداری طراحی کنید که LED قرمز و زرد به طور مجزا روشن و خاموش شوند و وضعیت هر LED در صفحهٔ سریال چاپ شود.

**مدار:** LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم به GND؛ ارتباط سریال ۹۶۰۰ باد.

```cpp
/*
 * lab4_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED قرمز و LED زرد به طور مجزا با
 * استفاده از آردوينو روشن و خاموش شوند. وضعيت هر LED بايد در صفحه سريال
 * چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * دستورهای سریال (هر دستور با Enter):
 *   R1 / R0 : روشن / خاموش کردن LED قرمز
 *   Y1 / Y0 : روشن / خاموش کردن LED زرد
 *   S       : چاپ وضعیت فعلی هر دو LED
 * پس از هر دستور، وضعیت هر دو LED چاپ می‌شود.
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;

bool redOn = false, yellowOn = false;
String rx;

void printStatus() {
  Serial.print(F("RED=")); Serial.print(redOn ? F("ON") : F("OFF"));
  Serial.print(F("   YELLOW=")); Serial.println(yellowOn ? F("ON") : F("OFF"));
}

void apply() {
  digitalWrite(RED, redOn ? HIGH : LOW);
  digitalWrite(YELLOW, yellowOn ? HIGH : LOW);
  printStatus();
}

void handle(const String &cmd) {
  if (cmd == "R1") redOn = true;
  else if (cmd == "R0") redOn = false;
  else if (cmd == "Y1") yellowOn = true;
  else if (cmd == "Y0") yellowOn = false;
  else if (cmd != "S") {
    Serial.print(F("unknown command: ")); Serial.println(cmd);
    return;
  }
  apply();
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab4_1: independent red/yellow LEDs"));
  Serial.println(F("commands: R1 R0 Y1 Y0 S"));
  apply();
}

void loop() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) { handle(rx); rx = ""; }
    } else if (rx.length() < 16) {
      rx += c;
    }
  }
}
```

**توضیح:** برنامه فرمان‌های `R1` و `R0` را برای قرمز و `Y1` و `Y0` را برای زرد می‌پذیرد؛ `S` فقط وضعیت را چاپ می‌کند. تابع `apply` خروجی‌ها را اعمال و وضعیت هر دو LED را در یک خط چاپ می‌کند. خواندن فرمان با بافر خطی و بدون توقف انجام می‌شود.

**نتیجه:** در شروع `RED=OFF   YELLOW=OFF` چاپ می‌شود. با `R1` خروجی `RED=ON   YELLOW=OFF`، با `Y1` خروجی `RED=ON   YELLOW=ON` و با `R0` دوباره قرمز خاموش می‌شود. فرمان `S` فقط وضعیت را نشان می‌دهد و فرمان ناشناخته پیام `unknown command: ...` می‌دهد بدون اینکه خروجی عوض شود.

### تمرین ۲: پنج چشمک قرمز سپس سه چشمک زرد

**صورت مسئله:** مداری طراحی کنید که LED قرمز ۵ بار و سپس LED زرد ۳ بار چشمک بزند و تعداد هر چشمک در سریال چاپ شود.

**مدار:** LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab4_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED قرمز ٥ بار چشمك بزند و سپس LED
 * زرد ٣ بار چشمك بزند. تعداد دفعات چشمك زدن هر LED بايد در صفحه سريال
 * چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * هر چشمك: 300 ms روشن + 300 ms خاموش. زمان‌بندی با millis انجام
 * می‌شود تا شمارش و چاپ وضعیت دقیق باشد.
 */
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
```

**توضیح:** برنامه یک ماشین حالت با مراحل قرمز، زرد و پایان دارد. هر نیم‌دوره ۳۰۰ میلی‌ثانیه است و با `millis` شمارش می‌شود؛ هر بار روشن شدن یک شمارنده زیاد می‌شود و شمارهٔ چشمک چاپ می‌گردد. پس از ۵ چشمک قرمز، مرحلهٔ زرد شروع می‌شود و پس از ۳ چشمک زرد برنامه به حالت پایان می‌رود. ⚠️ نمونهٔ جزوه ۵ چشمک زرد دارد، اما صورت تمرین و کد ۳ چشمک را اجرا می‌کنند؛ کد ملاک است.

**نتیجه:** قرمز ۵ بار با هر چشمک ۳۰۰ میلی‌ثانیه روشن و ۳۰۰ میلی‌ثانیه خاموش (مجموع ۳ ثانیه) و سپس زرد ۳ بار (مجموع ۱٫۸ ثانیه) چشمک می‌زند؛ کل توالی ۴٫۸ ثانیه است. پیام‌های `RED blink 1/5` تا `RED blink 5/5`، سپس `RED finished, starting YELLOW` و در پایان `done: RED 5 blinks, YELLOW 3 blinks` چاپ می‌شوند. پس از پایان، برنامه تا ریست متوقف می‌ماند.

### تمرین ۳: روشن و خاموش کردن LED با ۱ و ۰

**صورت مسئله:** با استفاده از ورودی سریال وضعیت LED را کنترل کنید؛ با ورود ۱ LED روشن و با ورود ۰ خاموش شود.

**مدار:** LED از D9 با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab4_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از ورودي سريال، وضعيت LED را كنترل كنيد. وقتي
 * عدد ١ وارد شود، LED روشن شود و وقتي عدد ٠ وارد شود، LED خاموش شود.
 *
 * سیم‌بندی:
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * ورودی «1» روشن و «0» خاموش می‌کند؛ هر ورودی دیگری پیام خطا می‌دهد.
 * برای پذیرش ارقام فارسی/عربی هم بررسی می‌شود (١ و ٠).
 */
const uint8_t LED = 9;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

bool isOne(const String &s) {
  return s == "1" || s == "\xD9\xA1";          // 1 یا ١ (U+0661)
}
bool isZero(const String &s) {
  return s == "0" || s == "\xD9\xA0";          // 0 یا ٠ (U+0660)
}

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_3: send 1 = ON, 0 = OFF"));
}

void loop() {
  String cmd = readLine();
  if (cmd.length() == 0) { Serial.println(F("timeout")); return; }

  if (isOne(cmd)) {
    digitalWrite(LED, HIGH);
    Serial.println(F("LED ON"));
  } else if (isZero(cmd)) {
    digitalWrite(LED, LOW);
    Serial.println(F("LED OFF"));
  } else {
    Serial.print(F("invalid input: [")); Serial.print(cmd);
    Serial.println(F("] use 1 or 0"));
  }
}
```

**توضیح:** هر خط ورودی با `readStringUntil` خوانده و `trim` می‌شود. تابع بررسی، رشتهٔ `1` و همچنین بایت‌های UTF-8 رقم عربی ١ را می‌پذیرد و همین کار را برای `0` و ٠ انجام می‌دهد. ورودی نامعتبر پیام خطا می‌دهد و وضعیت LED را تغییر نمی‌دهد.

**نتیجه:** ارسال `1` پیام `LED ON` و روشن شدن LED را می‌دهد و ارسال `0` پیام `LED OFF` و خاموشی را. ارقام عربی ١ و ٠ نیز پذیرفته می‌شوند. ورودی دیگر پیام `invalid input: [...] use 1 or 0` می‌دهد و پس از ۱۲۰ ثانیه بی‌ورودی، `timeout` چاپ می‌شود.

### تمرین ۴: روشن و خاموش یک‌ثانیه‌ای با پیام سریال

**صورت مسئله:** مداری طراحی کنید که LED یک ثانیه روشن و سپس خاموش شود و در سریال چاپ شود که LED روشن و سپس خاموش شده است.

**مدار:** LED از D9 با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab4_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED به مدت ١ ثانيه روشن و سپس خاموش
 * شود. در صفحه سريال چاپ كنيد كه LED روشن شده و سپس خاموش شده است.
 *
 * سیم‌بندی:
 *   LED: D9 -> مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const unsigned long ON_MS  = 1000;
const unsigned long OFF_MS = 1000;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_4: LED on 1 s, then off (with serial messages)"));
}

void loop() {
  digitalWrite(LED, HIGH);
  Serial.println(F("LED روشن شد"));
  delay(ON_MS);

  digitalWrite(LED, LOW);
  Serial.println(F("LED خاموش شد"));
  delay(OFF_MS);
}
```

**توضیح:** در `loop` LED یک ثانیه روشن می‌ماند و پیام فارسی روشن شدن چاپ می‌شود، سپس یک ثانیه خاموش می‌ماند و پیام خاموشی می‌آید. زمان‌بندی با `delay` انجام شده است.

**نتیجه:** LED هر ثانیه روشن و خاموش می‌شود و دورهٔ کامل ۲ ثانیه است. در Serial Monitor با کدگذاری UTF-8 پیام‌های `LED روشن شد` و `LED خاموش شد` درست دیده می‌شوند؛ در Virtual Terminal پروتئوس که فقط ASCII نشان می‌دهد، این خطوط به صورت بایت‌های ناخوانا ظاهر می‌شوند.

### تمرین ۵: دریافت تعداد چشمک‌ها از سریال

**صورت مسئله:** تعداد چشمک‌های LED قرمز و زرد را از سریال بگیرید و بر اساس آن تعداد، چشمک‌ها را اجرا و در سریال چاپ کنید.

**مدار:** LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab4_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: تعداد دفعات چشمك زدن LED قرمز و LED زرد را از ورودي سريال
 * دريافت كرده و بر اساس آن، تعداد دفعات چشمك زدن هر LED را در صفحه سريال
 * چاپ كنيد.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * ورودی: دو عدد صحیح با کاما  →  red,yellow   مثال: 4,2
 * برنامه ابتدا تعدادها را چاپ می‌کند، سپس هر LED را به همان تعداد
 * چشمک می‌زند و شمارش را در سریال نمایش می‌دهد.
 */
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
  configured = false;                 // اجازه ورودی بعدی
  delay(500);
}
```

**توضیح:** ورودی به قالب `red,yellow` خوانده می‌شود و هر عدد باید بین ۰ تا ۲۰ باشد. برنامه ابتدا تعدادهای دریافتی را چاپ می‌کند، سپس با تابع `blinkLed` هر LED را با نیم‌دورهٔ ۳۰۰ میلی‌ثانیه به تعداد خواسته‌شده چشمک می‌زند و شمارهٔ هر چشمک را چاپ می‌کند. پس از پایان، متغیر `configured` صفر می‌شود تا ورودی بعدی پذیرفته شود.

**نتیجه:** ارسال `4,2` پیام `received: RED=4  YELLOW=2` و سپس ۴ چشمک قرمز (۲٫۴ ثانیه) و ۲ چشمک زرد (۱٫۲ ثانیه) را اجرا می‌کند؛ مجموع ۳٫۶ ثانیه. در پایان `sequence finished; send new values after reset` چاپ می‌شود، اما کد ورودی بعدی را بدون ریست هم می‌پذیرد. ورودی بدون کاما یا خارج از ۰ تا ۲۰ رد می‌شود.

### تمرین ۶: شمارش چشمک‌های LED قرمز

**صورت مسئله:** مداری طراحی کنید که هر بار چشمک زدن LED قرمز شمارش شود و شمارش در سریال چاپ گردد.

**مدار:** LED قرمز از D9 با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab4_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED قرمز در هر بار چشمك زدن خود،
 * شمارش شود و اين شمارش در صفحه سريال چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9 -> مقاومت 220 اهم -> GND
 *
 * هر چشمك 400 ms روشن و 400 ms خاموش است؛ با هر بار روشن شدن، شمارنده
 * یک واحد زیاد می‌شود و مقدار آن چاپ می‌گردد.
 */
const uint8_t LED = 9;
const unsigned long HALF_MS = 400;

unsigned long counter = 0;
unsigned long lastToggle = 0;
bool ledOn = false;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_6: red LED blink counter"));
}

void loop() {
  if (millis() - lastToggle < HALF_MS) return;
  lastToggle = millis();
  ledOn = !ledOn;
  digitalWrite(LED, ledOn ? HIGH : LOW);

  if (ledOn) {
    counter++;
    Serial.print(F("blink #")); Serial.println(counter);
  }
}
```

**توضیح:** هر نیم‌دوره ۴۰۰ میلی‌ثانیه است و با `millis` وضعیت LED معکوس می‌شود. هر بار که LED روشن می‌شود، شمارندهٔ `counter` یک واحد زیاد می‌شود و مقدار آن با برچسب `blink #` چاپ می‌گردد.

**نتیجه:** LED با دورهٔ ۰٫۸ ثانیه (۴۰۰ میلی‌ثانیه روشن و ۴۰۰ میلی‌ثانیه خاموش) چشمک می‌زند و شمارنده به ترتیب `blink #1`، `blink #2`، `blink #3` و... تا بی‌نهایت افزایش می‌یابد. شمارش فقط در لحظهٔ روشن شدن زیاد می‌شود.

### تمرین ۷: روشن کردن LED به مدت دلخواه

**صورت مسئله:** با ورودی کاربر LED را برای مدت معین روشن کنید؛ مدت روشن ماندن از سریال خوانده شود.

**مدار:** LED از D9 با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab4_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از ورودي كاربر، LED را براي مدت زمان معين روشن
 * كنيد. مدت زمان روشن ماندن LED بايد از ورودي سريال خوانده شود.
 *
 * سیم‌بندی:
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * ورودی: یک عدد بر حسب میلی‌ثانیه (بازه 50 تا 20000).
 * LED دقیقاً همان مدت روشن می‌ماند و سپس خاموش می‌شود.
 */
const uint8_t LED = 9;
const unsigned long MIN_MS = 50, MAX_MS = 20000;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_7: enter LED on-time in ms (50..20000)"));
}

void loop() {
  Serial.println(F("on-time (ms):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("timeout")); return; }

  long v = line.toInt();
  if (v < (long)MIN_MS || v > (long)MAX_MS) {
    Serial.print(F("out of range ")); Serial.print(MIN_MS);
    Serial.print(F("..")); Serial.println(MAX_MS);
    return;
  }

  unsigned long onMs = (unsigned long)v;
  Serial.print(F("LED ON for ")); Serial.print(onMs);
  Serial.println(F(" ms"));
  digitalWrite(LED, HIGH);
  delay(onMs);
  digitalWrite(LED, LOW);
  Serial.println(F("LED OFF"));
}
```

**توضیح:** عدد دریافتی بر حسب میلی‌ثانیه و در بازهٔ ۵۰ تا ۲۰۰۰۰ اعتبارسنجی می‌شود. برنامه پیام `LED ON for ... ms` را چاپ می‌کند، LED را دقیقاً همان مدت روشن نگه می‌دارد و سپس خاموشی را گزارش می‌کند. خواندن ورودی مسدودکننده و با مهلت ۱۲۰ ثانیه است.

**نتیجه:** ارسال `1500` پیام `LED ON for 1500 ms` را چاپ می‌کند، LED ۱٫۵ ثانیه روشن می‌ماند و سپس `LED OFF` می‌آید. مقدار کمتر از ۵۰ یا بیشتر از ۲۰۰۰۰ با پیام `out of range 50..20000` رد می‌شود و LED روشن نمی‌شود.

### تمرین ۸: چرخهٔ روشن و خاموش هر دو ثانیه

**صورت مسئله:** مداری طراحی کنید که هر ۲ ثانیه یک LED روشن و سپس خاموش شود و عملیات در سریال چاپ گردد.

**مدار:** LED از D9 با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab4_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه هر ٢ ثانيه يك LED روشن شود و سپس
 * خاموش شود. اين عمليات بايد در صفحه سريال چاپ شود.
 *
 * سیم‌بندی:
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * تفسیر «هر ۲ ثانیه»: یک چرخه کامل ۲ ثانیه‌ای (۱ ثانیه روشن + ۱ ثانیه
 * خاموش) که هر دو ثانیه یک بار تکرار می‌شود.
 */
const uint8_t LED = 9;
const unsigned long ON_MS  = 1000;
const unsigned long OFF_MS = 1000;

unsigned long lastChange = 0;
bool ledOn = false;
unsigned long cycles = 0;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_8: 2-second on/off cycle on D9"));
}

void loop() {
  unsigned long interval = ledOn ? ON_MS : OFF_MS;
  if (millis() - lastChange < interval) return;

  lastChange = millis();
  ledOn = !ledOn;
  digitalWrite(LED, ledOn ? HIGH : LOW);

  if (ledOn) {
    cycles++;
    Serial.print(F("cycle ")); Serial.print(cycles);
    Serial.println(F(": LED ON"));
  } else {
    Serial.println(F("        LED OFF (2 s cycle)"));
  }
}
```

**توضیح:** برنامه یک چرخهٔ کامل ۲ ثانیه‌ای را در نظر گرفته است: ۱ ثانیه روشن و ۱ ثانیه خاموش. زمان‌بندی با `millis` و متغیر `ledOn` انجام می‌شود و شمارهٔ چرخه هنگام روشن شدن زیاد می‌گردد.

**نتیجه:** هر ۲ ثانیه یک چرخه اجرا می‌شود: ۱ ثانیه روشن با پیام `cycle 1: LED ON` و ۱ ثانیه خاموش با `LED OFF (2 s cycle)`. شمارهٔ چرخه هر بار یکی زیاد می‌شود و چرخه بی‌پایان تکرار می‌گردد.

### تمرین ۹: دریافت زمان روشن و خاموش دو LED

**صورت مسئله:** برای هر LED مدت روشن و خاموش بودن را از سریال بگیرید و در سریال چاپ کنید.

**مدار:** LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab4_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه براي هر LED، مدت زمان روشن و خاموش
 * بودن آن را از ورودي سريال دريافت كنيد و در صفحه سريال چاپ كنيد.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * ورودی: چهار عدد با کاما به ترتیب
 *        redOn,redOff,yellowOn,yellowOff   (میلی‌ثانیه)
 * مثال: 300,700,500,500
 * برنامه مقادیر را چاپ و سپس هر LED را با زمان‌های خودش چند بار
 * چشمک می‌زند.
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;
const uint8_t CYCLES = 3;

String readLine() {
  unsigned long t0 = millis();
  while (!Serial.available()) {
    if (millis() - t0 > 120000UL) return String("");
  }
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

bool parseFour(const String &s, long v[4]) {
  int start = 0;
  for (uint8_t i = 0; i < 4; i++) {
    int comma = s.indexOf(',', start);
    if (i < 3 && comma < 0) return false;
    String part = (i < 3) ? s.substring(start, comma) : s.substring(start);
    part.trim();
    if (part.length() == 0) return false;
    v[i] = part.toInt();
    if (v[i] < 50 || v[i] > 10000) return false;
    start = comma + 1;
  }
  return true;
}

void runLed(uint8_t pin, long onMs, long offMs, const __FlashStringHelper *name) {
  for (uint8_t i = 1; i <= CYCLES; i++) {
    digitalWrite(pin, HIGH);
    Serial.print(name); Serial.print(F(" ON  ")); Serial.print(onMs);
    Serial.println(F(" ms"));
    delay((unsigned long)onMs);

    digitalWrite(pin, LOW);
    Serial.print(name); Serial.print(F(" OFF ")); Serial.print(offMs);
    Serial.println(F(" ms"));
    delay((unsigned long)offMs);
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  Serial.begin(9600);
  Serial.println(F("lab4_9: send redOn,redOff,yellowOn,yellowOff (ms)"));
}

void loop() {
  Serial.println(F("timings (e.g. 300,700,500,500):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("timeout")); return; }

  long v[4];
  if (!parseFour(line, v)) {
    Serial.println(F("invalid: need 4 values 50..10000 separated by commas"));
    return;
  }

  Serial.println(F("received timings:"));
  Serial.print(F("  RED    on="));  Serial.print(v[0]);
  Serial.print(F(" ms  off="));     Serial.print(v[1]); Serial.println(F(" ms"));
  Serial.print(F("  YELLOW on="));  Serial.print(v[2]);
  Serial.print(F(" ms  off="));     Serial.print(v[3]); Serial.println(F(" ms"));

  runLed(RED,    v[0], v[1], F("RED"));
  runLed(YELLOW, v[2], v[3], F("YELLOW"));
  Serial.println(F("sequence done"));
}
```

**توضیح:** چهار عدد با کاما به ترتیب `redOn,redOff,yellowOn,yellowOff` خوانده می‌شود و هر مقدار باید بین ۵۰ تا ۱۰۰۰۰ باشد. برنامه زمان‌های دریافتی را چاپ می‌کند و سپس هر LED را سه چرخه با زمان‌های خودش چشمک می‌زند.

**نتیجه:** ورودی `300,700,500,500` زمان‌ها را چاپ می‌کند، قرمز سه چرخهٔ ۳۰۰ روشن و ۷۰۰ خاموش (۳ ثانیه) و زرد سه چرخهٔ ۵۰۰ روشن و ۵۰۰ خاموش (۳ ثانیه) اجرا می‌شود؛ مجموع ۶ ثانیه و سپس `sequence done`. ورودی نامعتبر یا مقدار خارج از بازه با پیام خطا رد می‌شود.

### تمرین ۱۰: چشمک تناوبی با شمارندهٔ هر LED

**صورت مسئله:** دو LED به طور متناوب روشن و خاموش شوند و تعداد دفعات روشن و خاموش شدن هر LED در سریال چاپ شود.

**مدار:** LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab4_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه در آن دو LED به طور متناوب روشن و
 * خاموش شوند. تعداد دفعات روشن و خاموش شدن هر LED بايد در صفحه سريال
 * چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * هر 700 ms جای روشن/خاموش دو LED عوض می‌شود و شمارنده‌های ON/OFF هر
 * کدام جداگانه چاپ می‌شوند.
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;
const unsigned long PERIOD_MS = 700;

unsigned long lastToggle = 0;
bool phase = false;
unsigned long redOn = 0, redOff = 0, yellowOn = 0, yellowOff = 0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab4_10: alternating LEDs with per-LED counters"));
}

void loop() {
  if (millis() - lastToggle < PERIOD_MS) return;
  lastToggle = millis();
  phase = !phase;

  digitalWrite(RED, phase ? HIGH : LOW);
  digitalWrite(YELLOW, phase ? LOW : HIGH);

  if (phase) { redOn++; yellowOff++; }
  else       { redOff++; yellowOn++; }

  Serial.print(F("RED "));
  Serial.print(phase ? F("ON") : F("OFF"));
  Serial.print(F(" (on=")); Serial.print(redOn);
  Serial.print(F(", off=")); Serial.print(redOff); Serial.print(F(")  "));

  Serial.print(F("YELLOW "));
  Serial.print(phase ? F("OFF") : F("ON"));
  Serial.print(F(" (on=")); Serial.print(yellowOn);
  Serial.print(F(", off=")); Serial.print(yellowOff);
  Serial.println(F(")"));
}
```

**توضیح:** هر ۷۰۰ میلی‌ثانیه فاز عوض می‌شود و در هر فاز یکی از دو LED روشن است. چهار شمارندهٔ جدا برای روشن و خاموش شدن هر LED نگه داشته می‌شود و پس از هر تغییر، وضعیت و شمارنده‌ها در یک خط چاپ می‌شوند.

**نتیجه:** پس از ۷۰۰ میلی‌ثانیه اولین تغییر رخ می‌دهد و `RED ON (on=1, off=0)  YELLOW OFF (on=0, off=1)` چاپ می‌شود؛ پس از ۱٫۴ ثانیه وضعیت برعکس و شمارنده‌های متناظر زیاد می‌شوند. دورهٔ کامل تناوب ۱٫۴ ثانیه است و هر LED به تناوب روشن و خاموش می‌شود.

### تمرین ۱۱: پنج چشمک قرمز سپس سه ثانیه زرد

**صورت مسئله:** LED قرمز هر ۲ ثانیه چشمک بزند و وضعیت آن در سریال نمایش داده شود؛ پس از آن LED زرد به مدت ۳ ثانیه روشن بماند.

**مدار:** LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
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
```

**توضیح:** ماشین حالت سه مرحله دارد: پنج چشمک قرمز با نیم‌دورهٔ ۱ ثانیه (یعنی یک چشمک هر ۲ ثانیه)، سپس زرد روشن برای ۳ ثانیه و سپس ۱ ثانیه مکث. پس از مکث، چرخه از ابتدا تکرار می‌شود. زمان‌بندی با `millis` است.

**نتیجه:** قرمز ۵ بار هر ۲ ثانیه (۱ ثانیه روشن و ۱ ثانیه خاموش، مجموع ۱۰ ثانیه) چشمک می‌زند و پیام‌های `RED blink 1/5 (LED ON)` تا `RED blink 5/5` چاپ می‌شوند. سپس `YELLOW ON for 3 s` می‌آید و زرد ۳ ثانیه روشن می‌ماند؛ پس از `YELLOW OFF (3 s finished)` یک ثانیه مکث و `--- new cycle ---` چاپ می‌شود. دورهٔ کامل ۱۴ ثانیه است.

### تمرین ۱۲: تغییر وضعیت LEDها با فرمان‌های سریال

**صورت مسئله:** ورودی سریال را برای تغییر وضعیت LEDها بررسی کنید و وضعیت هر LED را در سریال چاپ کنید.

**مدار:** LED قرمز به D9 و LED زرد به D10، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab4_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه ورودي سريال را براي تغيير وضعيت LED
 * ها بررسي كند. وضعيت هر LED بايد در صفحه سريال چاپ شود.
 *
 * سیم‌بندی:
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED زرد : D10 -> مقاومت 220 اهم -> GND
 *
 * دستورها (هر خط یک دستور):
 *   R  → معکوس کردن وضعیت LED قرمز
 *   Y  → معکوس کردن وضعیت LED زرد
 *   B  → معکوس کردن هر دو
 *   1  → روشن کردن هر دو
 *   0  → خاموش کردن هر دو
 *   ?  → فقط چاپ وضعیت
 */
const uint8_t RED = 9;
const uint8_t YELLOW = 10;

bool redOn = false, yellowOn = false;
String rx;

void printStatus() {
  Serial.print(F("RED=")); Serial.print(redOn ? F("ON") : F("OFF"));
  Serial.print(F("  YELLOW=")); Serial.println(yellowOn ? F("ON") : F("OFF"));
}

void applyOutputs() {
  digitalWrite(RED, redOn ? HIGH : LOW);
  digitalWrite(YELLOW, yellowOn ? HIGH : LOW);
}

void handle(const String &cmd) {
  if (cmd == "R") redOn = !redOn;
  else if (cmd == "Y") yellowOn = !yellowOn;
  else if (cmd == "B") { redOn = !redOn; yellowOn = !yellowOn; }
  else if (cmd == "1") { redOn = true;  yellowOn = true; }
  else if (cmd == "0") { redOn = false; yellowOn = false; }
  else if (cmd != "?") {
    Serial.print(F("unknown: ")); Serial.println(cmd);
    return;
  }
  applyOutputs();
  printStatus();
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab4_12: serial changes LED states"));
  Serial.println(F("R / Y / B toggle, 1 = all on, 0 = all off, ? = status"));
  applyOutputs();
  printStatus();
}

void loop() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) { handle(rx); rx = ""; }
    } else if (rx.length() < 16) {
      rx += c;
    }
  }
}
```

**توضیح:** فرمان `R` وضعیت قرمز، `Y` وضعیت زرد و `B` هر دو را معکوس می‌کند؛ `1` هر دو را روشن و `0` هر دو را خاموش می‌کند و `?` فقط وضعیت را چاپ می‌کند. پس از هر فرمان، خروجی‌ها اعمال و وضعیت هر دو LED چاپ می‌شود. فرمان ناشناخته پیام خطا می‌دهد.

**نتیجه:** فرمان `R` وضعیت قرمز را معکوس می‌کند و مثلاً `RED=ON  YELLOW=OFF` چاپ می‌شود؛ `Y` وضعیت زرد را معکوس می‌کند. فرمان `1` هر دو را روشن (`RED=ON  YELLOW=ON`) و `0` هر دو را خاموش می‌کند. فرمان `B` هر دو وضعیت را هم‌زمان معکوس می‌کند و `?` فقط وضعیت جاری را نشان می‌دهد. فرمان ناشناخته `unknown: ...` چاپ می‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | کنترل مستقل دو LED با فرمان سریال | چهار فرمان مستقل و چاپ وضعیت دو LED |
| ۲ | پنج چشمک قرمز سپس سه چشمک زرد | پنج چشمک قرمز و سه چشمک زرد در ۴٫۸ ثانیه |
| ۳ | روشن و خاموش کردن LED با ۱ و ۰ | کنترل روشن/خاموش با فرمان ۱ و ۰ |
| ۴ | روشن و خاموش یک‌ثانیه‌ای با پیام سریال | چرخهٔ یک‌ثانیه‌ای با پیام فارسی |
| ۵ | دریافت تعداد چشمک‌ها از سریال | دریافت red,yellow و اجرای همان تعداد چشمک |
| ۶ | شمارش چشمک‌های LED قرمز | شمارش پیوستهٔ چشمک‌ها با دورهٔ ۰٫۸ ثانیه |
| ۷ | روشن کردن LED به مدت دلخواه | روشن ماندن دقیق به مدت ورودی ۵۰ تا ۲۰۰۰۰ میلی‌ثانیه |
| ۸ | چرخهٔ روشن و خاموش هر دو ثانیه | چرخهٔ ۱ ثانیه روشن و ۱ ثانیه خاموش |
| ۹ | دریافت زمان روشن و خاموش دو LED | چهار زمان مستقل و سه چرخه برای هر LED |
| ۱۰ | چشمک تناوبی با شمارندهٔ هر LED | تناوب ۷۰۰ میلی‌ثانیه‌ای با شمارندهٔ جداگانه |
| ۱۱ | پنج چشمک قرمز سپس سه ثانیه زرد | پنج چشمک دوثانیه‌ای، سه ثانیه زرد و یک ثانیه مکث |
| ۱۲ | تغییر وضعیت LEDها با فرمان‌های سریال | فرمان‌های R، Y، B، ۱، ۰ و ? برای وضعیت دو LED |

## ۷. تحلیل

`Serial.print` بدون خط جدید و `Serial.println` با خط جدید چاپ می‌کند؛ در همهٔ کدها برای هر رکورد از `println` استفاده شده تا مرز پیام‌ها در Serial Monitor روشن باشد. نرخ ۹۶۰۰ باد در کد و ابزار نمایش باید یکسان باشد.

در تمرین‌های ۱ و ۱۲ خواندن سریال غیرمسدودکننده است و برنامه در همان حال خروجی‌ها را حفظ می‌کند؛ در تمرین‌های ۳، ۵، ۷ و ۹ خواندن خط مسدودکننده است و تا رسیدن خط جدید یا پایان مهلت، برنامه جلو نمی‌رود. برای برنامه‌های واقعی چندوظیفه‌ای، روش غیرمسدودکننده مناسب‌تر است.

در تمرین ۲ و ۱۱ از ماشین حالت و `millis` استفاده شده تا شمارش چشمک‌ها و ترتیب مراحل دقیق باشد. در تمرین ۲ پس از پایان، حالت پایان تا ریست باقی می‌ماند و برنامه عمداً تکرار نمی‌شود؛ در تمرین ۱۱ چرخه با یک ثانیه مکث از نو شروع می‌شود.

در تمرین ۴ پیام‌ها فارسی و UTF-8 هستند؛ Serial Monitor با کدگذاری UTF-8 آن‌ها را درست نشان می‌دهد، اما Virtual Terminal پروتئوس فقط ASCII را نمایش می‌دهد و این خطوط ناخوانا دیده می‌شوند. در تمرین ۳ نیز ارقام عربی ١ و ٠ در سطح بایت‌های UTF-8 بررسی می‌شوند.

تفسیر «هر ۲ ثانیه» در تمرین ۸ و ۱۱ یک چرخهٔ کامل ۲ ثانیه‌ای است: ۱ ثانیه روشن و ۱ ثانیه خاموش. اگر مقصود فاصلهٔ بین شروع دو روشنایی باشد، این تفسیر درست است؛ برای روشنایی ۲ ثانیه‌ای پیوسته باید زمان‌ها تغییر می‌کرد.

## ۸. نتیجه‌گیری

در این آزمایش، ارسال اطلاعات به Serial Monitor و دریافت فرمان از آن تمرین شد. دوازده برنامه از چاپ سادهٔ وضعیت تا شمارش چشمک، کنترل با ۱ و ۰، دریافت زمان و ماشین حالت اجرا شد و پیام‌های سریال رفتار واقعی خروجی‌ها را نشان دادند. نکتهٔ کلیدی، هم‌خوانی نرخ باد، انتخاب خواندن مسدودکننده یا غیرمسدودکننده و توجه به UTF-8 در برابر ASCII است.

## ۹. پیشنهادات

- ۱. برای برنامه‌های چندوظیفه‌ای از خواندن غیرمسدودکنندهٔ سریال استفاده شود.
- ۲. پیام‌های فارسی در Serial Monitor با UTF-8 بررسی و برای Proteus نسخهٔ انگلیسی در نظر گرفته شود.
- ۳. در تمرین‌هایی که چرخه باید تکرار شود، حالت پایان به حالت شروع برگردد یا شرط ریست اضافه شود.
- ۴. بازهٔ مجاز تعداد و زمان‌ها در ورودی به‌صورت صریح اعتبارسنجی و پیام خطای گویا چاپ شود.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ چهارم: چاپ اطلاعات در صفحهٔ کامپیوتر با پورت سریال، ۱۸ آذر ۱۴۰۵.
- ۲. Arduino Reference: Serial.begin, print, println, available, readStringUntil (arduino.cc).
- ۳. Microchip ATmega328P Datasheet.
