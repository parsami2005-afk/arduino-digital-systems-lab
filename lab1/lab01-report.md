# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۱: معرفی میکروکنترلر آردوینو و طراحی مدار روی بردبورد

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | معرفی میکروکنترلر آردوینو و طراحی مدار روی بردبورد |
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
- ۵.۱. تمرین ۱: چشمک‌زدن LED روی پین ۱۳
- ۵.۲. تمرین ۲: تغییر زمان چشمک با ورودی سریال
- ۵.۳. تمرین ۳: روشن شدن LED با نگه داشتن دکمه
- ۵.۴. تمرین ۴: دو LED نمایش وضعیت روشن و خاموش
- ۵.۵. تمرین ۵: چشمک تناوبی دو LED هر یک ثانیه
- ۵.۶. تمرین ۶: روشن بودن دوثانیه‌ای LED با مقاومت ۲۲۰ اهم
- ۵.۷. تمرین ۷: نمایش ترتیب رنگ‌های RGB
- ۵.۸. تمرین ۸: چشمک تناوبی دو LED RGB
- ۵.۹. تمرین ۹: تغییر رنگ LED با دمای LM35
- ۵.۱۰. تمرین ۱۰: روشن شدن LED در نور کم با LDR
- ۵.۱۱. تمرین ۱۱: چشمک با نرخ متغیر ۵۰۰ تا ۳۰۰۰ میلی‌ثانیه
- ۵.۱۲. تمرین ۱۲: انتخاب یکی از سه LED با سه دکمه
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، بورد آردوینو Uno معرفی و برنامه‌نویسی پایهٔ آن بررسی شد. دوازده برنامه شامل چشمک‌زدن LED روی پین ۱۳، تغییر زمان چشمک با سریال، کنترل LED با دکمه، دو LED وضعیت، چشمک تناوبی، مقاومت محدودکننده، ترتیب رنگ RGB، دو RGB متناوب، LM35، LDR، نرخ چشمک متغیر و انتخاب سه LED با سه دکمه اجرا شد. نتیجه نشان داد که `pinMode` و `digitalWrite` و زمان‌بندی درست، پایهٔ کنترل خروجی‌ها است و ورودی‌های آنالوگ و دیجیتال می‌توانند رفتار مدار را تعیین کنند.

**کلمات کلیدی:** آردوینو Uno، setup، loop، digitalWrite، delay، millis، بردبورد، INPUT_PULLUP، LM35، LDR، RGB LED

## ۲. مقدمه

بورد Arduino Uno بر پایهٔ میکروکنترلر ATmega328P ساخته شده و برنامهٔ آن از دو تابع اصلی تشکیل می‌شود: `setup` که یک بار در شروع اجرا می‌شود و `loop` که پیوسته تکرار می‌گردد. پین‌های دیجیتال ۰ تا ۱۳ برای ورودی و خروجی قابل استفاده‌اند و پین ۱۳ روی بورد یک LED داخلی دارد. اتصال بورد به کامپیوتر از طریق USB انجام می‌شود و پیش از آپلود باید نوع بورد و پورت در منوی Tools انتخاب شوند.

بردبورد امکان ساخت مدار بدون لحیم‌کاری را می‌دهد. سوراخ‌های میانی به صورت ستونی و ریل‌های کناری به صورت افقی به هم متصل‌اند. LED قطب‌دار است و پایهٔ بلندتر (آند) به سمت مثبت و پایهٔ کوتاه‌تر (کاتد) از طریق مقاومت به زمین وصل می‌شود. مقاومت ۲۲۰ اهم جریان را محدود می‌کند؛ با ولتاژ حدود ۵ ولت و افت حدود ۲ ولت روی LED، جریان تقریبی (۵ − ۲) ÷ ۲۲۰ ≈ ۱۳٫۶ میلی‌آمپر است.

برای خروجی دیجیتال از `pinMode` و `digitalWrite` استفاده می‌شود و `delay` برنامه را برای مدت مشخص متوقف می‌کند. در برنامه‌های چندورودی، به جای `delay` می‌توان با `millis` زمان‌بندی کرد تا برنامه در فاصلهٔ بین رخدادها به ورودی‌ها پاسخ دهد. برای سنسورهای آنالوگ مانند LM35 و LDR از `analogRead` و برای شدت رنگ RGB از `analogWrite` و PWM استفاده شده است.

| مفهوم | توضیح کوتاه |
|---|---|
| setup | تنظیمات یک‌بارهٔ پین‌ها و سریال در شروع برنامه |
| loop | تکرار بی‌پایان دستورات اصلی برنامه |
| pinMode | تعیین ورودی یا خروجی بودن یک پین |
| digitalWrite | قرار دادن پین در حالت HIGH یا LOW |
| delay | توقف کامل برنامه برای مدت مشخص |
| متغیر | نام‌دار کردن پین و زمان‌ها برای تغییر آسان |
| بردبورد | اتصال بدون لحیم قطعات و ریل‌های تغذیه |
| INPUT_PULLUP | فعال کردن پول‌آپ داخلی و منطق فعال-پایین کلید |
| analogRead | خواندن ولتاژ ۰ تا ۵ ولت با ADC ده‌بیتی |
| analogWrite | تولید PWM برای کنترل شدت رنگ RGB |
| millis | زمان‌بندی بدون توقف برنامه |

## ۳. هدف آزمایش

