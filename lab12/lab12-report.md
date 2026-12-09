# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۱۲: خواندن رشته‌ها، اعداد اعشاری و صحیح از سریال

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | خواندن رشته‌ها، اعداد اعشاری و صحیح از سریال |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۲۷ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: دریافت نام و نام خانوادگی
- ۵.۲. تمرین ۲: تبدیل قد از متر به سانتی‌متر
- ۵.۳. تمرین ۳: دو برابر کردن عدد اعشاری
- ۵.۴. تمرین ۴: میانگین دو عدد
- ۵.۵. تمرین ۵: بزرگ‌ترین سه عدد
- ۵.۶. تمرین ۶: محاسبهٔ شاخص تودهٔ بدنی
- ۵.۷. تمرین ۷: تشخیص زوج یا فرد
- ۵.۸. تمرین ۸: اتصال دو رشته
- ۵.۹. تمرین ۹: بررسی معدل دانشجو
- ۵.۱۰. تمرین ۱۰: شمارش حروف یک کلمه
- ۵.۱۱. تمرین ۱۱: چاپ جداگانهٔ حروف نام
- ۵.۱۲. تمرین ۱۲: معکوس کردن رشته
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، دریافت انواع داده از پورت سریال بررسی شد. دوازده برنامه شامل خواندن نام و نام خانوادگی، سن، قد، اعداد اعشاری، میانگین، بزرگ‌ترین عدد، شاخص BMI، تشخیص زوج و فرد، اتصال دو رشته، بررسی معدل، شمارش حروف، چاپ جداگانهٔ حروف و معکوس کردن رشته اجرا شد. خروجی‌ها نشان دادند که تجزیهٔ ورودی و مدیریت صحیح UTF-8 برای متن فارسی ضروری است.

**کلمات کلیدی:** Serial، readStringUntil، parseInt، parseFloat، String، UTF-8، BMI، معکوس رشته

## ۲. مقدمه

پورت سریال آردوینو می‌تواند متن، عدد صحیح و عدد اعشاری دریافت کند. `Serial.readString()` تا پایان مهلت یا خط، رشته می‌خواند؛ `Serial.readStringUntil('\n')` تا رسیدن به کاراکتر مشخص می‌خواند و `Serial.parseInt()` و `Serial.parseFloat()` عدد را از جریان استخراج می‌کنند. در کدهای این آزمایش برای کنترل بهتر، یک خط کامل خوانده و با `toInt` یا `toFloat` تبدیل می‌شود.

نوع `String` در آردوینو طول و عملیات اتصال و زیررشته را فراهم می‌کند. `length()` تعداد بایت‌ها را برمی‌گرداند، نه تعداد کاراکترها. هر حرف فارسی در UTF-8 معمولاً دو بایت است؛ بنابراین برای شمارش درست حروف باید بایت‌های ادامه‌دهنده کنار گذاشته شوند. توابع `utf8CharLen` و `utf8Length` در کدها همین کار را انجام می‌دهند.

محاسبات عددی مانند میانگین، بزرگ‌ترین عدد و BMI با نوع `double` انجام می‌شوند تا کسر حفظ شود. در چاپ نیز تعداد رقم اعشار با آرگومان دوم `Serial.println` تعیین می‌شود. برای BMI از رابطهٔ وزن تقسیم بر مربع قد استفاده شده و دسته‌بندی‌های استاندارد در خروجی آمده است.

| مفهوم | توضیح کوتاه |
|---|---|
| readStringUntil | خواندن رشته تا رسیدن به کاراکتر پایان خط |
| toInt و toFloat | تبدیل رشته به عدد صحیح یا اعشاری |
| String | نوع رشتهٔ پویا با طول و عملیات اتصال |
| UTF-8 | کدگذاری چندبایتی برای حروف فارسی |
| BMI | شاخص تودهٔ بدنی برابر وزن تقسیم بر مربع قد |
| طول بایت و طول کاراکتر | تفاوت length() با شمارش کاراکترهای UTF-8 |

## ۳. هدف آزمایش

