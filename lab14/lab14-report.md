# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۱۴: استفاده از دستور if در برنامه‌نویسی آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | استفاده از دستور if در برنامه‌نویسی آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۳۰ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: تشخیص زوج یا فرد با if
- ۵.۲. تمرین ۲: روشن شدن LED بالای ۳۰ درجه
- ۵.۳. تمرین ۳: هشدار نور کم
- ۵.۴. تمرین ۴: تغییر رنگ قرمز و آبی با دکمه
- ۵.۵. تمرین ۵: بررسی نام علی
- ۵.۶. تمرین ۶: هیسترزیس روشنایی با دو آستانه
- ۵.۷. تمرین ۷: فرمان روشن و خاموش با ۱ و ۰
- ۵.۸. تمرین ۸: روشن شدن با فشار و خاموشی با نگه داشتن
- ۵.۹. تمرین ۹: روشن شدن پمپ آب با رطوبت کم
- ۵.۱۰. تمرین ۱۰: توصیهٔ دمایی با دو شرط
- ۵.۱۱. تمرین ۱۱: بررسی مضرب ۳ بودن
- ۵.۱۲. تمرین ۱۲: تشخیص دو فشار متوالی
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، تصمیم‌گیری شرطی با `if`، `else if` و `else` بررسی شد. دوازده برنامه شامل تشخیص زوج و فرد، کنترل LED با دما و نور، تغییر رنگ با دکمه، بررسی نام، هیسترزیس روشنایی، فرمان سریال، تشخیص نگه داشتن دکمه، کنترل پمپ آب، توصیهٔ دمایی، بررسی مضرب ۳ و تشخیص دو فشار متوالی اجرا شد. نتیجه نشان داد که ترتیب و مرز شرط‌ها مستقیماً رفتار خروجی را تعیین می‌کند.

**کلمات کلیدی:** if، else if، else، شرط، هیسترزیس، لبهٔ دکمه، TMP36، LDR، رطوبت

## ۲. مقدمه

دستور `if` یک شرط منطقی را ارزیابی می‌کند و در صورت درست بودن، بلوک خود را اجرا می‌کند. با `else` می‌توان حالت جایگزین و با `else if` چند حالت پشت سر هم ساخت. ترتیب بررسی شرط‌ها مهم است؛ اولین شرط درست اجرا می‌شود و بقیه نادیده گرفته می‌شوند.

در مقایسهٔ اعداد باید مرزها دقیق انتخاب شوند. مثلاً `> 30` با `>= 30` در مقدار دقیقاً ۳۰ رفتار متفاوتی دارد. در این آزمایش، برای روشن کردن LED بالای ۳۰ درجه از `t > 30` استفاده شده است؛ بنابراین ۳۰ درجه خودش جزو حالت گرم نیست. در هیسترزیس، دو آستانهٔ جدا برای روشن و خاموش شدن به کار می‌رود تا خروجی نزدیک مرز نوسان نکند.

برای دکمه‌ها، تشخیص لبهٔ فشرده شدن با مقایسهٔ وضعیت فعلی و قبلی انجام می‌شود. در برنامه‌های ساده‌تر، حلقهٔ انتظار تا فشار یا رها شدن دکمه به کار رفته است. در تمرین پمپ آب نیز از هیسترزیس برای جلوگیری از روشن و خاموش شدن مکرر استفاده شده است.

| مفهوم | توضیح کوتاه |
|---|---|
| if | اجرای یک بلوک در صورت درست بودن شرط |
| else if | بررسی شرط بعدی در صورت نادرست بودن شرط قبلی |
| else | اجرای حالت جایگزین |
| هیسترزیس | دو آستانهٔ جدا برای روشن و خاموش شدن |
| لبهٔ فشرده شدن | تشخیص لحظهٔ تغییر وضعیت دکمه |
| عملگر باقی‌مانده | استفاده از % برای زوج یا مضرب بودن |

## ۳. هدف آزمایش

- ۱. آشنایی با ساختار if و else if و else
- ۲. تصمیم‌گیری بر اساس مقدار سنسور دما و نور
- ۳. استفاده از دکمه برای تغییر وضعیت خروجی
- ۴. پیاده‌سازی هیسترزیس در کنترل روشنایی و پمپ
- ۵. بررسی شرایط عددی مانند زوج بودن و مضرب ۳ بودن

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| LED قرمز | ۱ عدد، پین ۹ با مقاومت ۲۲۰ اهم |
| LED RGB | ۱ عدد، پین‌های ۳، ۵ و ۶ با مقاومت ۲۲۰ اهم |
| کلید فشاری | ۱ عدد، پین ۲ با INPUT_PULLUP |
| TMP36 | ۱ عدد، خروجی به A2 |
| LDR | ۱ عدد با مقاومت ۱۰ کیلواهم به A1 |
| سنسور رطوبت خاک | ۱ عدد، خروجی به A3 |
| ماژول رله و پمپ | ۱ عدد، ورودی رله به پین ۷ |
| مقاومت | ۲۲۰ اهم به تعداد لازم |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با Virtual Terminal و مدل سنسورها
- Arduino AVR Core