- ۱. آشنایی با ساختار setup و loop و پیکربندی پین‌ها
- ۲. روشن و خاموش کردن LED با digitalWrite و تأخیر
- ۳. ساخت مدار روی بردبورد با رعایت قطبیت LED و مقاومت سری
- ۴. خواندن دکمه، LM35 و LDR و تصمیم‌گیری شرطی بر اساس آن‌ها
- ۵. کنترل RGB و زمان‌بندی بدون delay با millis

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| LED قرمز، زرد و سبز | هر کدام ۱ عدد با مقاومت ۲۲۰ اهم |
| LED RGB کاتد مشترک | ۲ عدد برای تمرین ۸ |
| مقاومت ۲۲۰ اهم | به تعداد لازم برای همهٔ LEDها |
| مقاومت ۱۰ کیلواهم | ۱ عدد برای تقسیم‌کنندهٔ LDR |
| کلید فشاری | ۳ عدد برای تمرین‌های دکمه |
| سنسور دما LM35 | ۱ عدد |
| LDR | ۱ عدد |
| بردبورد | ۱ عدد |
| سیم جامپر | به تعداد لازم |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با Virtual Terminal
- Arduino AVR Core

**مراحل اجرا:**

- ۱. اتصال بورد به کامپیوتر و انتخاب Board و Port در Arduino IDE.
- ۲. چیدن قطعات روی بردبورد و اتصال ریل‌های ۵ ولت و GND.
- ۳. قرار دادن مقاومت ۲۲۰ اهم سری با هر LED و رعایت آند و کاتد.
- ۴. اتصال کلیدها با INPUT_PULLUP و سنسورها طبق مدار هر تمرین.
- ۵. کامپایل و آپلود برنامه و باز کردن Serial Monitor یا Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۶. تغییر ورودی‌ها و ثبت رفتار LED و پیام‌های سریال؛ در تمرین‌های زمان‌بندی‌شده پاسخ‌دهی هم‌زمان بررسی شود.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: چشمک‌زدن LED روی پین ۱۳

**صورت مسئله:** یک مدار ساده طراحی کنید که یک LED را به پین ۱۳ وصل کرده و با کد آردوینو روشن و خاموش کند؛ زمان روشن و خاموش دلخواه باشد.

**مدار:** آند LED به D13 و کاتد از طریق مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab1_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك مدار ساده طراحي كنيد كه يك LED را به پين 13 آردوينو
 * متصل كرده و با استفاده از كد آردوينو آن را روشن و خاموش كنيد.
 * زمان روشن و خاموش شدن LED را به دلخواه خود تنظيم كنيد.
 *
 * سیم‌بندی:
 *   آند LED -> پین D13
 *   کاتد LED -> مقاومت 220 اهم -> GND
 *
 * زمان‌ها در دو ثابت ON_MS و OFF_MS قابل تغییرند.
 */
const uint8_t LED = 13;
const unsigned long ON_MS  = 500;   // مدت روشن بودن (میلی‌ثانیه)
const unsigned long OFF_MS = 500;   // مدت خاموش بودن (میلی‌ثانیه)

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_1: simple blink on D13"));
  Serial.print(F("on = "));  Serial.print(ON_MS);
  Serial.print(F(" ms, off = ")); Serial.print(OFF_MS);
  Serial.println(F(" ms"));
}

void loop() {
  digitalWrite(LED, HIGH);          // LED روشن
  Serial.println(F("LED ON"));
  delay(ON_MS);

  digitalWrite(LED, LOW);           // LED خاموش
  Serial.println(F("LED OFF"));
  delay(OFF_MS);
}
```

**توضیح:** در `setup` پین ۱۳ خروجی و در ابتدا LOW می‌شود. در `loop` LED روشن و پیام `LED ON` چاپ می‌شود، سپس ۵۰۰ میلی‌ثانیه تأخیر، بعد خاموشی و پیام `LED OFF` و دوباره ۵۰۰ میلی‌ثانیه تأخیر. زمان‌ها در دو ثابت `ON_MS` و `OFF_MS` قابل تغییرند.

**نتیجه:** LED با دورهٔ ۱ ثانیه (۰٫۵ ثانیه روشن و ۰٫۵ ثانیه خاموش) چشمک می‌زند. در سریال ابتدا `on = 500 ms, off = 500 ms` و سپس به تناوب `LED ON` و `LED OFF` چاپ می‌شود.

### تمرین ۲: تغییر زمان چشمک با ورودی سریال

**صورت مسئله:** LED را به پین ۹ وصل کنید و زمان روشن و خاموش شدن آن را از طریق پورت سریال تغییر دهید.

**مدار:** آند LED به D9 و کاتد از طریق مقاومت ۲۲۰ اهم به GND؛ ارتباط سریال با نرخ ۹۶۰۰ باد.

```cpp
/*
 * lab1_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه يك LED را به پين 9 آردوينو متصل كرده
 * و زمان روشن و خاموش شدن LED را به صورت متغير تغيير دهيد. با استفاده
 * از ورودي سريال، زمان روشن و خاموش بودن LED را از طريق پورت سريال
 * تغيير دهيد.
 *
 * سیم‌بندی:
 *   آند LED -> پین D9
 *   کاتد LED -> مقاومت 220 اهم -> GND
 *
 * قالب دستور سریال:  on,off   (میلی‌ثانیه)
 * مثال: 200,800  → 200 ms روشن، 800 ms خاموش
 * بازه مجاز هر مقدار: 50 تا 10000 میلی‌ثانیه
 */
const uint8_t LED = 9;
const unsigned long MIN_MS = 50, MAX_MS = 10000;

unsigned long onMs = 500, offMs = 500;
unsigned long lastChange = 0;
bool ledOn = false;
String rx;

void applyCommand(const String &cmd) {
  int comma = cmd.indexOf(',');
  if (comma < 0) {
    Serial.println(F("format: on,off  e.g. 200,800"));
    return;
  }
  long a = cmd.substring(0, comma).toInt();
  long b = cmd.substring(comma + 1).toInt();
  if (a < (long)MIN_MS || a > (long)MAX_MS || b < (long)MIN_MS || b > (long)MAX_MS) {
    Serial.print(F("out of range: ")); Serial.print(MIN_MS);
    Serial.print(F("..")); Serial.println(MAX_MS);
    return;
  }
  onMs = (unsigned long)a;
  offMs = (unsigned long)b;
  Serial.print(F("new timing: on=")); Serial.print(onMs);
  Serial.print(F(" ms, off=")); Serial.print(offMs);
  Serial.println(F(" ms"));
}