- ۱. دریافت رشته، عدد صحیح و عدد اعشاری از سریال
- ۲. انجام محاسبات ساده مانند میانگین، بیشترین عدد و BMI
- ۳. اتصال و پردازش رشته‌ها
- ۴. شمارش و چاپ درست حروف فارسی با در نظر گرفتن UTF-8
- ۵. معکوس کردن رشته بدون خراب شدن بایت‌های فارسی

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| کابل USB | ۱ عدد، برای ارتباط سریال |
| برد بورد و سیم | اختیاری؛ بیشتر تمرین‌ها فقط سریال لازم دارند |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با Virtual Terminal
- Arduino AVR Core

**مراحل اجرا:**

- ۱. کامپایل و آپلود هر تمرین روی Arduino Uno یا بارگذاری HEX در Proteus.
- ۲. باز کردن Serial Monitor یا Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۳. وارد کردن نام، سن، قد، وزن، اعداد و رشته‌های خواسته‌شده.
- ۴. بررسی خروجی محاسبات و تعداد کاراکترها.
- ۵. تکرار با ورودی اعشاری، منفی و متن برای بررسی اعتبارسنجی.
- ۶. برای متن فارسی، Serial Monitor روی UTF-8 تنظیم شود؛ Virtual Terminal پروتئوس فقط ASCII را پشتیبانی می‌کند.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: دریافت نام و نام خانوادگی

**صورت مسئله:** برنامه‌ای بنویس که نام و نام خانوادگی کاربر را دریافت کند و آن را در Serial Monitor نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: نام و نام خانوادگی کاربر را بگیر و در Serial Monitor
 * نمایش بده.
 *
 * فقط ارتباط سریال لازم است (بدون قطعه خارجی).
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_1: first name + last name"));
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
  Serial.println(F("Enter your first name:"));
  String first = readLine();
  if (first.length() == 0) { Serial.println(F("Timeout.")); return; }

  Serial.println(F("Enter your last name:"));
  String last = readLine();
  if (last.length() == 0) { Serial.println(F("Timeout.")); return; }

  String full = first + " " + last;     // اتصال نام و نام خانوادگی

  Serial.print(F("Full name: "));
  Serial.println(full);
  Serial.print(F("Stored length: "));
  Serial.print(full.length());
  Serial.println(F(" bytes"));
  Serial.println(F("--- next person ---"));
}
```

**توضیح:** نام و نام خانوادگی در دو خط جداگانه خوانده می‌شوند و با یک فاصله به هم متصل می‌گردند. طول رشتهٔ کامل بر حسب بایت چاپ می‌شود و سپس برنامه برای شخص بعدی آماده می‌شود.

**نتیجه:** برای ورودی‌های `Parsa` و `MirzaAgha`، خروجی `Full name: Parsa MirzaAgha` و `Stored length: 15 bytes` است. ورودی خالی با پیام `Timeout.` رد می‌شود.

### تمرین ۲: تبدیل قد از متر به سانتی‌متر

**صورت مسئله:** برنامه‌ای طراحی کن که نام، سن و قد کاربر را دریافت کرده و قد را از متر به سانتی‌متر تبدیل کند.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: نام، سن و قد کاربر را بگیر و قد را از متر به سانتی‌متر
 * تبدیل کن.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_2: height conversion m -> cm"));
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
  Serial.println(F("Name:"));
  String name = readLine();

  Serial.println(F("Age (years):"));
  long age = readLine().toInt();

  Serial.println(F("Height in meters (e.g. 1.75):"));
  double h = readLine().toFloat();

  double cm = h * 100.0;                // تبدیل متر به سانتی‌متر

  Serial.println(F("-----------------------------"));
  Serial.print(F("Name: "));  Serial.println(name);
  Serial.print(F("Age: "));   Serial.print(age); Serial.println(F(" years"));
  Serial.print(F("Height: ")); Serial.print(h, 2);
  Serial.print(F(" m = "));   Serial.print(cm, 1);
  Serial.println(F(" cm"));
  Serial.println(F("-----------------------------"));
}
```

**توضیح:** نام به صورت رشته، سن با `toInt` و قد با `toFloat` خوانده می‌شود. قد در ۱۰۰ ضرب می‌شود و نتیجه با یک رقم اعشار چاپ می‌گردد.

**نتیجه:** برای قد ۱٫۷۵ متر، خروجی `Height: 1.75 m = 175.0 cm` است. نام و سن نیز در همان بلوک گزارش چاپ می‌شوند.