**مراحل اجرا:**

- ۱. اتصال LED، دکمه و سنسور مربوط به هر تمرین طبق توضیح مدار.
- ۲. کامپایل و اجرای برنامه روی Arduino Uno یا بارگذاری HEX در Proteus.
- ۳. باز کردن Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۴. تغییر دما، نور، رطوبت یا ورودی سریال و مشاهدهٔ تصمیم برنامه.
- ۵. بررسی مقادیر مرزی مانند ۱۵، ۳۰، ۴۰۰، ۵۰، ۲۰ و ۳۰ درصد.
- ۶. در تمرین پمپ، ابتدا با بار کم‌ولتاژ و منبع جداگانه آزمایش شود.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: تشخیص زوج یا فرد با if

**صورت مسئله:** برنامه‌ای بنویس که یک عدد از کاربر بگیرد و بررسی کند که زوج است یا فرد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab14_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای بنویس که یک عدد از کاربر بگیرد و بررسی کند
 * زوج است یا فرد.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab14_1: even / odd checker"));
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
  Serial.println(F("Enter an integer:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Not an integer."));
    return;
  }

  if (v % 2 == 0) {
    Serial.print(v); Serial.println(F(" -> EVEN (زوج)"));
  } else {
    Serial.print(v); Serial.println(F(" -> ODD (فرد)"));
  }
}
```

**توضیح:** عدد با `strtol` تجزیه می‌شود و شرط `v % 2 == 0` بررسی می‌گردد. در صورت درست بودن، پیام زوج و در غیر این صورت پیام فرد چاپ می‌شود.

**نتیجه:** برای ۱۰، پیام `10 -> EVEN (زوج)` و برای ۷ پیام `7 -> ODD (فرد)` چاپ می‌شود. عدد صفر زوج است و اعداد منفی نیز بر اساس باقی‌ماندهٔ تقسیم بررسی می‌شوند.

### تمرین ۲: روشن شدن LED بالای ۳۰ درجه

**صورت مسئله:** برنامه‌ای بنویس که اگر مقدار سنسور دما بیشتر از ۳۰ درجه بود یک LED روشن شود.

**مدار:** TMP36: پایهٔ ۱ به ۵ ولت، پایهٔ ۲ به A2 و پایهٔ ۳ به GND؛ LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab14_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار سنسور دما بیشتر از 30 درجه بود، یک LED
 * روشن شود.
 *
 * سنسور: TMP36 روی A2 ؛ T = (V − 0.5) × 100
 * سیم‌بندی: TMP36: 5V / A2 / GND
 *           LED قرمز -> پین 9 با 220 اهم -> GND
 */
const uint8_t SENSOR = A2;
const uint8_t LED = 9;
const double LIMIT = 30.0;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_2: LED on above 30 C"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double v = raw * 5.0 / 1023.0;
  double t = (v - 0.5) * 100.0;         // تبدیل TMP36

  bool hot = (t > LIMIT);                // شرط مسئله
  digitalWrite(LED, hot ? HIGH : LOW);

  Serial.print(F("T = ")); Serial.print(t, 1);
  Serial.print(F(" C -> LED ")); Serial.println(hot ? F("ON") : F("OFF"));
  delay(300);
}
```

**توضیح:** ولتاژ TMP36 با `raw * 5.0 / 1023.0` محاسبه و با `(v - 0.5) * 100` به دمای سلسیوس تبدیل می‌شود. شرط `t > 30` نتیجه را تعیین می‌کند و دما هر ۳۰۰ میلی‌ثانیه چاپ می‌گردد.

**نتیجه:** برای ۲۹٫۹ درجه LED خاموش و پیام `LED OFF` و برای ۳۰٫۱ درجه LED روشن و پیام `LED ON` چاپ می‌شود. در دمای دقیقاً ۳۰ درجه LED خاموش می‌ماند، چون شرط «بیشتر از» است.

### تمرین ۳: هشدار نور کم

**صورت مسئله:** برنامه‌ای بنویس که اگر مقدار سنسور نور کمتر از ۴۰۰ بود یک پیام هشدار نمایش دهد.