bool pollCommand(String &out) {           // خواندن غیرمسدودکننده یک خط
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) { out = rx; rx = ""; return true; }
    } else if (rx.length() < 32) {
      rx += c;
    }
  }
  return false;
}

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_2: serial-controlled blink on D9"));
  Serial.println(F("send: on,off  (ms) e.g. 200,800"));
}

void loop() {
  String cmd;
  if (pollCommand(cmd)) applyCommand(cmd);

  unsigned long interval = ledOn ? onMs : offMs;
  if (millis() - lastChange >= interval) {   // زمان‌بندی بدون توقف پردازش
    lastChange = millis();
    ledOn = !ledOn;
    digitalWrite(LED, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? F("LED ON") : F("LED OFF"));
  }
}
```

**توضیح:** فرمان سریال به قالب `on,off` و بر حسب میلی‌ثانیه خوانده می‌شود و هر مقدار باید بین ۵۰ تا ۱۰۰۰۰ باشد. زمان‌بندی با `millis` انجام می‌شود و خواندن سریال غیرمسدودکننده است؛ بنابراین LED در فاصلهٔ دریافت فرمان هم به کار خود ادامه می‌دهد. مقادیر پیش‌فرض ۵۰۰ و ۵۰۰ هستند.

**نتیجه:** با ارسال `200,800`، LED ۲۰۰ میلی‌ثانیه روشن و ۸۰۰ میلی‌ثانیه خاموش می‌شود و پیام `new timing: on=200 ms, off=800 ms` چاپ می‌گردد. ورودی بدون کاما پیام `format: on,off  e.g. 200,800` و مقدار خارج از بازه پیام `out of range: 50..10000` می‌دهد. تا رسیدن فرمان جدید، زمان‌بندی قبلی ادامه دارد.

### تمرین ۳: روشن شدن LED با نگه داشتن دکمه

**صورت مسئله:** یک دکمه را به پین ۲ وصل کنید؛ با فشردن دکمه LED روشن و با رها کردن آن خاموش شود.

**مدار:** کلید بین D2 و GND با INPUT_PULLUP؛ آند LED به D9 و کاتد با مقاومت ۲۲۰ اهم به GND.

```cpp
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
```

**توضیح:** پین کلید با پول‌آپ داخلی HIGH است و فشردن آن را LOW می‌کند. در هر دور حلقه، وضعیت کلید خوانده و مستقیماً به LED اعمال می‌شود. یک تأخیر ۵۰ میلی‌ثانیه‌ای حجم چاپ و اثر نویز تماس را کم می‌کند.

**نتیجه:** با نگه داشتن کلید، LED روشن و پیام `button pressed  -> LED ON` چاپ می‌شود؛ با رها کردن، LED خاموش و `button released -> LED OFF` می‌آید. چون چاپ هر ۵۰ میلی‌ثانیه تکرار می‌شود، در مدت نگه داشتن چند خط تکراری دیده می‌شود.

### تمرین ۴: دو LED نمایش وضعیت روشن و خاموش

**صورت مسئله:** دو LED برای نمایش وضعیت روشن و خاموش بسازید؛ هر بار که دکمه فشرده می‌شود وضعیت بین روشن و خاموش تغییر کند.

**مدار:** کلید بین D2 و GND با INPUT_PULLUP؛ LED سبز (وضعیت روشن) به D10 و LED قرمز (وضعیت خاموش) به D9، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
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
```

**توضیح:** متغیر `systemOn` وضعیت را نگه می‌دارد و در ابتدا خاموش است. فقط لبهٔ فشردن با مقایسهٔ وضعیت فعلی و قبلی تشخیص داده می‌شود؛ بنابراین نگه داشتن کلید وضعیت را چند بار عوض نمی‌کند. تابع `showState` یکی از دو LED را روشن و وضعیت را چاپ می‌کند.

**نتیجه:** در شروع LED قرمز روشن و `state = OFF (red LED)` چاپ می‌شود. با هر فشار، وضعیت به ON می‌رود، LED سبز روشن و قرمز خاموش می‌شود و `state = ON (green LED)` می‌آید؛ فشار بعدی دوباره OFF می‌کند.

### تمرین ۵: چشمک تناوبی دو LED هر یک ثانیه

**صورت مسئله:** دو LED به طور متناوب روشن و خاموش شوند؛ مدت روشن بودن هر LED یک ثانیه باشد.

**مدار:** LED1 به D9 و LED2 به D10، هر کدام با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab1_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري بسازيد كه در آن دو LED به طور متناوب روشن و خاموش
 * شوند (يكي روشن و ديگري خاموش و بالعكس). مدت زمان روشن بودن هر LED را
 * 1 ثانيه در نظر بگيريد.
 *
 * سیم‌بندی:
 *   LED1: D9  -> مقاومت 220 اهم -> GND
 *   LED2: D10 -> مقاومت 220 اهم -> GND
 *
 * هر ثانیه وضعیت هر دو LED معکوس می‌شود؛ بنابراین همیشه یکی روشن و
 * دیگری خاموش است.
 */
const uint8_t LED1 = 9;
const uint8_t LED2 = 10;
const unsigned long PERIOD_MS = 1000;

unsigned long lastToggle = 0;
bool phase = false;

