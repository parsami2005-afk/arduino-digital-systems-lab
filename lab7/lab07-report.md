# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۷: استفاده از حلقهٔ while در آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | استفاده از حلقهٔ while در آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۱۹ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: چشمک با تعداد دریافتی از سریال
- ۵.۲. تمرین ۲: پنج دورهٔ روشن و خاموش
- ۵.۳. تمرین ۳: توقف برنامه تا فشرده شدن دکمه
- ۵.۴. تمرین ۴: شمارش چشمک‌ها در حلقه
- ۵.۵. تمرین ۵: چشمک یکی‌درمیان دو LED
- ۵.۶. تمرین ۶: قفل برنامه تا فشار دکمه
- ۵.۷. تمرین ۷: خواندن عدد با while و نمایش تعداد
- ۵.۸. تمرین ۸: مدیریت پنج ثانیه روشن و پنج ثانیه خاموش
- ۵.۹. تمرین ۹: اجرای ضربان تا تغییر وضعیت دکمه
- ۵.۱۰. تمرین ۱۰: مدت روشن بودن از سریال در ده دوره
- ۵.۱۱. تمرین ۱۱: کنترل تعداد پالس در هر دورهٔ دوثانیه‌ای
- ۵.۱۲. تمرین ۱۲: روشن شدن دوثانیه‌ای با فشار دکمه
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، حلقهٔ `while` برای تکرار چشمک LED، شمارش دفعات، انتظار برای دکمه و مدیریت زمان به کار رفت. دوازده برنامه نوشته شد که در آن‌ها تعداد چشمک از سریال یا از یک مقدار ثابت گرفته می‌شود و در چند تمرین، دکمه فشاری با مقاومت داخلی پول‌آپ نقش توقف و ادامه را دارد. همهٔ برنامه‌ها روی Arduino Uno کامپایل و در Proteus اجرا شدند و توالی چشمک‌ها و متن‌های سریال مطابق انتظار بود.

**کلمات کلیدی:** حلقهٔ while، شمارنده، دکمه فشاری، INPUT_PULLUP، millis، چشمک LED

## ۲. مقدمه

حلقهٔ `while` تا زمانی که شرط داخل پرانتز درست باشد، بدنهٔ خود را تکرار می‌کند. برخلاف `for` که معمولاً برای تعداد مشخصی تکرار به کار می‌رود، `while` زمانی مناسب است که پایان تکرار به یک شرط وابسته باشد؛ مثلاً رسیدن شمارنده به یک مقدار، فشرده شدن دکمه یا گذشت زمان. اگر شرط هرگز غلط نشود، حلقه بی‌پایان می‌شود؛ بنابراین در هر تکرار باید چیزی تغییر کند.

در این آزمایش دو الگوی رایج دیده می‌شود: الگوی شمارنده مانند `while (i < n) { ...; i++; }` و الگوی انتظار مانند `while (digitalRead(BUTTON) == HIGH) { }` که تا فشرده شدن کلید ادامه دارد. برای دکمه از `INPUT_PULLUP` استفاده شده است؛ بنابراین حالت رهاشده HIGH و حالت فشرده LOW است.

مدیریت زمان در تمرین‌های ۸، ۹، ۱۱ و ۱۲ با `millis()` انجام می‌شود. `millis()` زمان سپری‌شده از شروع برنامه را بر حسب میلی‌ثانیه برمی‌گرداند و برخلاف `delay` اجازه می‌دهد شرط پایان حلقه بر زمان استوار باشد.

| مفهوم | توضیح کوتاه |
|---|---|
| while (condition) | تکرار بدنه تا زمانی که شرط درست باشد |
| شمارنده | متغیری که در هر تکرار تغییر می‌کند تا شرط پایان برقرار شود |
| INPUT_PULLUP | فعال کردن مقاومت پول‌آپ داخلی؛ کلید رهاشده HIGH و فشرده LOW |
| millis() | زمان سپری‌شده از شروع برنامه بر حسب میلی‌ثانیه |
| حلقهٔ انتظار | حلقهٔ خالی که برنامه را تا وقوع یک رویداد نگه می‌دارد |
| حلقهٔ بی‌پایان | حلقه‌ای که شرط آن هرگز غلط نمی‌شود و باید از آن پرهیز شد |