**مدار:** LDR بین ۵ ولت و A1 و مقاومت ۱۰ کیلواهم بین A1 و GND؛ LED قرمز اختیاری از پین ۹.

```cpp
/*
 * lab14_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار سنسور نور کمتر از 400 بود، یک پیام هشدار
 * نمایش بده.
 *
 * سیم‌بندی: LDR بین 5V و A1 ؛ مقاومت 10k بین A1 و GND
 *           LED قرمز (اختیاری برای هشدار بصری) -> پین 9 با 220 اهم
 */
const uint8_t LDR = A1;
const uint8_t LED = 9;
const int THRESHOLD = 400;

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab14_3: low-light warning below ADC 400"));
}

void loop() {
  int light = analogRead(LDR);

  if (light < THRESHOLD) {               // شرط هشدار
    digitalWrite(LED, HIGH);
    Serial.print(F("WARNING: low light! ADC = "));
    Serial.println(light);
  } else {
    digitalWrite(LED, LOW);
    Serial.print(F("light OK, ADC = "));
    Serial.println(light);
  }
  delay(300);
}
```

**توضیح:** مقدار LDR خوانده می‌شود و شرط `light < 400` بررسی می‌گردد. در حالت کم‌نور LED روشن و پیام هشدار همراه با مقدار ADC چاپ می‌شود؛ در غیر این صورت LED خاموش و وضعیت عادی گزارش می‌گردد.

**نتیجه:** برای ADC ۳۹۹ پیام `WARNING: low light! ADC = 399` و LED روشن می‌شود؛ برای ADC 400 پیام `light OK, ADC = 400` و LED خاموش است. مرز ۴۰۰ خودش جزو حالت عادی است.

### تمرین ۴: تغییر رنگ قرمز و آبی با دکمه

**صورت مسئله:** برنامه‌ای بنویس که از یک کلید فشاری برای تغییر رنگ RGB LED بین قرمز و آبی استفاده کند.

**مدار:** کلید بین پین ۲ و GND با INPUT_PULLUP؛ RGB: قرمز به ۳، سبز به ۵ و آبی به ۶ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab14_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با یک کلید فشاری رنگ LED RGB را بین قرمز و آبی تغییر
 * بده.
 *
 * سیم‌بندی: کلید بین D2 و GND (INPUT_PULLUP)
 *           R->3 ، G->5 ، B->6 (هر کدام 220 اهم) ، کاتد -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t R = 3, G = 5, B = 6;

bool isRed = true;

void showRed()  { analogWrite(R, 255); analogWrite(G, 0); analogWrite(B, 0); }
void showBlue() { analogWrite(R, 0);   analogWrite(G, 0); analogWrite(B, 255); }

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showRed();
  Serial.begin(9600);
  Serial.println(F("lab14_4: button toggles red / blue"));
}

void loop() {
  static bool last = false;
  bool now = (digitalRead(BUTTON) == LOW);

  if (now && !last) {                    // فقط لبه فشرده شدن
    isRed = !isRed;
    if (isRed) { showRed();  Serial.println(F("color = RED")); }
    else       { showBlue(); Serial.println(F("color = BLUE")); }
    delay(30);                            // debounce
  }
  last = now;
}
```

**توضیح:** وضعیت فعلی دکمه با وضعیت قبلی مقایسه می‌شود و فقط لبهٔ فشرده شدن تشخیص داده می‌شود. با هر فشار، متغیر `isRed` معکوس می‌شود و رنگ قرمز یا آبی اعمال می‌گردد. تأخیر ۳۰ میلی‌ثانیه برای حذف لرزش کلید است.

**نتیجه:** در شروع رنگ قرمز است؛ با فشار اول آبی و با فشار بعدی دوباره قرمز می‌شود. پیام‌های `color = RED` و `color = BLUE` به تناوب چاپ می‌شوند و نگه داشتن کلید باعث تغییر پیاپی نمی‌شود.

### تمرین ۵: بررسی نام علی

**صورت مسئله:** برنامه‌ای بنویس که اگر کاربر نام علی را وارد کرد پیام «سلام علی» نمایش دهد و در غیر این صورت پیام «نام شما ثبت شد» نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab14_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر کاربر نام "علي" را وارد کرد پیام "سلام علي" و در
 * غیر این صورت پیام "نام شما ثبت شد" نمایش داده شود.
 *
 * نکته UTF-8: نام ممکن است با «ي» عربی یا «ی» فارسی نوشته شود؛
 * برنامه هر دو شکل را می‌پذیرد. فاصله‌ها و نیم‌فاصله نیز حذف می‌شوند.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab14_5: name check"));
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

/* حذف فاصله، نیم‌فاصله (ZWNJ) و کاراکترهای کنترلی از رشته */
String normalizeName(const String &in) {
  String out;
  const char zwnj[] = "\xE2\x80\x8C";     // U+200C نیم‌فاصله
  for (unsigned int i = 0; i < in.length(); i++) {
    char c = in[i];
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
    if (in.substring(i).startsWith(zwnj)) { i += 2; continue; }
    out += c;
  }
  return out;
}

void loop() {
  Serial.println(F("Enter your name:"));
  String name = readLine();
  if (name.length() == 0) { Serial.println(F("Timeout.")); return; }

  String n = normalizeName(name);

  /* «علي» با ي عربی (U+064A) و «علی» با ی فارسی (U+06CC) */
  bool isAli = (n == "\xD8\xB9\xD9\x84\xD9\x8A") ||
               (n == "\xD8\xB9\xD9\x84\xDB\x8C");

  if (isAli) {
    Serial.println(F("سلام علي"));        // پاسخ مخصوص نام علي
  } else {
    Serial.println(F("نام شما ثبت شد"));
  }
}
```