void applyPhase() {
  digitalWrite(LED1, phase ? HIGH : LOW);
  digitalWrite(LED2, phase ? LOW  : HIGH);
  Serial.print(F("phase "));
  Serial.print(phase ? 1 : 0);
  Serial.print(F(": LED1="));
  Serial.print(phase ? F("ON") : F("OFF"));
  Serial.print(F("  LED2="));
  Serial.println(phase ? F("OFF") : F("ON"));
}

void setup() {
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab1_5: two LEDs alternate every 1 s"));
  applyPhase();
}

void loop() {
  if (millis() - lastToggle >= PERIOD_MS) {
    lastToggle = millis();
    phase = !phase;
    applyPhase();
  }
}
```

**توضیح:** تابع `applyPhase` همیشه یکی از دو LED را روشن و دیگری را خاموش می‌کند. در `setup` فاز صفر اعمال می‌شود و در `loop` با `millis` هر ۱۰۰۰ میلی‌ثانیه فاز معکوس می‌گردد. وضعیت هر دو LED و شمارهٔ فاز در سریال چاپ می‌شود.

**نتیجه:** در شروع `phase 0: LED1=OFF  LED2=ON` دیده می‌شود. پس از یک ثانیه `phase 1: LED1=ON  LED2=OFF` و سپس دوباره فاز صفر می‌آید. در تمام مدت دقیقاً یکی از دو LED روشن است و دورهٔ کامل ۲ ثانیه است.

### تمرین ۶: روشن بودن دوثانیه‌ای LED با مقاومت ۲۲۰ اهم

**صورت مسئله:** مداری با یک LED و مقاومت ۲۲۰ اهم برای محافظت بسازید؛ LED به مدت ۲ ثانیه روشن و سپس خاموش شود.

**مدار:** آند LED به D9 و کاتد از طریق مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab1_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه از يك LED و مقاومت 220 Ω براي محافظت
 * از LED استفاده كند. كد آردوينو را طوري بنويسيد كه LED به مدت 2 ثانيه
 * روشن باشد و سپس خاموش شود.
 *
 * سیم‌بندی:
 *   آند LED -> پین D9
 *   کاتد LED -> مقاومت 220 اهم -> GND
 *
 * نقش مقاومت: محدود کردن جریان LED. بدون آن، جریان از پین آردوینو
 * بیشتر از حد مجاز می‌شود و LED یا پین آسیب می‌بیند.
 * جریان تقریبی: (5 − 2) ÷ 220 ≈ 13.6 میلی‌آمپر.
 */
const uint8_t LED = 9;
const unsigned long ON_MS  = 2000;   // 2 ثانیه روشن
const unsigned long OFF_MS = 1000;   // 1 ثانیه خاموش بین تکرارها

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_6: LED on for 2 s with 220 ohm series resistor"));
}

void loop() {
  digitalWrite(LED, HIGH);
  Serial.println(F("LED ON  (2 s)"));
  delay(ON_MS);

  digitalWrite(LED, LOW);
  Serial.println(F("LED OFF"));
  delay(OFF_MS);
}
```

**توضیح:** مقاومت سری جریان LED را محدود می‌کند. در `loop` LED دو ثانیه روشن می‌ماند، پیام `LED ON  (2 s)` چاپ می‌شود، سپس خاموش و یک ثانیه خاموش می‌ماند. این چرخه بی‌پایان تکرار می‌شود.

**نتیجه:** LED ۲ ثانیه روشن و ۱ ثانیه خاموش است؛ دورهٔ کامل ۳ ثانیه. جریان تقریبی LED با مقاومت ۲۲۰ اهم حدود ۱۳٫۶ میلی‌آمپر است و در محدودهٔ مجاز پین قرار دارد.

### تمرین ۷: نمایش ترتیب رنگ‌های RGB

**صورت مسئله:** یک LED RGB به آردوینو وصل کنید و رنگ‌های مختلف را کنترل کنید؛ ابتدا قرمز، سپس سبز و سپس آبی.

**مدار:** RGB کاتد مشترک: R به D3، G به D5 و B به D6، هر کدام با مقاومت ۲۲۰ اهم؛ کاتد مشترک به GND. ⚠️ نمونهٔ جزوه پین‌های ۹، ۱۰ و ۱۱ را آورده، اما کد از ۳، ۵ و ۶ استفاده می‌کند؛ سیم‌بندی کد ملاک است.

```cpp
/*
 * lab1_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك RGB LED به آردوينو وصل كنيد و با استفاده از پين‌هاي
 * مناسب، رنگ‌هاي مختلف LED را كنترل كنيد. براي مثال، ابتدا LED را قرمز،
 * سپس سبز و سپس آبي كنيد.
 *
 * سیم‌بندی (LED RGB کاتد مشترک):
 *   R -> پین D3 با مقاومت 220 اهم
 *   G -> پین D5 با مقاومت 220 اهم
 *   B -> پین D6 با مقاومت 220 اهم
 *   کاتد مشترک -> GND
 *
 * هر رنگ حدود 1 ثانیه نمایش داده می‌شود؛ ترتیب: قرمز، سبز، آبی.
 */
const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b, const __FlashStringHelper *name) {
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
  Serial.print(F("color: "));
  Serial.print(name);
  Serial.print(F("  (R=")); Serial.print(r);
  Serial.print(F(" G="));   Serial.print(g);
  Serial.print(F(" B="));   Serial.print(b);
  Serial.println(F(")"));
}

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  analogWrite(R, 0);
  analogWrite(G, 0);
  analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab1_7: RGB LED sequence red -> green -> blue"));
}

void loop() {
  showColor(255, 0, 0, F("RED"));
  delay(1000);

  showColor(0, 255, 0, F("GREEN"));
  delay(1000);

  showColor(0, 0, 255, F("BLUE"));
  delay(1000);

  showColor(0, 0, 0, F("OFF"));
  delay(500);
}
```