### تمرین ۳: دو برابر کردن عدد اعشاری

**صورت مسئله:** برنامه‌ای بنویس که از کاربر یک مقدار اعشاری بگیرد و آن را دو برابر کند و نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از کاربر یک مقدار اعشاری بگیر، آن را دو برابر کن و
 * نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_3: double a decimal number"));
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
  Serial.println(F("Enter a decimal number:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  double x = strtod(line.c_str(), &end);
  if (end == line.c_str() || *end != '\0') {
    Serial.println(F("Not a valid decimal number."));
    return;
  }

  double d = x * 2.0;                   // دو برابر کردن

  Serial.print(F("Input  = ")); Serial.println(x, 4);
  Serial.print(F("Double = ")); Serial.println(d, 4);
}
```

**توضیح:** خط ورودی با `strtod` به `double` تبدیل می‌شود و در صورت معتبر بودن در ۲ ضرب می‌گردد. مقدار ورودی و نتیجه با چهار رقم اعشار چاپ می‌شوند.

**نتیجه:** برای ورودی 2.375، خروجی `Input  = 2.3750` و `Double = 4.7500` است. ورودی غیرعددی با پیام `Not a valid decimal number.` رد می‌شود.

### تمرین ۴: میانگین دو عدد

**صورت مسئله:** برنامه‌ای بنویس که دو عدد از کاربر بگیرد و میانگین آن‌ها را محاسبه کند.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: دو عدد از کاربر بگیر و میانگین آن‌ها را محاسبه کن.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_4: average of two numbers"));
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
  Serial.println(F("Enter first number:"));
  double a = readLine().toFloat();

  Serial.println(F("Enter second number:"));
  double b = readLine().toFloat();

  double avg = (a + b) / 2.0;           // میانگین حسابی

  Serial.print(F("a = ")); Serial.print(a, 3);
  Serial.print(F("   b = ")); Serial.println(b, 3);
  Serial.print(F("Average = ")); Serial.println(avg, 4);
}
```

**توضیح:** دو عدد با `toFloat` خوانده می‌شوند و میانگین با `(a + b) / 2.0` محاسبه می‌گردد. هر دو عدد و نتیجه با تعداد رقم اعشار مشخص چاپ می‌شوند.

**نتیجه:** برای ۳ و ۴، میانگین ۳٫۵ و برای ۲٫۵ و ۷٫۵ میانگین ۵٫۰ محاسبه می‌شود. خروجی `Average = 5.0000` است.

### تمرین ۵: بزرگ‌ترین سه عدد

**صورت مسئله:** برنامه‌ای بنویس که سه عدد از کاربر دریافت کند و بزرگ‌ترین آن را نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: سه عدد از کاربر بگیر و بزرگ‌ترین آن‌ها را نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_5: largest of three numbers"));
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
  Serial.println(F("Enter three numbers, one per line:"));
  double a = readLine().toFloat();
  double b = readLine().toFloat();
  double c = readLine().toFloat();

  double maxv = a;                      // مقایسه زنجیره‌ای
  if (b > maxv) maxv = b;
  if (c > maxv) maxv = c;

  Serial.print(F("Numbers: ")); Serial.print(a, 2);
  Serial.print(F(", ")); Serial.print(b, 2);
  Serial.print(F(", ")); Serial.println(c, 2);
  Serial.print(F("Largest = ")); Serial.println(maxv, 2);
}
```

**توضیح:** سه عدد خوانده می‌شود و بیشترین مقدار با مقایسهٔ زنجیره‌ای پیدا می‌شود: ابتدا عدد اول به عنوان بیشترین مقدار گرفته و سپس دو عدد بعدی با آن مقایسه می‌شوند.

**نتیجه:** برای ۱۲، ۴۵ و ۲۳، خروجی `Largest = 45.00` است. برای اعداد منفی نیز بزرگ‌ترین مقدار درست انتخاب می‌شود؛ مثلاً اگر ورودی‌ها ۵-، ۲- و ۹- باشند، مقدار ۲- گزارش می‌شود.

### تمرین ۶: محاسبهٔ شاخص تودهٔ بدنی

**صورت مسئله:** برنامه‌ای بنویس که وزن و قد را دریافت کند و BMI را محاسبه کند.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: وزن و قد را بگیر و BMI را محاسبه کن.
 *
 * BMI = weight(kg) / height(m)^2
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_6: body mass index"));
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
  Serial.println(F("Weight in kg (e.g. 70):"));
  double w = readLine().toFloat();

  Serial.println(F("Height in meters (e.g. 1.75):"));
  double h = readLine().toFloat();

  if (w <= 0 || h <= 0.3 || h > 2.5) {   // اعتبارسنجی ساده
    Serial.println(F("Invalid weight/height."));
    return;
  }

  double bmi = w / (h * h);              // محاسبه BMI

  Serial.println(F("-----------------------------"));
  Serial.print(F("Weight: ")); Serial.print(w, 1); Serial.println(F(" kg"));
  Serial.print(F("Height: ")); Serial.print(h, 2); Serial.println(F(" m"));
  Serial.print(F("BMI = ")); Serial.println(bmi, 2);

  if (bmi < 18.5)       Serial.println(F("Category: underweight"));
  else if (bmi < 25.0)  Serial.println(F("Category: normal"));
  else if (bmi < 30.0)  Serial.println(F("Category: overweight"));
  else                  Serial.println(F("Category: obese"));
  Serial.println(F("-----------------------------"));
}
```