**توضیح:** نام خوانده و با `normalizeName` فاصله، نیم‌فاصله و کاراکترهای کنترلی حذف می‌شود. سپس با دو رشتهٔ UTF-8 مقایسه می‌گردد که یکی با «ي» عربی و دیگری با «ی» فارسی است. در صورت تطابق پیام سلام و در غیر این صورت پیام ثبت چاپ می‌شود.

**نتیجه:** برای `علي` یا `علی` پیام `سلام علي` چاپ می‌شود؛ برای `پارسا` پیام `نام شما ثبت شد` می‌آید. فاصلهٔ ابتدا و انتها و نیم‌فاصله در مقایسه نادیده گرفته می‌شود. ⚠️ متن جزوه «سلام علی» با «ی» فارسی دارد، اما کد «سلام علي» را با «ي» عربی چاپ می‌کند؛ تفاوت فقط در شکل حرف است.

### تمرین ۶: هیسترزیس روشنایی با دو آستانه

**صورت مسئله:** برنامه‌ای بنویس که اگر مقدار یک متغیر بیشتر از ۵۰ باشد LED را روشن کند و اگر کمتر از ۲۰ باشد LED را خاموش کند.

**مدار:** LED از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab14_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار یک متغیر بیشتر از 50 باشد LED روشن و اگر
 * کمتر از 20 باشد LED خاموش شود.
 *
 * مقدار متغیر از سریال گرفته می‌شود؛ بین ۲۰ و ۵۰ وضعیت قبلی حفظ
 * می‌شود (هیسترزیس).
 *
 * سیم‌بندی: LED -> پین 9 با 220 اهم -> GND
 */
const uint8_t LED = 9;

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
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_6: >50 ON, <20 OFF, in between keep state"));
}