**توضیح:** تابع `showColor` سه مقدار PWM را با `analogWrite` اعمال می‌کند و مقادیر را در سریال چاپ می‌کند. ترتیب اجرا قرمز، سبز و آبی است و هر رنگ ۱۰۰۰ میلی‌ثانیه نمایش داده می‌شود؛ در پایان ۵۰۰ میلی‌ثانیه خاموشی و سپس تکرار.

**نتیجه:** رنگ‌ها به ترتیب قرمز با `R=255 G=0 B=0`، سبز با `R=0 G=255 B=0` و آبی با `R=0 G=0 B=255` هر یک ۱ ثانیه نمایش داده می‌شوند؛ سپس LED ۰٫۵ ثانیه خاموش می‌ماند و چرخه از قرمز تکرار می‌شود. دورهٔ کامل ۳٫۵ ثانیه است.

### تمرین ۸: چشمک تناوبی دو LED RGB

**صورت مسئله:** دو LED RGB طراحی کنید که به طور متناوب چشمک بزنند؛ یکی قرمز و دیگری سبز، با زمان روشن بودن جداگانه.

**مدار:** RGB1: R به D3، G به D5 و B به D6. RGB2: R به D9، G به D10 و B به D11. هر کانال با مقاومت ۲۲۰ اهم و کاتدها به GND.

```cpp
/*
 * lab1_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه دو RGB LED در آن به طور متناوب چشمك
 * بزنند (يكي قرمز و ديگري سبز). زمان روشن بودن هر LED را به طور جداگانه
 * تنظيم كنيد.
 *
 * سیم‌بندی (هر دو کاتد مشترک):
 *   RGB شماره ۱: R->D3 ، G->D5 ، B->D6  (هر کدام 220 اهم)
 *   RGB شماره ۲: R->D9 ، G->D10 ، B->D11 (هر کدام 220 اهم)
 *   کاتد مشترک هر دو -> GND
 *
 * RGBLU1 قرمز و RGBLU2 سبز است و به طور متناوب روشن می‌شوند. مدت روشن بودن
 * هر کدام در ثابت‌های TIME1_MS و TIME2_MS جداگانه تنظیم می‌شود.
 */
const uint8_t RED1 = 3, GRN1 = 5,  BLU1 = 6;
const uint8_t RED2 = 9, GRN2 = 10, BLU2 = 11;

const unsigned long TIME1_MS = 700;    // مدت روشن بودن RGBLU1 (قرمز)
const unsigned long TIME2_MS = 1300;   // مدت روشن بودن RGBLU2 (سبز)

unsigned long lastSwitch = 0;
bool firstActive = true;

void rgb1(bool on) {
  analogWrite(RED1, on ? 255 : 0);
  analogWrite(GRN1, 0);
  analogWrite(BLU1, 0);
}
void rgb2(bool on) {
  analogWrite(RED2, 0);
  analogWrite(GRN2, on ? 255 : 0);
  analogWrite(BLU2, 0);
}

void setup() {
  pinMode(RED1, OUTPUT); pinMode(GRN1, OUTPUT); pinMode(BLU1, OUTPUT);
  pinMode(RED2, OUTPUT); pinMode(GRN2, OUTPUT); pinMode(BLU2, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab1_8: two RGB LEDs blink alternately"));
  Serial.print(F("time1 = ")); Serial.print(TIME1_MS);
  Serial.print(F(" ms, time2 = ")); Serial.print(TIME2_MS);
  Serial.println(F(" ms"));
  rgb1(true);
  rgb2(false);
}

void loop() {
  unsigned long interval = firstActive ? TIME1_MS : TIME2_MS;

  if (millis() - lastSwitch >= interval) {
    lastSwitch = millis();
    firstActive = !firstActive;

    rgb1(firstActive);
    rgb2(!firstActive);

    Serial.println(firstActive ? F("RGBLU1 red ON, RGBLU2 green OFF")
                               : F("RGBLU1 red OFF, RGBLU2 green ON"));
  }
}
```

**توضیح:** دو تابع `rgb1` و `rgb2` فقط رنگ مورد نظر را روشن می‌کنند. مدت روشن بودن RGB1 برابر ۷۰۰ و RGB2 برابر ۱۳۰۰ میلی‌ثانیه است. با `millis` در پایان هر بازه، فعال بودن دو RGB جابه‌جا می‌شود و پیام وضعیت چاپ می‌گردد.

**نتیجه:** در شروع RGB1 قرمز روشن است. پس از ۷۰۰ میلی‌ثانیه RGB1 خاموش و RGB2 سبز روشن می‌شود و پیام `RGBLU1 red OFF, RGBLU2 green ON` چاپ می‌گردد؛ پس از ۱۳۰۰ میلی‌ثانیه پیام `RGBLU1 red ON, RGBLU2 green OFF` می‌آید و تناوب ادامه می‌یابد. در هر لحظه فقط یکی از دو RGB روشن است و دورهٔ کامل ۲ ثانیه است.

### تمرین ۹: تغییر رنگ LED با دمای LM35

**صورت مسئله:** یک سنسور دما مانند LM35 وصل کنید؛ وقتی دما بالای ۳۰ درجه شد LED قرمز و در غیر این صورت LED سبز روشن باشد.

**مدار:** LM35: پایهٔ مثبت به ۵ ولت، خروجی به A2 و زمین به GND. LED قرمز به D9 و LED سبز به D10، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab1_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك سنسور دما (مثل LM35) به آردوينو وصل كنيد و برنامه
 * بنويسيد كه وقتي دماي محيط بالاتر از 30 درجه سلسيوس شد، LED قرمز روشن
 * شود و در غير اين صورت، LED سبز روشن باشد.
 *
 * سیم‌بندی:
 *   LM35: پایه ۱ (V+) -> 5V ، پایه ۲ (Vout) -> A2 ، پایه ۳ (GND) -> GND
 *   LED قرمز: D9 -> مقاومت 220 اهم -> GND
 *   LED سبز : D10 -> مقاومت 220 اهم -> GND
 *
 * LM35 خروجی خطی 10 میلی‌ولت بر درجه دارد (بدون آفست):
 *   T(°C) = Vout × 100
 */