## ۳. هدف آزمایش

- ۱. آشنایی با ساختار و کاربرد حلقهٔ while
- ۲. شمارش دفعات چشمک LED با یک شمارنده و چاپ آن در سریال
- ۳. توقف برنامه تا فشرده شدن دکمه و ادامهٔ آن پس از فشار
- ۴. مدیریت مدت روشن و خاموش بودن LED با شرط زمانی
- ۵. کنترل نرخ چشمک و تعداد پالس در یک دورهٔ زمانی

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| LED قرمز | ۱ عدد، پین ۹ با مقاومت ۲۲۰ اهم |
| LED زرد | ۱ عدد، پین ۱۰ با مقاومت ۲۲۰ اهم |
| کلید فشاری | ۱ عدد، بین پین ۲ و GND |
| مقاومت | ۲ عدد ۲۲۰ اهم برای LEDها |
| برد بورد و سیم | به تعداد لازم |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 برای شبیه‌سازی و Virtual Terminal
- Arduino AVR Core

**مراحل اجرا:**

- ۱. اتصال LEDها به پین‌های ۹ و ۱۰ با مقاومت ۲۲۰ اهم و اتصال کلید بین پین ۲ و GND.
- ۲. انتخاب برد Arduino Uno و کامپایل هر تمرین.
- ۳. آپلود برنامه یا بارگذاری فایل HEX در Proteus.
- ۴. باز کردن Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۵. اجرای سناریوهای ورودی و فشار دکمه و ثبت ترتیب چشمک‌ها و پیام‌ها.
- ۶. بررسی اینکه حلقه در شرایط مرزی مانند صفر بودن تعداد یا رهاشدن دکمه پایان می‌یابد.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: چشمک با تعداد دریافتی از سریال

**صورت مسئله:** با حلقهٔ while، LED را به تعداد مشخصی روشن و خاموش کن؛ تعداد دفعات از ورودی سریال گرفته شود.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab7_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while، LED را به تعداد مشخصی روشن و خاموش کن؛
 * تعداد دفعات از ورودی سریال گرفته شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (مقاومت 220 اهم) -> GND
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
  Serial.println(F("lab7_1: while-loop blink counter"));
}