void loop() {
  Serial.println(F("Enter a value (0-100):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  int v = line.toInt();

  if (v > 50) {
    digitalWrite(LED, HIGH);
    Serial.print(v); Serial.println(F(" > 50 -> LED ON"));
  } else if (v < 20) {
    digitalWrite(LED, LOW);
    Serial.print(v); Serial.println(F(" < 20 -> LED OFF"));
  } else {
    Serial.print(v); Serial.print(F(" is between -> LED stays "));
    Serial.println(digitalRead(LED) ? F("ON") : F("OFF"));
  }
}
```

**توضیح:** مقدار از سریال گرفته می‌شود. برای `v > 50` LED روشن، برای `v < 20` خاموش و برای مقادیر بین ۲۰ و ۵۰ وضعیت قبلی حفظ می‌شود. این رفتار هیسترزیس نام دارد و از نوسان نزدیک مرز جلوگیری می‌کند.

**نتیجه:** پس از ورود ۶۰ LED روشن می‌ماند؛ اگر بعد از آن ۳۰ وارد شود، LED روشن می‌ماند و پیام `LED stays ON` چاپ می‌شود. پس از ورود ۱۰ LED خاموش و پس از ۴۰ در همان حالت خاموش می‌ماند.

### تمرین ۷: فرمان روشن و خاموش با ۱ و ۰

**صورت مسئله:** برنامه‌ای بنویس که اگر مقدار ورودی سریال برابر با ۱ باشد LED را روشن کند و اگر برابر با ۰ باشد آن را خاموش کند.

**مدار:** LED از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab14_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر ورودی سریال برابر "1" بود LED روشن و اگر برابر
 * "0" بود خاموش شود.
 *
 * سیم‌بندی: LED -> پین 9 با 220 اهم -> GND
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

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_7: send 1 to turn ON, 0 to turn OFF"));
}

void loop() {
  String cmd = readLine();

  if (cmd == "1") {
    digitalWrite(LED, HIGH);
    Serial.println(F("LED ON"));
  } else if (cmd == "0") {
    digitalWrite(LED, LOW);
    Serial.println(F("LED OFF"));
  } else if (cmd.length() > 0) {
    Serial.print(F("Unknown command: ["));
    Serial.print(cmd);
    Serial.println(F("]  (use 1 or 0)"));
  }
}
```

**توضیح:** خط ورودی خوانده و به صورت رشته با `1` و `0` مقایسه می‌شود. برای `1` پین HIGH، برای `0` پین LOW و برای هر ورودی دیگر پیام خطا چاپ می‌شود.

**نتیجه:** با ارسال `1` پیام `LED ON` و LED روشن می‌شود؛ با `0` پیام `LED OFF` و LED خاموش می‌گردد. ورودی `2` یا متن دیگر پیام `Unknown command` می‌دهد و وضعیت LED را تغییر نمی‌دهد.

### تمرین ۸: روشن شدن با فشار و خاموشی با نگه داشتن

**صورت مسئله:** برنامه‌ای بنویس که اگر دکمه‌ای فشرده شد LED روشن شود و اگر دکمه برای بیش از ۳ ثانیه نگه داشته شد LED خاموش شود.

**مدار:** کلید بین پین ۲ و GND با INPUT_PULLUP؛ LED از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab14_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر دکمه‌ای فشرده شد LED روشن شود و اگر دکمه بیش از
 * 3 ثانیه نگه داشته شد LED خاموش شود.
 *
 * سیم‌بندی: کلید بین D2 و GND (INPUT_PULLUP)
 *           LED -> پین 9 با 220 اهم -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t LED = 9;
const unsigned long HOLD_MS = 3000UL;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_8: press = ON, hold >3 s = OFF"));
}

void loop() {
  /* انتظار برای فشرده شدن */
  while (digitalRead(BUTTON) == HIGH) {
  }
  delay(20);                                  // debounce

  digitalWrite(LED, HIGH);                    // روشن با فشار
  Serial.println(F("Pressed -> LED ON"));

  unsigned long pressStart = millis();
  bool turnedOff = false;

  /* هنگام نگه داشتن، مدت فشار را می‌سنجیم */
  while (digitalRead(BUTTON) == LOW) {
    if (!turnedOff && millis() - pressStart >= HOLD_MS) {
      digitalWrite(LED, LOW);
      turnedOff = true;
      Serial.println(F("Held > 3 s -> LED OFF"));
    }
  }

  if (!turnedOff) {
    Serial.println(F("Released before 3 s -> LED stays ON"));
  }
  delay(200);                                 // جلوگیری از تشخیص تکراری
}
```

**توضیح:** برنامه تا فشار دکمه صبر می‌کند، سپس LED را روشن می‌کند و زمان شروع فشار را ذخیره می‌کند. در حلقهٔ نگه داشتن، اگر مدت از ۳۰۰۰ میلی‌ثانیه بگذرد LED خاموش می‌شود. اگر کلید قبل از ۳ ثانیه رها شود LED روشن می‌ماند.

**نتیجه:** با یک فشار کوتاه، پیام `Pressed -> LED ON` و سپس `Released before 3 s -> LED stays ON` چاپ می‌شود و LED روشن می‌ماند. با نگه داشتن بیش از ۳ ثانیه، `Held > 3 s -> LED OFF` چاپ و LED خاموش می‌شود.

### تمرین ۹: روشن شدن پمپ آب با رطوبت کم

**صورت مسئله:** برنامه‌ای بنویس که اگر مقدار سنسور رطوبت کمتر از ۳۰ باشد یک موتور آب روشن شود.

**مدار:** سنسور رطوبت: VCC به ۵ ولت، GND به GND و خروجی آنالوگ به A3؛ رله فعال-پایین با ورودی به پین ۷؛ پمپ از طریق کنتاکت رله و منبع جداگانه.

```cpp
/*
 * lab14_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر مقدار سنسور رطوبت کمتر از 30٪ بود، یک موتور آب
 * روشن شود.
 *
 * سنسور رطوبت خاک (خازنی یا مقاومتی) -> A3
 * پمپ آب از طریق رله یا ترانزیستور به D7 وصل می‌شود.
 *
 * سیم‌بندی:
 *   سنسور رطوبت: VCC->5V ، GND->GND ، AO->A3
 *   رله: IN->D7 ، VCC->5V ، GND->GND
 *   پمپ: از طریق کنتاکت رله و منبع جداگانه
 *
 * کالیبراسیون: مقدار خام خاک خشک حدود 700 و خاک خیس حدود 300 است؛
 * درصد رطوبت = map(raw, 700, 300, 0, 100) با محدودسازی 0..100.
 */
const uint8_t SENSOR = A3;
const uint8_t PUMP = 7;
const bool PUMP_ACTIVE_LOW = true;
const int DRY_RAW = 700;      // باید برای سنسور خودتان کالیبره شود
const int WET_RAW = 300;

void pumpWrite(bool on) {
  if (PUMP_ACTIVE_LOW) digitalWrite(PUMP, on ? LOW : HIGH);
  else                 digitalWrite(PUMP, on ? HIGH : LOW);
}

int moisturePercent() {
  int raw = analogRead(SENSOR);
  int pct = map(raw, DRY_RAW, WET_RAW, 0, 100);
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return pct;
}

void setup() {
  pinMode(PUMP, OUTPUT);
  pumpWrite(false);
  Serial.begin(9600);
  Serial.println(F("lab14_9: water pump when soil moisture < 30%"));
}

void loop() {
  int pct = moisturePercent();

  if (pct < 30) {                        // شرط روشن شدن پمپ
    pumpWrite(true);
    Serial.print(F("moisture ")); Serial.print(pct);
    Serial.println(F("% < 30% -> PUMP ON"));
  } else if (pct > 40) {                 // هیسترزیس برای جلوگیری از قطع/وصل مکرر
    pumpWrite(false);
    Serial.print(F("moisture ")); Serial.print(pct);
    Serial.println(F("% -> PUMP OFF"));
  } else {
    Serial.print(F("moisture ")); Serial.print(pct);
    Serial.print(F("% -> pump stays "));
    Serial.println(digitalRead(PUMP) == (PUMP_ACTIVE_LOW ? LOW : HIGH) ? F("ON") : F("OFF"));
  }
  delay(1000);
}
```

**توضیح:** مقدار خام با `map(raw, 700, 300, 0, 100)` به درصد رطوبت تبدیل و بین ۰ تا ۱۰۰ محدود می‌شود. برای رطوبت کمتر از ۳۰ درصد پمپ روشن، برای بیشتر از ۴۰ درصد خاموش و بین ۳۰ و ۴۰ درصد وضعیت قبلی حفظ می‌شود. رله فعال-پایین است.

**نتیجه:** برای رطوبت ۲۵٪ پمپ روشن و پیام `PUMP ON` چاپ می‌شود؛ برای ۴۵٪ پمپ خاموش و پیام `PUMP OFF` می‌آید. در ۳۵٪ پمپ وضعیت قبلی خود را حفظ می‌کند. مقدارهای خام ۷۰۰ و ۳۰۰ به ترتیب ۰ و ۱۰۰ درصد در نظر گرفته شده‌اند.

### تمرین ۱۰: توصیهٔ دمایی با دو شرط

**صورت مسئله:** برنامه‌ای بنویس که اگر کاربر دمای زیر ۱۵ درجه را وارد کند پیغام «هوا سرد است» و اگر دما بالای ۳۰ باشد پیغام «هوا گرم است» نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab14_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر کاربر دمای زیر 15 درجه وارد کند پیغام "هوا سرد است"
 * و اگر دما بالای 30 باشد پیغام "هوا گرم است" نمایش داده شود.
 *
 * فقط ارتباط سریال لازم است. متن فارسی UTF-8 است.
 */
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
  Serial.begin(9600);
  Serial.println(F("lab14_10: temperature advice"));
}

void loop() {
  Serial.println(F("Enter temperature in Celsius:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double t = line.toFloat();

  if (t < 15.0) {
    Serial.println(F("هوا سرد است"));
  } else if (t > 30.0) {
    Serial.println(F("هوا گرم است"));
  } else {
    Serial.println(F("هوا معتدل است"));
  }
}
```

**توضیح:** دما با `toFloat` خوانده می‌شود. اگر کمتر از ۱۵ باشد پیام سرد، اگر بیشتر از ۳۰ باشد پیام گرم و در غیر این صورت پیام معتدل چاپ می‌گردد. متن‌ها به صورت UTF-8 ارسال می‌شوند.

**نتیجه:** برای ۱۰ درجه `هوا سرد است`، برای ۳۵ درجه `هوا گرم است` و برای ۲۲ درجه `هوا معتدل است` چاپ می‌شود. دمای دقیقاً ۱۵ یا ۳۰ درجه معتدل است. در Virtual Terminal پروتئوس متن فارسی به صورت بایت‌های ناخوانا دیده می‌شود.

### تمرین ۱۱: بررسی مضرب ۳ بودن

**صورت مسئله:** برنامه‌ای بنویس که یک مقدار از کاربر بگیرد و بررسی کند که آیا مضرب ۳ است یا نه.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab14_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک مقدار از کاربر بگیر و بررسی کن آیا مضرب 3 است یا نه.
 *
 * فقط ارتباط سریال لازم است.
 */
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
  Serial.begin(9600);
  Serial.println(F("lab14_11: multiple of 3?"));
}