const uint8_t SENSOR = A2;
const uint8_t RED = 9;
const uint8_t GREEN = 10;
const double LIMIT_C = 30.0;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  digitalWrite(RED, LOW);
  digitalWrite(GREEN, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_9: LM35 on A2, red LED above 30 C"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double volts = raw * 5.0 / 1023.0;
  double tempC = volts * 100.0;          // تبدیل LM35
  bool hot = (tempC > LIMIT_C);

  digitalWrite(RED,   hot ? HIGH : LOW);
  digitalWrite(GREEN, hot ? LOW  : HIGH);

  Serial.print(F("LM35 ADC=")); Serial.print(raw);
  Serial.print(F("  V="));      Serial.print(volts, 3);
  Serial.print(F("  T="));      Serial.print(tempC, 1);
  Serial.print(F(" C -> "));
  Serial.println(hot ? F("RED LED (hot)") : F("GREEN LED (normal)"));
  delay(300);
}
```

**توضیح:** ولتاژ LM35 با `raw × 5.0 / 1023.0` محاسبه و با ضریب ۱۰۰ به دما تبدیل می‌شود، چون این سنسور ۱۰ میلی‌ولت بر درجه خروجی می‌دهد. شرط `tempC > 30` بین دو LED انتخاب می‌کند و مقدار ADC، ولتاژ و دما هر ۳۰۰ میلی‌ثانیه چاپ می‌شود.

**نتیجه:** برای دمای ۲۵ درجه (ADC حدود ۵۱ و ولتاژ ۰٫۲۵۰) LED سبز و پیام `GREEN LED (normal)` چاپ می‌شود. برای ۳۵ درجه (ADC حدود ۷۲ و ولتاژ ۰٫۳۵۰) LED قرمز و `RED LED (hot)` می‌آید. آستانه حدود ADC ۶۲ است: ADC ۶۱ حدود ۲۹٫۸ درجه (سبز) و ADC ۶۲ حدود ۳۰٫۳ درجه (قرمز) است.

### تمرین ۱۰: روشن شدن LED در نور کم با LDR

**صورت مسئله:** یک سنسور نور مانند LDR وصل کنید؛ در نور کم LED روشن و در نور زیاد خاموش شود.

**مدار:** LDR بین ۵ ولت و A1 و مقاومت ۱۰ کیلواهم بین A1 و GND؛ LED از D9 با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab1_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: يك سنسور نور (مثل LDR) به آردوينو وصل كنيد و برنامه
 * بنويسيد كه در صورت كم بودن نور محيط، LED روشن شود و در صورت زياد بودن
 * نور، LED خاموش شود.
 *
 * سیم‌بندی (تقسیم‌کننده ولتاژ):
 *   LDR بین 5V و A1
 *   مقاومت 10 کیلواهم بین A1 و GND
 *   LED: D9 -> مقاومت 220 اهم -> GND
 *
 * در تاریکی مقاومت LDR زیاد می‌شود، بنابراین ولتاژ A1 و مقدار ADC کم
 * می‌شود. آستانه پیش‌فرض 400 است و باید برای محیط کالیبره شود.
 */
const uint8_t LDR = A1;
const uint8_t LED = 9;
const int DARK_THRESHOLD = 400;    // ADC کمتر از این مقدار = نور کم

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_10: LDR night light on D9"));
  Serial.print(F("dark threshold ADC < "));
  Serial.println(DARK_THRESHOLD);
}

void loop() {
  int light = analogRead(LDR);
  bool dark = (light < DARK_THRESHOLD);

  digitalWrite(LED, dark ? HIGH : LOW);

  Serial.print(F("light ADC=")); Serial.print(light);
  Serial.print(F(" -> LED ")); Serial.println(dark ? F("ON (dark)") : F("OFF (bright)"));
  delay(200);
}
```

**توضیح:** LDR و مقاومت ۱۰ کیلواهم یک تقسیم‌کنندهٔ ولتاژ می‌سازند. در تاریکی مقاومت LDR زیاد می‌شود، ولتاژ A1 کم می‌شود و مقدار ADC پایین می‌آید. شرط `light < 400` LED را روشن می‌کند و مقدار نور هر ۲۰۰ میلی‌ثانیه چاپ می‌شود.

**نتیجه:** برای ADC ۳۹۹ LED روشن و پیام `LED ON (dark)` چاپ می‌شود؛ برای ADC ۴۰۰ LED خاموش و `LED OFF (bright)` می‌آید. بنابراین در نور کم LED روشن و در نور کافی خاموش است.

### تمرین ۱۱: چشمک با نرخ متغیر ۵۰۰ تا ۳۰۰۰ میلی‌ثانیه

**صورت مسئله:** مداری طراحی کنید که LED با سرعت متغیر از ۵۰۰ میلی‌ثانیه تا ۳ ثانیه چشمک بزند؛ زمان تأخیر از ورودی سریال گرفته شود.

**مدار:** آند LED به D9 و کاتد از طریق مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab1_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداري طراحي كنيد كه LED با سرعت متغير (از 500 ميلي‌ثانيه
 * تا 3 ثانيه) چشمك بزند. براي تغيير سرعت چشمك زدن، از ورودي سريال
 * استفاده كنيد تا زمان تأخير را وارد كنيد.
 *
 * سیم‌بندی:
 *   آند LED -> D9 ، کاتد -> مقاومت 220 اهم -> GND
 *
 * ورودی سریال: یک عدد بر حسب میلی‌ثانیه (نیم‌دوره چشمک).
 * مقادیر خارج از بازه ۵۰۰ تا ۳۰۰۰ به نزدیک‌ترین مرز محدود می‌شوند.
 */