void loop() {
  Serial.println(F("How many blinks? (1-50)"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long n = line.toInt();
  if (n < 1 || n > 50) { Serial.println(F("Invalid count (1..50).")); return; }

  Serial.print(F("Blinking ")); Serial.print(n); Serial.println(F(" times"));
  long i = 0;
  while (i < n) {                      // حلقه while اصلی مسئله
    digitalWrite(RED, HIGH);
    delay(300);
    digitalWrite(RED, LOW);
    delay(300);
    i++;
  }
  Serial.println(F("Done."));
}
```

**توضیح:** خط ورودی خوانده و با `toInt` به عدد تبدیل می‌شود؛ بازهٔ مجاز ۱ تا ۵۰ است. متغیر `i` از صفر شروع می‌شود و در هر تکرار پس از چشمک ۳۰۰ میلی‌ثانیه‌ای یک واحد افزایش می‌یابد تا به n برسد.

**نتیجه:** برای ورودی ۴، پیام `Blinking 4 times` و سپس چهار چشمک با دورهٔ ۶۰۰ میلی‌ثانیه و در پایان `Done.` چاپ می‌شود. ورودی صفر یا بزرگ‌تر از ۵۰ با پیام `Invalid count (1..50).` رد می‌شود.

### تمرین ۲: پنج دورهٔ روشن و خاموش

**صورت مسئله:** با حلقهٔ while کاری کن LED قرمز مدت مشخصی روشن بماند و سپس خاموش شود؛ این عملیات ۵ بار تکرار شود.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab7_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while کاری کن LED قرمز مدت مشخصی روشن بماند و
 * سپس خاموش شود؛ این عملیات 5 بار تکرار شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;
const unsigned long ON_MS  = 700;   // مدت روشن بودن در هر تکرار
const unsigned long OFF_MS = 400;   // فاصله بین تکرارها

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_2: 5 on/off cycles with a while loop"));
}

void loop() {
  int cycle = 0;
  while (cycle < 5) {                  // دقیقاً 5 بار
    digitalWrite(RED, HIGH);
    delay(ON_MS);                      // روشن ماندن مشخص
    digitalWrite(RED, LOW);
    delay(OFF_MS);
    cycle++;
    Serial.print(F("Cycle "));
    Serial.print(cycle);
    Serial.println(F(" of 5 done"));
  }
  Serial.println(F("All 5 cycles finished. Restarting in 2 s..."));
  delay(2000);
}
```

**توضیح:** شمارندهٔ `cycle` از صفر تا کمتر از ۵ می‌رود. در هر تکرار LED ۷۰۰ میلی‌ثانیه روشن و ۴۰۰ میلی‌ثانیه خاموش می‌شود و شمارهٔ دوره چاپ می‌گردد. پس از پایان، ۲ ثانیه مکث و سپس دور جدید شروع می‌شود.

**نتیجه:** دقیقاً پنج بار توالی روشن ۰٫۷ ثانیه و خاموش ۰٫۴ ثانیه اجرا می‌شود؛ مجموع هر دور ۱٫۱ ثانیه و مجموع پنج دور ۵٫۵ ثانیه است. پیام `All 5 cycles finished. Restarting in 2 s...` پس از دور پنجم چاپ می‌شود.

### تمرین ۳: توقف برنامه تا فشرده شدن دکمه

**صورت مسئله:** با حلقهٔ while از دکمه بخوان و برنامه را تا زمانی که دکمه فشرده نشده متوقف کن.

**مدار:** کلید بین پین ۲ و GND؛ پین ۲ با INPUT_PULLUP. LED قرمز به پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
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
```

**توضیح:** حلقهٔ `while (digitalRead(BUTTON) == HIGH)` تا فشرده شدن کلید ادامه دارد. پس از فشار، پیام چاپ و LED یک ثانیه روشن می‌شود؛ سپس حلقهٔ دومی تا رها شدن کلید صبر می‌کند تا یک فشار یک بار شمرده شود.

**نتیجه:** تا زمانی که کلید رهاست، پیام `Waiting for button (pin 2 to GND)...` یک بار چاپ می‌شود و برنامه در حلقه می‌ماند؛ با فشار کلید `Button pressed -> continuing` چاپ و LED یک ثانیه روشن می‌شود. پس از رها شدن، پیام `Button released. Waiting again.` می‌آید.

### تمرین ۴: شمارش چشمک‌ها در حلقه

**صورت مسئله:** با حلقهٔ while تعداد دفعات چشمک LED قرمز را بشمار و شمارش را در سریال چاپ کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab7_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while تعداد دفعات چشمک LED قرمز را بشمار و
 * شمارش را در سریال چاپ کن.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;
const int TOTAL = 10;                  // تعداد چشمک‌های این دور

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_4: counting blinks inside a while loop"));
}

void loop() {
  int count = 0;
  while (count < TOTAL) {
    digitalWrite(RED, HIGH);
    delay(250);
    digitalWrite(RED, LOW);
    delay(250);
    count++;                           // شمارش هر چشمک
    Serial.print(F("Blink #"));
    Serial.println(count);             // چاپ شمارش
  }
  Serial.print(F("Total blinks counted: "));
  Serial.println(count);
  Serial.println(F("New round starts in 2 s..."));
  delay(2000);
}
```

**توضیح:** شمارندهٔ `count` تا رسیدن به `TOTAL` برابر ۱۰ افزایش می‌یابد. در هر تکرار LED ۲۵۰ میلی‌ثانیه روشن و ۲۵۰ میلی‌ثانیه خاموش می‌شود و شمارهٔ چشمک چاپ می‌گردد. پس از حلقه، مجموع و شروع دور جدید اعلام می‌شود.

**نتیجه:** ده چشمک با دورهٔ ۵۰۰ میلی‌ثانیه اجرا می‌شود و اعداد `Blink #1` تا `Blink #10` چاپ می‌شوند. در پایان `Total blinks counted: 10` و سپس دور جدید آغاز می‌شود.

### تمرین ۵: چشمک یکی‌درمیان دو LED

**صورت مسئله:** با حلقهٔ while، LEDها را به تعداد مشخص روشن و خاموش کن؛ تعداد چشمک‌ها از سریال گرفته شود.

**مدار:** LED قرمز به پین ۹ و LED زرد به پین ۱۰ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab7_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while، LEDها را به تعداد مشخص روشن و خاموش کن؛
 * تعداد چشمک‌ها از ورودی سریال گرفته شود.
 *
 * دو LED به صورت یکی‌درمیان چشمک می‌زنند.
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
  Serial.println(F("lab7_5: alternate blinking with a while loop"));
}

void loop() {
  Serial.println(F("Enter blink count for the pair (1-40):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long n = line.toInt();
  if (n < 1 || n > 40) { Serial.println(F("Invalid count (1..40).")); return; }

  long i = 0;
  while (i < n) {
    digitalWrite(RED, HIGH);           // نوبت قرمز
    digitalWrite(YELLOW, LOW);
    delay(250);
    digitalWrite(RED, LOW);
    digitalWrite(YELLOW, HIGH);        // نوبت زرد
    delay(250);
    digitalWrite(YELLOW, LOW);
    i++;
  }
  Serial.print(F("Alternating blinks completed: "));
  Serial.println(n);
}
```

**توضیح:** در هر تکرار ابتدا قرمز روشن و زرد خاموش می‌شود، ۲۵۰ میلی‌ثانیه می‌گذرد؛ سپس قرمز خاموش و زرد روشن می‌شود و ۲۵۰ میلی‌ثانیهٔ دیگر می‌گذرد. شمارنده تا n (۱ تا ۴۰) افزایش می‌یابد.

**نتیجه:** برای n برابر ۳، قرمز و زرد هر کدام سه بار و به تناوب روشن می‌شوند؛ مجموع زمان ۱٫۵ ثانیه است و پیام `Alternating blinks completed: 3` چاپ می‌شود.

### تمرین ۶: قفل برنامه تا فشار دکمه

**صورت مسئله:** با حلقهٔ while دکمه‌ای تعریف کن که تا فشرده نشدن آن، برنامه متوقف بماند.

**مدار:** کلید بین پین ۲ و GND با INPUT_PULLUP؛ LED به پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab7_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while دکمه‌ای تعریف کن که تا فشرده نشدن آن،
 * برنامه متوقف بماند.
 *
 * سیم‌بندی: کلید بین پین 2 و GND (INPUT_PULLUP)
 *           LED سبز/قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t LED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_6: blocked in a while loop until the button is pressed"));
}

void loop() {
  Serial.println(F("Program paused. Press the button to continue."));
  digitalWrite(LED, LOW);

  while (digitalRead(BUTTON) == HIGH) {
    // هیچ کاری انجام نمی‌شود؛ فقط انتظار
  }

  Serial.println(F("Button detected: unblocking the program."));
  for (int i = 0; i < 3; i++) {         // کار پس از ادامه برنامه
    digitalWrite(LED, HIGH);
    delay(150);
    digitalWrite(LED, LOW);
    delay(150);
  }

  while (digitalRead(BUTTON) == LOW) {  // صبر برای رها کردن کلید
  }
  Serial.println(F("Released. Pausing again."));
  delay(200);
}
```

**توضیح:** حلقهٔ انتظار تا HIGH بودن پین ۲ ادامه دارد. پس از فشار، سه چشمک ۱۵۰ میلی‌ثانیه‌ای به عنوان نشانهٔ ادامه اجرا می‌شود و سپس حلقهٔ دوم تا رها شدن کلید صبر می‌کند.

**نتیجه:** برنامه تا فشار کلید هیچ چشمکی نمی‌زند؛ با فشار، `Button detected: unblocking the program.` چاپ و سه چشمک سریع اجرا می‌شود. پس از رها شدن، دوباره وارد حالت توقف می‌شود.

### تمرین ۷: خواندن عدد با while و نمایش تعداد

**صورت مسئله:** با استفاده از حلقهٔ while تعداد دفعات چشمک زدن LED را دریافت کن و آن را در سریال نمایش بده.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab7_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از حلقه while، تعداد دفعات چشمک زدن LED را
 * دریافت کرده و آن را در سریال نمایش بده.
 *
 * تعداد با حلقه while کاراکتر‌به‌کاراکتر از سریال خوانده می‌شود.
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;

/* عدد را با while از سریال می‌خواند (بدون استفاده از String) */
long readNumberByWhile() {
  long value = 0;
  bool started = false, done = false;
  while (!done) {
    while (Serial.available() > 0 && !done) {
      char c = (char)Serial.read();
      if (c >= '0' && c <= '9') {
        if (value < 100000) value = value * 10 + (c - '0');
        started = true;
      } else if (c == '\n' || c == '\r') {
        if (started) done = true;        // پایان خط
      } else if (started) {
        done = true;                     // کاراکتر غیررقمی پایان عدد است
      }
    }
  }
  return value;
}

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_7: read blink count with a while loop"));
}

void loop() {
  Serial.println(F("Enter blink count and press Enter:"));
  long n = readNumberByWhile();

  Serial.print(F("Received count = "));
  Serial.println(n);                    // نمایش در سریال

  if (n < 0 || n > 50) { Serial.println(F("Out of range (0..50).")); return; }

  long i = 0;
  while (i < n) {
    digitalWrite(RED, HIGH);
    delay(250);
    digitalWrite(RED, LOW);
    delay(250);
    i++;
  }
  Serial.println(F("Blinking done."));
}
```

**توضیح:** تابع `readNumberByWhile` به جای `String` و `parseInt`، کاراکترها را یکی‌یکی با `Serial.read` می‌خواند؛ ارقام را در متغیر عددی می‌سازد و با رسیدن به پایان خط یا کاراکتر غیررقمی تمام می‌کند. سپس عدد چاپ و در بازهٔ ۰ تا ۵۰ چشمک زده می‌شود.

**نتیجه:** برای ورودی `12`، پیام `Received count = 12` چاپ و دوازده چشمک ۲۵۰ میلی‌ثانیه‌ای اجرا می‌شود. مقدار بزرگ‌تر از ۵۰ با پیام `Out of range (0..50).` رد می‌شود.

### تمرین ۸: مدیریت پنج ثانیه روشن و پنج ثانیه خاموش

**صورت مسئله:** با حلقهٔ while زمان روشن و خاموش بودن LED را به مدت ۵ ثانیه مدیریت کن؛ پس از ۵ ثانیه وضعیت LED در سریال نمایش داده شود.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab7_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while زمان روشن و خاموش بودن LED را به مدت
 * 5 ثانیه مدیریت کن؛ پس از 5 ثانیه وضعیت LED در سریال نمایش داده شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;
const unsigned long PHASE_MS = 5000UL;   // 5 ثانیه

void setup() {
  pinMode(RED, OUTPUT);
  digitalWrite(RED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_8: 5-second phases managed with while"));
}

void loop() {
  /* فاز اول: روشن به مدت 5 ثانیه */
  digitalWrite(RED, HIGH);
  unsigned long t0 = millis();
  Serial.println(F("LED is ON for 5 s..."));
  while (millis() - t0 < PHASE_MS) {
    // حلقه زمان‌بندی؛ می‌توان کارهای دیگر هم انجام داد
  }
  Serial.print(F("After 5 s, LED state = "));
  Serial.println(digitalRead(RED) == HIGH ? F("ON") : F("OFF"));

  /* فاز دوم: خاموش به مدت 5 ثانیه */
  digitalWrite(RED, LOW);
  t0 = millis();
  Serial.println(F("LED is OFF for 5 s..."));
  while (millis() - t0 < PHASE_MS) {
  }
  Serial.print(F("After 5 s, LED state = "));
  Serial.println(digitalRead(RED) == HIGH ? F("ON") : F("OFF"));

  Serial.println(F("Cycle finished; restarting."));
  delay(500);
}
```

**توضیح:** در فاز اول LED روشن می‌شود و `t0` زمان شروع را می‌گیرد؛ حلقه تا وقتی `millis() - t0 < 5000` باشد ادامه دارد. سپس وضعیت خوانده و چاپ می‌شود. همین کار برای فاز خاموش تکرار می‌شود.

**نتیجه:** LED پنج ثانیه روشن می‌ماند و پیام `After 5 s, LED state = ON` چاپ می‌شود؛ سپس پنج ثانیه خاموش می‌ماند و `After 5 s, LED state = OFF` می‌آید. سپس دور جدید آغاز می‌شود.

### تمرین ۹: اجرای ضربان تا تغییر وضعیت دکمه

**صورت مسئله:** با حلقهٔ while دستورات خاصی را تا زمانی که ورودی دکمه تغییر کند اجرا کن.

**مدار:** کلید بین پین ۲ و GND با INPUT_PULLUP؛ LED به پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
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
```

**توضیح:** وضعیت اولیهٔ دکمه ذخیره می‌شود و حلقه تا زمانی که همان وضعیت باقی است ادامه دارد. در هر ۸۰۰ میلی‌ثانیه LED معکوس می‌شود و شمارهٔ ضربان چاپ می‌گردد. با تغییر وضعیت، حلقه پایان می‌یابد و LED خاموش می‌شود.

**نتیجه:** با دکمهٔ رهاشده، LED هر ۸۰۰ میلی‌ثانیه یک بار وضعیت خود را عوض می‌کند و `heartbeat 1`، `heartbeat 2` و... چاپ می‌شود. به محض فشار یا رهاسازی دکمه، پیام `Button input changed -> leaving the while loop.` می‌آید.

### تمرین ۱۰: مدت روشن بودن از سریال در ده دوره

**صورت مسئله:** با حلقهٔ while مدت زمان روشن بودن LED را از سریال بگیر و از آن برای تنظیم زمان روشن بودن استفاده کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab7_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while مدت زمان روشن بودن LED را از سریال بگیر
 * و از آن برای تنظیم زمان روشن بودن استفاده کن.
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
  Serial.println(F("lab7_10: on-time from serial applied in a while loop"));
}

void loop() {
  Serial.println(F("Enter on-time in ms (50-5000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long onMs = line.toInt();
  if (onMs < 50 || onMs > 5000) { Serial.println(F("Invalid on-time.")); return; }

  int cycle = 0;
  while (cycle < 10) {                  // 10 دوره با زمان داده‌شده
    digitalWrite(RED, HIGH);
    delay((unsigned long)onMs);
    digitalWrite(RED, LOW);
    delay(300);
    cycle++;
    Serial.print(F("cycle "));
    Serial.print(cycle);
    Serial.print(F("/10, on = "));
    Serial.print(onMs);
    Serial.println(F(" ms"));
  }
  Serial.println(F("Ten cycles completed with the requested on-time."));
}
```

**توضیح:** زمان روشن بودن در بازهٔ ۵۰ تا ۵۰۰۰ میلی‌ثانیه پذیرفته می‌شود. حلقهٔ while ده دوره اجرا می‌کند؛ در هر دوره LED به مدت `onMs` روشن و ۳۰۰ میلی‌ثانیه خاموش می‌شود و شمارهٔ دوره چاپ می‌گردد.

**نتیجه:** برای ورودی ۱۰۰۰، ده بار LED یک ثانیه روشن و ۰٫۳ ثانیه خاموش می‌شود؛ هر دوره ۱٫۳ ثانیه و مجموع ۱۳ ثانیه است. پیام `Ten cycles completed with the requested on-time.` در پایان چاپ می‌شود.

### تمرین ۱۱: کنترل تعداد پالس در هر دورهٔ دوثانیه‌ای

**صورت مسئله:** با حلقهٔ while تعداد دفعات روشن بودن LED در هر دوره از زمان را کنترل کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab7_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با حلقه while تعداد دفعات روشن بودن LED در هر دوره از
 * زمان را کنترل کن.
 *
 * هر دوره 2 ثانیه است؛ تعداد پالس‌های روشن در هر دوره از سریال گرفته
 * می‌شود. این کار معادل کنترل دیوتی‌سیکل با شمارش پالس است.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (220 اهم) -> GND
 */
const uint8_t RED = 9;
const unsigned long PERIOD_MS = 2000UL;
const unsigned long PULSE_MS  = 100UL;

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
  Serial.println(F("lab7_11: pulses per 2-second period"));
}

void loop() {
  Serial.println(F("How many 100 ms pulses per 2 s period? (0-10):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  int pulses = line.toInt();
  if (pulses < 0 || pulses > 10) {
    Serial.println(F("Invalid: 0..10 pulses fit in a 2 s period."));
    return;
  }

  unsigned long gap = pulses > 0 ? (PERIOD_MS - pulses * PULSE_MS) / pulses : PERIOD_MS;
  unsigned long t0 = millis();
  int i = 0;

  while (i < pulses && millis() - t0 < PERIOD_MS) {   // پالس‌های روشن
    digitalWrite(RED, HIGH);
    delay(PULSE_MS);
    digitalWrite(RED, LOW);
    delay(gap);
    i++;
  }
  while (millis() - t0 < PERIOD_MS) {                 // بقیه دوره خاموش
    digitalWrite(RED, LOW);
  }

  Serial.print(F("Period finished with "));
  Serial.print(i);
  Serial.print(F(" pulses, on-time = "));
  Serial.print(i * PULSE_MS);
  Serial.print(F(" ms, duty = "));
  Serial.print((i * PULSE_MS * 100UL) / PERIOD_MS);
  Serial.println(F("%"));
}
```

**توضیح:** هر دوره ۲۰۰۰ میلی‌ثانیه و هر پالس ۱۰۰ میلی‌ثانیه است. تعداد پالس بین ۰ تا ۱۰ گرفته می‌شود و فاصلهٔ بین پالس‌ها از `(2000 - pulses*100)/pulses` محاسبه می‌شود. پس از پالس‌ها، حلقهٔ دوم تا پایان دوره LED را خاموش نگه می‌دارد.

**نتیجه:** برای ۵ پالس، فاصله ۳۰۰ میلی‌ثانیه است و پنج پالس ۱۰۰ میلی‌ثانیه‌ای در دو ثانیه اجرا می‌شود؛ زمان روشن ۵۰۰ میلی‌ثانیه و دیوتی‌سیکل ۲۵٪ گزارش می‌شود. برای ۱۰ پالس، دیوتی‌سیکل ۵۰٪ است.

### تمرین ۱۲: روشن شدن دوثانیه‌ای با فشار دکمه

**صورت مسئله:** حلقهٔ while را طوری تنظیم کن که وقتی دکمه فشرده می‌شود LED روشن و پس از ۲ ثانیه خاموش شود.

**مدار:** کلید بین پین ۲ و GND با INPUT_PULLUP؛ LED به پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab7_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: حلقه while را طوری تنظیم کن که وقتی دکمه فشرده می‌شود
 * LED روشن و پس از 2 ثانیه خاموش شود.
 *
 * سیم‌بندی: کلید بین پین 2 و GND (INPUT_PULLUP)، LED -> پین 9 (220 اهم)
 */
const uint8_t BUTTON = 2;
const uint8_t LED    = 9;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab7_12: press -> LED on for 2 s -> off"));
}

void loop() {
  // 1) انتظار برای فشرده شدن دکمه
  while (digitalRead(BUTTON) == HIGH) {
  }

  // 2) روشن کردن LED
  digitalWrite(LED, HIGH);
  Serial.println(F("Button pressed: LED ON"));

  // 3) نگه داشتن روشن به مدت 2 ثانیه با شرط زمان
  unsigned long t0 = millis();
  while (millis() - t0 < 2000UL) {
  }

  // 4) خاموش کردن
  digitalWrite(LED, LOW);
  Serial.println(F("2 s elapsed: LED OFF"));

  // 5) انتظار رها شدن دکمه تا شروع دور بعد
  while (digitalRead(BUTTON) == LOW) {
  }
  delay(150);
}
```

**توضیح:** برنامه ابتدا در حلقهٔ انتظار فشار دکمه می‌ماند. با فشار، LED روشن می‌شود و حلقهٔ زمانی تا ۲۰۰۰ میلی‌ثانیه اجرا می‌شود؛ سپس LED خاموش و تا رها شدن کلید صبر می‌شود.

**نتیجه:** با هر فشار، پیام `Button pressed: LED ON` و LED به مدت ۲ ثانیه روشن می‌شود؛ سپس `2 s elapsed: LED OFF` چاپ و LED خاموش می‌گردد. نگه داشتن کلید باعث تکرار نمی‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | چشمک با تعداد دریافتی از سریال | n چشمک ۳۰۰ میلی‌ثانیه با while |
| ۲ | پنج دورهٔ روشن و خاموش | پنج دور روشن ۷۰۰ و خاموش ۴۰۰ میلی‌ثانیه |
| ۳ | توقف برنامه تا فشرده شدن دکمه | توقف تا فشار دکمه و روشن شدن یک‌ثانیه‌ای LED |
| ۴ | شمارش چشمک‌ها در حلقه | شمارش و چاپ ده چشمک |
| ۵ | چشمک یکی‌درمیان دو LED | چشمک متناوب قرمز و زرد n بار |
| ۶ | قفل برنامه تا فشار دکمه | توقف کامل تا فشار دکمه و سه چشمک نشانه |
| ۷ | خواندن عدد با while و نمایش تعداد | خواندن رقم‌به‌رقم با while و چشمک به تعداد عدد |
| ۸ | مدیریت پنج ثانیه روشن و پنج ثانیه خاموش | دو فاز پنج‌ثانیه‌ای و چاپ وضعیت |
| ۹ | اجرای ضربان تا تغییر وضعیت دکمه | ضربان ۸۰۰ میلی‌ثانیه تا تغییر وضعیت دکمه |
| ۱۰ | مدت روشن بودن از سریال در ده دوره | ده دوره با زمان روشن واردشده |
| ۱۱ | کنترل تعداد پالس در هر دورهٔ دوثانیه‌ای | پالس‌های ۱۰۰ میلی‌ثانیه با دیوتی‌سیکل محاسبه‌شده |
| ۱۲ | روشن شدن دوثانیه‌ای با فشار دکمه | روشن دوثانیه‌ای پس از هر فشار |

## ۷. تحلیل

همهٔ حلقه‌ها یک متغیر یا شرط پایان دارند: شمارنده در تمرین‌های ۱، ۲، ۴، ۵، ۱۰ و ۱۱، وضعیت دکمه در تمرین‌های ۳، ۶، ۹ و ۱۲، و زمان در تمرین‌های ۸ و ۱۱. این موضوع از حلقهٔ بی‌پایان جلوگیری می‌کند؛ البته حلقه‌های انتظار دکمه عمداً تا وقوع رویداد ادامه دارند.

در تمرین‌های دکمه‌ای، جدا کردن حلقهٔ فشار از حلقهٔ رهاسازی باعث می‌شود یک فشار طولانی چند بار شمرده نشود. با این حال، در تمرین ۳ و ۶ اگر کلید خراب باشد یا سیم‌بندی اشتباه باشد، برنامه در حلقهٔ انتظار می‌ماند؛ این رفتار ذاتی الگوی انتظار است.

در تمرین ۱۱، محاسبهٔ فاصله برای صفر پالس جداگانه بررسی شده است؛ در غیر این صورت تقسیم بر صفر رخ می‌داد. در تمرین ۱۲ نیز زمان‌سنجی با `millis` انجام شده و از `delay` طولانی پرهیز شده است.

## ۸. نتیجه‌گیری

حلقهٔ while ابزار مناسبی برای تکرارهای وابسته به شرط است. در این آزمایش، شمارش چشمک، انتظار برای دکمه، اندازه‌گیری زمان و کنترل پالس‌ها با while پیاده شد و همهٔ برنامه‌ها توالی تعریف‌شده را تولید کردند. رعایت تغییر شرط در هر تکرار، کلید جلوگیری از قفل شدن برنامه است.

## ۹. پیشنهادات

- ۱. برای دکمه‌ها علاوه بر حلقهٔ نرم‌افزاری، مقاومت پول‌آپ و خازن کوچک برای حذف نویز در نظر گرفته شود.
- ۲. در برنامه‌های واقعی، حلقه‌های انتظار طولانی با بررسی دوره‌ای و `millis` جایگزین شوند تا watchdog و ارتباط سریال مختل نشود.
- ۳. برای هر حلقه شرط پایان و حداکثر تعداد تکرار به صورت صریح در کد یا مستندات نوشته شود.
- ۴. تست مرزی شامل صفر، یک، حداکثر مقدار و رهاسازی دکمه انجام شود.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ هفتم: استفاده از حلقه‌های while در آردوینو، ۱۹ آذر ۱۴۰۵.
- ۲. Arduino Reference: while, digitalRead, millis, pinMode (arduino.cc).
- ۳. Microchip ATmega328P Datasheet.