void loop() {
  Serial.println(F("Enter an integer:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  long v = strtol(line.c_str(), &end, 10);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Not an integer."));
    return;
  }

  if (v % 3 == 0) {                       // بررسی بخش‌پذیری بر 3
    Serial.print(v); Serial.println(F(" is a multiple of 3"));
  } else {
    Serial.print(v); Serial.print(F(" is NOT a multiple of 3 (remainder "));
    Serial.print(v % 3); Serial.println(F(")"));
  }
}
```

**توضیح:** عدد با `strtol` تجزیه می‌شود و باقی‌ماندهٔ تقسیم بر ۳ بررسی می‌گردد. در صورت صفر بودن باقی‌مانده، پیام مضرب بودن و در غیر این صورت پیام عدم مضرب همراه با باقی‌مانده چاپ می‌شود.

**نتیجه:** برای ۲۱ پیام `21 is a multiple of 3` و برای ۲۰ پیام `20 is NOT a multiple of 3 (remainder 2)` چاپ می‌شود. عدد صفر نیز مضرب ۳ در نظر گرفته می‌شود.

### تمرین ۱۲: تشخیص دو فشار متوالی

**صورت مسئله:** برنامه‌ای بنویس که اگر یک کلید دو بار پشت سر هم فشرده شد یک LED روشن شود.

**مدار:** کلید بین پین ۲ و GND با INPUT_PULLUP؛ LED از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab14_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: اگر یک کلید دو بار پشت سر هم فشرده شد، یک LED روشن شود.
 *
 * پیاده‌سازی: فاصله بین دو فشار باید کمتر از 600 میلی‌ثانیه باشد.
 * سیم‌بندی: کلید بین D2 و GND (INPUT_PULLUP)
 *           LED -> پین 9 با 220 اهم -> GND
 */
const uint8_t BUTTON = 2;
const uint8_t LED = 9;
const unsigned long WINDOW_MS = 600;

unsigned long lastPress = 0;
bool waitingSecond = false;
bool lastState = false;

void setup() {
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab14_12: double-click within 600 ms turns LED on"));
}

void loop() {
  bool now = (digitalRead(BUTTON) == LOW);

  if (now && !lastState) {                    // لبه فشرده شدن
    unsigned long t = millis();

    if (waitingSecond && (t - lastPress <= WINDOW_MS)) {
      digitalWrite(LED, HIGH);                // دو فشار پشت سر هم
      Serial.println(F("double press -> LED ON"));
      waitingSecond = false;
    } else {
      waitingSecond = true;                   // اولین فشار
      Serial.println(F("first press..."));
    }
    lastPress = t;
    delay(25);                                // debounce
  }
  lastState = now;

  /* اگر پنجره گذشت، انتظار دومین فشار منقضی می‌شود */
  if (waitingSecond && (millis() - lastPress > WINDOW_MS)) {
    waitingSecond = false;
    Serial.println(F("window expired (single press)"));
  }

  /* روشن ماندن LED تا فشار بعدی؛ برای خاموش کردن، یک بار ریست کنید */
}
```