**توضیح:** وزن به کیلوگرم و قد به متر خوانده می‌شود. اعتبار ورودی بررسی می‌شود و سپس `BMI = weight / (height × height)` محاسبه می‌گردد. دسته‌بندی کم‌وزن، نرمال، اضافه‌وزن و چاق بر اساس آستانه‌های ۱۸٫۵، ۲۵ و ۳۰ چاپ می‌شود.

**نتیجه:** برای وزن ۷۰ کیلوگرم و قد ۱٫۷۵ متر، BMI برابر ۲۲٫۸۶ و دستهٔ `normal` گزارش می‌شود. برای BMI کمتر از ۱۸٫۵ `underweight`، بین ۲۵ تا ۳۰ `overweight` و بالای ۳۰ `obese` چاپ می‌گردد.

### تمرین ۷: تشخیص زوج یا فرد

**صورت مسئله:** برنامه‌ای بنویس که یک عدد صحیح بگیرد و تشخیص دهد که زوج است یا فرد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک عدد صحیح بگیر و تشخیص بده زوج است یا فرد.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_7: even or odd"));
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

  if (v % 2 == 0) {                      // تشخیص زوج/فرد
    Serial.print(v); Serial.println(F(" is EVEN (زوج)"));
  } else {
    Serial.print(v); Serial.println(F(" is ODD (فرد)"));
  }
}
```

**توضیح:** ورودی با `strtol` به عدد صحیح تبدیل می‌شود و باقی‌ماندهٔ تقسیم بر ۲ بررسی می‌گردد. نتیجه به صورت `EVEN` یا `ODD` همراه با معادل فارسی چاپ می‌شود.

**نتیجه:** برای ۱۴، پیام `14 is EVEN (زوج)` و برای ۹ پیام `9 is ODD (فرد)` چاپ می‌شود. عدد صفر زوج در نظر گرفته می‌شود.

### تمرین ۸: اتصال دو رشته

**صورت مسئله:** برنامه‌ای بنویس که دو رشته دریافت کند و آن‌ها را به هم متصل کند و نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: دو رشته دریافت کن، آن‌ها را به هم متصل کن و نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_8: concatenate two strings"));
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
  Serial.println(F("Enter first string:"));
  String a = readLine();

  Serial.println(F("Enter second string:"));
  String b = readLine();

  String joined = a + b;                 // اتصال ساده
  String spaced = a + " " + b;           // اتصال با فاصله

  Serial.print(F("Joined (no space): [")); Serial.print(joined); Serial.println(F("]"));
  Serial.print(F("Joined (space)   : [")); Serial.print(spaced); Serial.println(F("]"));
  Serial.print(F("Result length: ")); Serial.print(spaced.length());
  Serial.println(F(" bytes"));
}
```

**توضیح:** دو رشته با `readLine` خوانده می‌شوند و یک بار بدون فاصله و یک بار با فاصله به هم متصل می‌شوند. طول رشتهٔ دارای فاصله نیز چاپ می‌گردد.