const uint8_t LED = 9;
const unsigned long MIN_MS = 500, MAX_MS = 3000;

unsigned long interval = 500;
unsigned long lastToggle = 0;
bool ledOn = false;
String rx;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab1_11: variable blink rate, send 500..3000 ms"));
}

void loop() {
  while (Serial.available()) {              // خواندن بدون توقف چشمک
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      if (rx.length()) {
        long v = rx.toInt();
        if (v < (long)MIN_MS) v = (long)MIN_MS;
        if (v > (long)MAX_MS) v = (long)MAX_MS;
        interval = (unsigned long)v;
        Serial.print(F("new interval = ")); Serial.print(interval);
        Serial.println(F(" ms"));
        rx = "";
      }
    } else if (rx.length() < 16) {
      rx += c;
    }
  }

  if (millis() - lastToggle >= interval) {
    lastToggle = millis();
    ledOn = !ledOn;
    digitalWrite(LED, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? F("LED ON") : F("LED OFF"));
  }
}
```

**توضیح:** عدد دریافتی از سریال نیم‌دورهٔ چشمک است و به بازهٔ ۵۰۰ تا ۳۰۰۰ محدود می‌شود؛ مقدار کمتر از ۵۰۰ به ۵۰۰ و بیشتر از ۳۰۰۰ به ۳۰۰۰ تغییر می‌کند. زمان‌بندی با `millis` انجام می‌شود و خواندن سریال برنامه را متوقف نمی‌کند.

**نتیجه:** با ارسال `2000`، وضعیت LED هر ۲ ثانیه عوض می‌شود (دورهٔ کامل ۴ ثانیه) و `new interval = 2000 ms` چاپ می‌گردد. ارسال `100` به ۵۰۰ و ارسال `5000` به ۳۰۰۰ محدود می‌شود. مقدار پیش‌فرض ۵۰۰ میلی‌ثانیه است که دورهٔ ۱ ثانیه می‌دهد.

### تمرین ۱۲: انتخاب یکی از سه LED با سه دکمه

**صورت مسئله:** سه دکمه وصل کنید؛ با فشردن هر دکمه یک LED مختلف روشن شود: دکمهٔ اول قرمز، دوم سبز و سوم آبی.

**مدار:** دکمه‌ها به D2، D4 و D7 و هر کدام بین پین و GND با INPUT_PULLUP؛ LED قرمز به D9، سبز به D10 و آبی به D11، هر کدام با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab1_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: سه دكمه به آردوينو متصل كنيد و برنامه بنويسيد كه با فشردن
 * هر دكمه، يك LED مختلف روشن شود (براي مثال دكمه اول LED قرمز، دكمه دوم
 * LED سبز، دكمه سوم LED آبي را روشن كند).
 *
 * سیم‌بندی:
 *   دکمه ۱ (قرمز): D2 -> GND   (INPUT_PULLUP)
 *   دکمه ۲ (سبز) : D4 -> GND   (INPUT_PULLUP)
 *   دکمه ۳ (آبی) : D7 -> GND   (INPUT_PULLUP)
 *   LED قرمز: D9  -> مقاومت 220 اهم -> GND
 *   LED سبز : D10 -> مقاومت 220 اهم -> GND
 *   LED آبی : D11 -> مقاومت 220 اهم -> GND
 *
 * رفتار: هر دکمه LED خودش را روشن و دو LED دیگر را خاموش می‌کند
 * (انتخاب انحصاری). وضعیت در سریال چاپ می‌شود.
 */
const uint8_t BTN[3] = {2, 4, 7};
const uint8_t LED[3] = {9, 10, 11};
const char *NAMES[3] = {"RED", "GREEN", "BLUE"};

int active = -1;                 // -1 یعنی همه خاموش
bool lastBtn[3] = {false, false, false};

void apply() {
  for (uint8_t i = 0; i < 3; i++) {
    digitalWrite(LED[i], (i == active) ? HIGH : LOW);
  }
  if (active < 0) {
    Serial.println(F("all LEDs OFF"));
  } else {
    Serial.print(F("selected: "));
    Serial.println(NAMES[active]);
  }
}

void setup() {
  for (uint8_t i = 0; i < 3; i++) {
    pinMode(BTN[i], INPUT_PULLUP);
    pinMode(LED[i], OUTPUT);
    digitalWrite(LED[i], LOW);
  }
  Serial.begin(9600);
  Serial.println(F("lab1_12: three buttons select one of three LEDs"));
  apply();
}

void loop() {
  for (uint8_t i = 0; i < 3; i++) {
    bool now = (digitalRead(BTN[i]) == LOW);
    if (now && !lastBtn[i]) {          // لبه فشردن
      active = (active == (int)i) ? -1 : (int)i;   // فشار دوباره = خاموش
      apply();
      delay(25);                       // debounce
    }
    lastBtn[i] = now;
  }
}
```

**توضیح:** برای هر دکمه فقط لبهٔ فشردن تشخیص داده می‌شود و شمارهٔ LED فعال در متغیر `active` نگه داشته می‌شود. تابع `apply` فقط LED انتخاب‌شده را روشن می‌کند. فشار دوبارهٔ همان دکمه مقدار را به ۱− برمی‌گرداند و همهٔ LEDها خاموش می‌شوند. تأخیر ۲۵ میلی‌ثانیه برای حذف لرزش است.