**توضیح:** هر لبهٔ فشرده شدن ثبت می‌شود. اگر فشار دوم در فاصلهٔ کمتر از ۶۰۰ میلی‌ثانیه از فشار اول باشد، LED روشن می‌شود. در غیر این صورت فشار اول شروع یک پنجرهٔ جدید است و پس از گذشت ۶۰۰ میلی‌ثانیه پنجره منقضی می‌شود.

**نتیجه:** با دو فشار سریع، پیام `double press -> LED ON` چاپ و LED روشن می‌ماند. با یک فشار تنها پس از ۶۰۰ میلی‌ثانیه پیام `window expired (single press)` می‌آید و LED خاموش می‌ماند. LED پس از روشن شدن تا ریست روشن می‌ماند.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | تشخیص زوج یا فرد با if | تشخیص زوج و فرد با باقی‌ماندهٔ تقسیم بر ۲ |
| ۲ | روشن شدن LED بالای ۳۰ درجه | آستانهٔ بالای ۳۰ درجه برای روشن شدن LED |
| ۳ | هشدار نور کم | هشدار و روشن شدن LED زیر ADC 400 |
| ۴ | تغییر رنگ قرمز و آبی با دکمه | تغییر قرمز و آبی با هر فشار دکمه |
| ۵ | بررسی نام علی | پذیرش نام علی با دو شکل حرف ی |
| ۶ | هیسترزیس روشنایی با دو آستانه | روشن بالای ۵۰، خاموش زیر ۲۰ و حفظ حالت در میانه |
| ۷ | فرمان روشن و خاموش با ۱ و ۰ | کنترل روشن و خاموش با فرمان‌های ۱ و ۰ |
| ۸ | روشن شدن با فشار و خاموشی با نگه داشتن | فشار کوتاه روشن، نگه داشتن بیش از ۳ ثانیه خاموش |
| ۹ | روشن شدن پمپ آب با رطوبت کم | پمپ روشن زیر ۳۰٪ و خاموش بالای ۴۰٪ |
| ۱۰ | توصیهٔ دمایی با دو شرط | سه پیام سرد، گرم و معتدل بر اساس دما |
| ۱۱ | بررسی مضرب ۳ بودن | تشخیص مضرب ۳ با باقی‌ماندهٔ تقسیم |
| ۱۲ | تشخیص دو فشار متوالی | دو فشار در کمتر از ۶۰۰ میلی‌ثانیه LED را روشن می‌کند |