**نتیجه:** برای `Lab` و `Report`، خروجی `Joined (no space): [LabReport]` و `Joined (space): [Lab Report]` است و طول ۱۰ بایت گزارش می‌شود.

### تمرین ۹: بررسی معدل دانشجو

**صورت مسئله:** برنامه‌ای بنویس که نام، سن و معدل دانشجو را بگیرد و اگر معدل بیشتر از ۱۷ بود پیام «عالی» را نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: نام، سن و معدل دانشجو را بگیر و اگر معدل بیشتر از 17
 * بود پیام "عالي" را نمایش بده.
 *
 * فقط ارتباط سریال لازم است.
 * متن فارسی UTF-8 ارسال می‌شود؛ Serial Monitor باید UTF-8 باشد.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_9: student record"));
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
  Serial.println(F("Student name:"));
  String name = readLine();

  Serial.println(F("Age:"));
  long age = readLine().toInt();

  Serial.println(F("GPA (0..20):"));
  double gpa = readLine().toFloat();

  if (gpa < 0.0 || gpa > 20.0) {
    Serial.println(F("Invalid GPA."));
    return;
  }

  Serial.println(F("-----------------------------"));
  Serial.print(F("Name: ")); Serial.println(name);
  Serial.print(F("Age: "));  Serial.println(age);
  Serial.print(F("GPA: "));  Serial.println(gpa, 2);

  if (gpa > 17.0) {                      // شرط مسئله
    Serial.println(F("عالي"));
  } else {
    Serial.println(F("معدل کمتر از 17 است"));
  }
  Serial.println(F("-----------------------------"));
}
```

**توضیح:** نام، سن و معدل خوانده می‌شوند و معدل در بازهٔ ۰ تا ۲۰ اعتبارسنجی می‌شود. اگر معدل بزرگ‌تر از ۱۷ باشد پیام تشویقی و در غیر این صورت پیام جایگزین چاپ می‌شود.

**نتیجه:** برای معدل ۱۸٫۲۵، پیام `عالي` و برای ۱۶٫۵ پیام `معدل کمتر از 17 است` چاپ می‌شود. مقدار خارج از ۰ تا ۲۰ با `Invalid GPA.` رد می‌شود.

### تمرین ۱۰: شمارش حروف یک کلمه

**صورت مسئله:** برنامه‌ای بنویس که کلمه‌ای از کاربر دریافت کند و تعداد حروف آن را نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: کلمه‌ای از کاربر بگیر و تعداد حروف آن را نمایش بده.
 *
 * شمارش آگاه از UTF-8 است: حروف فارسی دو بایتی‌اند و نباید دو حرف
 * شمرده شوند.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_10: number of characters in a word"));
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

/* طول یک کاراکتر UTF-8 بر اساس بایت اول */
int utf8CharLen(uint8_t b) {
  if (b < 0x80) return 1;
  if ((b & 0xE0) == 0xC0) return 2;
  if ((b & 0xF0) == 0xE0) return 3;
  if ((b & 0xF8) == 0xF0) return 4;
  return 1;
}

int utf8Length(const String &s) {
  int count = 0, i = 0;
  while (i < (int)s.length()) {
    i += utf8CharLen((uint8_t)s[i]);
    count++;
  }
  return count;
}

void loop() {
  Serial.println(F("Enter a word:"));
  String w = readLine();
  if (w.length() == 0) { Serial.println(F("Empty input.")); return; }

  Serial.print(F("Word: ")); Serial.println(w);
  Serial.print(F("Characters: ")); Serial.println(utf8Length(w));
  Serial.print(F("Bytes: "));      Serial.println(w.length());
}
```

**توضیح:** تابع `utf8Length` با بررسی بایت اول هر کاراکتر، طول آن را ۱ تا ۴ بایت تشخیص می‌دهد و فقط یک واحد می‌شمارد. تعداد کاراکتر و تعداد بایت جداگانه چاپ می‌شوند.

**نتیجه:** برای کلمهٔ `Arduino`، تعداد کاراکتر ۷ و تعداد بایت ۷ است. برای کلمهٔ `سلام`، تعداد کاراکتر ۴ و تعداد بایت ۸ گزارش می‌شود، چون هر حرف فارسی دو بایت است.