**نتیجه:** فشار دکمهٔ اول LED قرمز و پیام `selected: RED`، دکمهٔ دوم سبز و `selected: GREEN` و دکمهٔ سوم آبی و `selected: BLUE` می‌دهد. فشار دوبارهٔ همان دکمه همه را خاموش و `all LEDs OFF` چاپ می‌کند. در هر لحظه حداکثر یک LED روشن است.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | چشمک‌زدن LED روی پین ۱۳ | چشمک ۰٫۵ ثانیه‌ای روی پین ۱۳ |
| ۲ | تغییر زمان چشمک با ورودی سریال | تنظیم زمان روشن/خاموش با فرمان on,off |
| ۳ | روشن شدن LED با نگه داشتن دکمه | روشن با فشار و خاموش با رها کردن کلید |
| ۴ | دو LED نمایش وضعیت روشن و خاموش | تغییر وضعیت با هر فشار و نمایش با دو LED |
| ۵ | چشمک تناوبی دو LED هر یک ثانیه | تناوب یک‌ثانیه‌ای دو LED با millis |
| ۶ | روشن بودن دوثانیه‌ای LED با مقاومت ۲۲۰ اهم | روشن ۲ ثانیه و خاموش ۱ ثانیه با مقاومت ۲۲۰ اهم |
| ۷ | نمایش ترتیب رنگ‌های RGB | ترتیب قرمز، سبز و آبی هر یک ۱ ثانیه |
| ۸ | چشمک تناوبی دو LED RGB | قرمز ۷۰۰ و سبز ۱۳۰۰ میلی‌ثانیه به تناوب |
| ۹ | تغییر رنگ LED با دمای LM35 | قرمز بالای ۳۰ درجه و سبز در غیر آن |
| ۱۰ | روشن شدن LED در نور کم با LDR | LED روشن زیر آستانهٔ ADC 400 |
| ۱۱ | چشمک با نرخ متغیر ۵۰۰ تا ۳۰۰۰ میلی‌ثانیه | نیم‌دورهٔ ۵۰۰ تا ۳۰۰۰ میلی‌ثانیه از سریال |
| ۱۲ | انتخاب یکی از سه LED با سه دکمه | انتخاب انحصاری قرمز، سبز یا آبی با سه دکمه |

## ۷. تحلیل

در تمرین‌های ۱، ۶ و ۷ از `delay` استفاده شده و در طول تأخیر برنامه هیچ ورودی‌ای را نمی‌خواند؛ در تمرین‌های ۲، ۵، ۸ و ۱۱ زمان‌بندی با `millis` انجام شده و پاسخ‌دهی به سریال حفظ می‌شود. همین تفاوت، دلیل اصلی انتخاب روش زمان‌بندی در هر تمرین است.

کلیدها با `INPUT_PULLUP` فعال-پایین هستند؛ در تمرین ۴ و ۱۲ فقط لبهٔ فشردن با مقایسهٔ وضعیت فعلی و قبلی تشخیص داده می‌شود تا نگه داشتن کلید وضعیت را چند بار عوض نکند. تأخیر ۲۵ تا ۵۰ میلی‌ثانیه برای حذف لرزش تماس کافی است.

LM35 خروجی خطی ۱۰ میلی‌ولت بر درجه دارد و کد `T = V × 100` را به کار می‌برد. هر پلهٔ ADC حدود ۴٫۸۹ میلی‌ولت یعنی حدود ۰٫۴۹ درجه است؛ بنابراین آستانهٔ ۳۰ درجه در ADC حدود ۶۲ قرار می‌گیرد: ADC ۶۱ حدود ۲۹٫۸ و ADC ۶۲ حدود ۳۰٫۳ درجه می‌شود.

در تقسیم‌کنندهٔ LDR، مقاومت LDR در تاریکی زیاد و ولتاژ A1 کم می‌شود؛ بنابراین شرط `light < 400` با تاریکی هم‌خوان است. این آستانه به مشخصات LDR و مقاومت ثابت وابسته است و باید برای محیط کالیبره شود.

RGB کاتد مشترک با سه مقاومت جدا سری می‌شود؛ استفاده از یک مقاومت مشترک جریان سه کانال را به هم وابسته می‌کند و رنگ سفید را خراب می‌کند. استفاده از پین‌های PWM برای هر کانال، ترکیب رنگ نرم‌تری می‌دهد.

## ۸. نتیجه‌گیری

در این آزمایش، ساختار پایهٔ برنامهٔ آردوینو و طراحی مدار روی بردبورد تمرین شد. دوازده برنامه از چشمک سادهٔ LED تا کنترل دکمه، RGB، LM35 و LDR اجرا شد و رفتار خروجی‌ها با منطق برنامه مطابقت داشت. نکتهٔ کلیدی، انتخاب بین `delay` و `millis` و رعایت قطبیت و مقاومت سری در سخت‌افزار است.

## ۹. پیشنهادات

- ۱. برای پروژه‌های چندورودی از `millis` به جای `delay` استفاده شود تا برنامه پاسخ‌گو بماند.
- ۲. آستانه‌های LDR و LM35 با اندازه‌گیری واقعی کالیبره و برای کاهش نویز میانگین‌گیری شوند.
- ۳. برای هر کانال RGB مقاومت جداگانه و برای کل پین‌ها محدودیت جریان بورد در نظر گرفته شود.
- ۴. برای کلیدها فیلتر نرم‌افزاری یا خازن کوچک اضافه شود تا لرزش تماس اثر نکند.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ اول: معرفی میکروکنترلر آردوینو و طراحی مدار روی بردبورد، ۱۸ آذر ۱۴۰۵.
- ۲. Arduino Reference: pinMode, digitalWrite, delay, millis, analogRead, analogWrite (arduino.cc).
- ۳. Microchip ATmega328P Datasheet.
- ۴. Texas Instruments LM35 Datasheet.