## ۷. تحلیل

در ساختار `if / else if / else` ترتیب شرط‌ها تعیین‌کننده است. در تمرین ۱۰ اگر شرط گرم قبل از سرد بررسی می‌شد، برای دماهای پایین هم می‌توانست رفتار اشتباه ایجاد کند؛ اما چون شرط‌ها بازه‌های جدا دارند و به ترتیب بررسی می‌شوند، خروجی درست است.

در تمرین‌های ۶ و ۹، دو آستانهٔ جدا برای روشن و خاموش شدن باعث هیسترزیس می‌شود. این کار از نوسان خروجی هنگام قرار گرفتن مقدار نزدیک یک آستانه جلوگیری می‌کند و برای کنترل دما، نور و رطوبت ضروری است.

در تمرین ۸، نگه داشتن دکمه با حلقهٔ انتظار بررسی می‌شود؛ در این مدت برنامه کار دیگری انجام نمی‌دهد. برای یک LED ساده کافی است، اما در برنامه‌های چندوظیفه‌ای باید از `millis` استفاده شود.

در تمرین ۵، مقایسهٔ رشتهٔ فارسی به کدگذاری UTF-8 و شکل حرف «ی» وابسته است. کد هر دو شکل عربی و فارسی را می‌پذیرد و فاصله و نیم‌فاصله را حذف می‌کند؛ این کار احتمال خطا را کم می‌کند.

در تمرین ۹، مقدارهای ۷۰۰ و ۳۰۰ برای کالیبراسیون سنسور رطوبت فرض شده‌اند. این اعداد برای هر سنسور و خاک متفاوت‌اند و باید با اندازه‌گیری واقعی تنظیم شوند.

## ۸. نتیجه‌گیری

دستور if امکان تصمیم‌گیری بر اساس ورودی‌های دیجیتال، آنالوگ و متنی را فراهم می‌کند. در این آزمایش، شرط‌های ساده، زنجیره‌ای و هیسترزیسی پیاده شد و رفتار LED، رنگ، پمپ و پیام‌های سریال مطابق تعریف بود. انتخاب مرزها، ترتیب شرط‌ها و شکل دادهٔ ورودی، سه نکتهٔ کلیدی درستی تصمیم‌گیری هستند.

## ۹. پیشنهادات

- ۱. برای کنترل دما و رطوبت، آستانه‌ها با اندازه‌گیری واقعی کالیبره شوند.
- ۲. در برنامه‌های چندوظیفه‌ای به جای حلقه‌های انتظار از millis و ماشین حالت استفاده شود.
- ۳. برای مقایسهٔ رشتهٔ فارسی، شکل‌های مختلف حروف و نیم‌فاصله نرمال‌سازی شوند.
- ۴. در کنترل پمپ و رله، هیسترزیس و حداقل زمان بین قطع و وصل در نظر گرفته شود.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ چهاردهم: استفاده از if در برنامه‌نویسی آردوینو، ۳۰ آذر ۱۴۰۵.
- ۲. Arduino Reference: if, else, comparison operators, digitalRead, millis (arduino.cc).
- ۳. Analog Devices TMP36 Datasheet.
- ۴. Microchip ATmega328P Datasheet.