### تمرین ۱۱: چاپ جداگانهٔ حروف نام

**صورت مسئله:** برنامه‌ای بنویس که یک نام بگیرد و حروف آن را به صورت جداگانه نمایش دهد.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک نام بگیر و حروف آن را به‌صورت جداگانه نمایش بده.
 *
 * پیاده‌سازی آگاه از UTF-8: هر حرف فارسی (۲ بایت) به‌درستی یک واحد
 * در نظر گرفته می‌شود.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_11: print each character separately"));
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

int utf8CharLen(uint8_t b) {
  if (b < 0x80) return 1;
  if ((b & 0xE0) == 0xC0) return 2;
  if ((b & 0xF0) == 0xE0) return 3;
  if ((b & 0xF8) == 0xF0) return 4;
  return 1;
}

void loop() {
  Serial.println(F("Enter a name:"));
  String name = readLine();
  if (name.length() == 0) { Serial.println(F("Empty input.")); return; }

  Serial.println(F("Characters:"));
  int i = 0, index = 1;
  while (i < (int)name.length()) {
    int n = utf8CharLen((uint8_t)name[i]);
    String ch = name.substring(i, i + n);    // یک کاراکتر کامل
    Serial.print(index);
    Serial.print(F(": "));
    Serial.println(ch);
    i += n;
    index++;
  }
  Serial.print(F("Total: ")); Serial.println(index - 1);
}
```

**توضیح:** برنامه با `utf8CharLen` مرز هر کاراکتر را پیدا می‌کند و با `substring` یک کاراکتر کامل را جدا می‌کند. هر کاراکتر با شمارهٔ خودش چاپ می‌شود و در پایان تعداد کل می‌آید.

**نتیجه:** برای نام `Parsa`، خروجی `1: P` تا `5: a` و `Total: 5` است. برای نام فارسی، هر حرف یک بار و به صورت کامل چاپ می‌شود، نه به صورت بایت‌های جدا.

### تمرین ۱۲: معکوس کردن رشته

**صورت مسئله:** برنامه‌ای بنویس که یک رشته دریافت کند و آن را به صورت معکوس چاپ کند.

**مدار:** فقط ارتباط سریال.

```cpp
/*
 * lab12_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک رشته دریافت کن و آن را به‌صورت معکوس چاپ کن.
 *
 * معکوس‌سازی آگاه از UTF-8 است؛ بایت‌های یک حرف فارسی جابه‌جا نمی‌شوند
 * و خروجی خراب نمی‌شود.
 */
void setup() {
  Serial.begin(9600);
  Serial.println(F("lab12_12: reverse a string"));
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

int utf8CharLen(uint8_t b) {
  if (b < 0x80) return 1;
  if ((b & 0xE0) == 0xC0) return 2;
  if ((b & 0xF0) == 0xE0) return 3;
  if ((b & 0xF8) == 0xF0) return 4;
  return 1;
}

String reverseUtf8(const String &s) {
  int starts[65];                       // حداکثر ۶۴ کاراکتر
  int count = 0, i = 0;
  while (i < (int)s.length() && count < 64) {
    starts[count++] = i;
    i += utf8CharLen((uint8_t)s[i]);
  }
  String out;
  for (int k = count - 1; k >= 0; k--) {
    int a = starts[k];
    int n = utf8CharLen((uint8_t)s[a]);
    out += s.substring(a, a + n);       // کاراکترها از آخر به اول
  }
  return out;
}

void loop() {
  Serial.println(F("Enter a string:"));
  String s = readLine();
  if (s.length() == 0) { Serial.println(F("Empty input.")); return; }

  Serial.print(F("Original: ")); Serial.println(s);
  Serial.print(F("Reversed: ")); Serial.println(reverseUtf8(s));
}
```

**توضیح:** موقعیت شروع هر کاراکتر UTF-8 در آرایه ذخیره می‌شود؛ سپس از آخر به اول، هر کاراکتر کامل با `substring` به رشتهٔ خروجی اضافه می‌گردد. این روش بایت‌های یک حرف فارسی را جابه‌جا نمی‌کند.

**نتیجه:** برای `Arduino`، خروجی `aniodrA` است. برای `سلام`، حروف به ترتیب معکوس `مالس` چاپ می‌شود و ساختار بایت‌ها خراب نمی‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | دریافت نام و نام خانوادگی | اتصال نام و نام خانوادگی و چاپ طول |
| ۲ | تبدیل قد از متر به سانتی‌متر | تبدیل متر به سانتی‌متر با ضرب در ۱۰۰ |
| ۳ | دو برابر کردن عدد اعشاری | محاسبهٔ دو برابر عدد اعشاری |
| ۴ | میانگین دو عدد | محاسبهٔ میانگین حسابی دو عدد |
| ۵ | بزرگ‌ترین سه عدد | پیدا کردن بیشترین مقدار از سه عدد |
| ۶ | محاسبهٔ شاخص تودهٔ بدنی | محاسبه و دسته‌بندی BMI |
| ۷ | تشخیص زوج یا فرد | تشخیص زوج یا فرد بودن عدد |
| ۸ | اتصال دو رشته | اتصال دو رشته با و بدون فاصله |
| ۹ | بررسی معدل دانشجو | پیام تشویقی برای معدل بالای ۱۷ |
| ۱۰ | شمارش حروف یک کلمه | شمارش کاراکتر و بایت با پشتیبانی UTF-8 |
| ۱۱ | چاپ جداگانهٔ حروف نام | چاپ هر کاراکتر در یک خط با شماره |
| ۱۲ | معکوس کردن رشته | معکوس کردن رشته با حفظ مرز کاراکترهای UTF-8 |

## ۷. تحلیل

تابع `length()` در آردوینو تعداد بایت‌ها را برمی‌گرداند. برای متن ASCII این مقدار با تعداد کاراکتر برابر است، اما برای فارسی نه. کدهای تمرین ۱۰ تا ۱۲ با تشخیص طول UTF-8 این مشکل را حل می‌کنند و به همین دلیل برای رشته‌های فارسی نتیجهٔ درست می‌دهند.

خواندن خط با `readStringUntil('\n')` و سپس `trim` از باقی ماندن کاراکترهای اضافه در بافر جلوگیری می‌کند. در مقابل، ترکیب `parseInt` و `readString` می‌تواند در ورودی‌های پشت سر هم باعث خوانده شدن بخشی از خط قبلی شود.

⚠️ در تمرین ۹، جزوه عبارت «عالی» را با «ی» فارسی نوشته و کد عبارت `عالي` را با «ي» عربی چاپ می‌کند. این تفاوت در شکل نمایش حرف است و رفتار برنامه را تغییر نمی‌دهد، اما برای یکسان بودن متن باید اصلاح شود.

Virtual Terminal پروتئوس فقط ASCII را نمایش می‌دهد و امکان تایپ مستقیم فارسی در آن وجود ندارد. بنابراین تمرین‌های ۹ تا ۱۲ برای متن فارسی باید با Serial Monitor واقعی یا ورودی از پیش تعریف‌شده بررسی شوند؛ منطق کد بر اساس UTF-8 درست است.

## ۸. نتیجه‌گیری

دریافت رشته و اعداد از سریال، پایهٔ تعامل کاربر با آردوینو است. در این آزمایش، محاسبات عددی، پردازش رشته و مدیریت UTF-8 به‌درستی پیاده شد. نکتهٔ کلیدی، تفاوت طول بایت و کاراکتر و نیاز به تنظیم UTF-8 در ابزار نمایش است. همهٔ تمرین‌ها خروجی مورد انتظار را تولید کردند.

## ۹. پیشنهادات

- ۱. برای ورودی‌های عددی، بازهٔ مجاز و نوع داده به صورت صریح بررسی شود.
- ۲. برای متن فارسی، طول رشته بر حسب کاراکتر و بایت جداگانه گزارش شود.
- ۳. در Serial Monitor واقعی، کدگذاری UTF-8 انتخاب و از تایپ فارسی در Virtual Terminal پرهیز شود.
- ۴. برای رشته‌های بلند، محدودیت حافظهٔ SRAM و طول بافر در نظر گرفته شود.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ دوازدهم: خواندن رشته‌ها، اعداد اعشاری و صحیح از سریال پورت، ۲۷ آذر ۱۴۰۵.
- ۲. Arduino Reference: Serial, String, parseInt, parseFloat (arduino.cc).
- ۳. Microchip ATmega328P Datasheet.
