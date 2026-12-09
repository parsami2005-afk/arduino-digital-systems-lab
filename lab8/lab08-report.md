# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۸: اعمال ولتاژهای آنالوگ و PWM در آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | اعمال ولتاژهای آنالوگ و PWM در آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۲۱ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: تنظیم روشنایی با ورودی سریال
- ۵.۲. تمرین ۲: چشمک با شدت متفاوت در هر بار
- ۵.۳. تمرین ۳: تبدیل ولتاژ به مقدار analogWrite
- ۵.۴. تمرین ۴: تنفس نوری LED
- ۵.۵. تمرین ۵: شدت روشنایی به درصد
- ۵.۶. تمرین ۶: اعمال ولتاژ به LED و گزارش ولتاژ متوسط
- ۵.۷. تمرین ۷: شدت مستقل قرمز و زرد
- ۵.۸. تمرین ۸: پالس‌های زمان‌دار با چهار شدت
- ۵.۹. تمرین ۹: تغییر روشنایی با هر ولتاژ جدید
- ۵.۱۰. تمرین ۱۰: تبدیل ولتاژ با تابع اختصاصی
- ۵.۱۱. تمرین ۱۱: جاروب ۰ تا ۲۵۵ با نمایش وضعیت
- ۵.۱۲. تمرین ۱۲: روشنایی متغیر زمان‌دار و تغییر وضعیت
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، خروجی PWM آردوینو برای تنظیم شدت روشنایی LED بررسی شد. دوازده تمرین شامل تنظیم روشنایی با ورودی سریال، تبدیل ولتاژ به مقدار `analogWrite`، تنفس نوری، اعمال شدت‌های پله‌ای و کنترل مستقل دو LED پیاده‌سازی شد. نتیجه نشان داد که با تغییر دیوتی‌سیکل، ولتاژ متوسط خروجی و در نتیجه روشنایی LED به صورت کنترل‌شده تغییر می‌کند.

**کلمات کلیدی:** PWM، analogWrite، دیوتی‌سیکل، ولتاژ متوسط، روشنایی LED، map

## ۲. مقدمه

پین‌های دیجیتال آردوینو فقط دو سطح ۰ و ۵ ولت تولید می‌کنند، اما با `analogWrite` می‌توان با روشن و خاموش کردن سریع پین، یک ولتاژ متوسط ساخت. مقدار `analogWrite` بین ۰ تا ۲۵۵ است؛ ۰ یعنی همیشه خاموش، ۲۵۵ یعنی همیشه روشن و مقدارهای میانی نسبت زمان روشن بودن (دیوتی‌سیکل) را تعیین می‌کنند. رابطهٔ مستقیم مقدار نوشتن و ولتاژ متوسط چنین است: V_avg = (value / 255) × 5.

برای تبدیل یک ولتاژ دلخواه بین ۰ تا ۵ ولت به مقدار PWM، از ضریب ۵۱ استفاده می‌شود: value = V × 51. این ضریب از ۲۵۵ تقسیم بر ۵ به دست می‌آید. در کد‌ها گاهی همین رابطه به صورت `v / 5.0 * 255.0` نوشته شده است که نتیجهٔ یکسان دارد.

فرکانس PWM روی Arduino Uno برای پین‌های ۹ و ۱۰ حدود ۴۹۰ هرتز و برای پین‌های ۳، ۵، ۶ و ۱۱ حدود ۹۸۰ هرتز است. این فرکانس‌ها برای چشم انسان در کنترل روشنایی LED مناسب‌اند و سوسوی محسوسی دیده نمی‌شود. در Proteus، ولتاژ متوسط را می‌توان با ولت‌متر یا مشاهدهٔ روشنایی LED بررسی کرد.

| مفهوم | توضیح کوتاه |
|---|---|
| PWM | تغییر عرض پالس برای ساخت ولتاژ متوسط |
| دیوتی‌سیکل | درصد زمانی که پالس در هر دوره روشن است |
| analogWrite(pin, value) | تولید PWM با مقدار ۰ تا ۲۵۵ |
| V_avg | ولتاژ متوسط برابر دیوتی‌سیکل ضرب در ۵ ولت |
| map | نگاشت خطی یک بازهٔ عددی به بازهٔ دیگر |
| تنفس نوری | تغییر تدریجی روشنایی از کم به زیاد و برعکس |

## ۳. هدف آزمایش

- ۱. آشنایی با مفهوم PWM و دیوتی‌سیکل
- ۲. تنظیم شدت روشنایی LED با analogWrite
- ۳. تبدیل ولتاژ یا درصد روشنایی به مقدار مناسب PWM
- ۴. ایجاد تغییر تدریجی روشنایی و اعمال شدت‌های پله‌ای
- ۵. کنترل مستقل دو LED و محاسبهٔ ولتاژ متوسط خروجی

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| LED قرمز | ۱ عدد، پین ۹ با مقاومت ۲۲۰ اهم |
| LED زرد | ۱ عدد، پین ۱۰ با مقاومت ۲۲۰ اهم |
| مقاومت | ۲ عدد ۲۲۰ اهم |
| برد بورد و سیم | به تعداد لازم |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با ولت‌متر و Virtual Terminal
- Arduino AVR Core

**مراحل اجرا:**

- ۱. اتصال LED قرمز به پین ۹ و LED زرد به پین ۱۰ با مقاومت ۲۲۰ اهم.
- ۲. کامپایل و آپلود هر تمرین روی Arduino Uno یا بارگذاری HEX در Proteus.
- ۳. باز کردن Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۴. ارسال مقدار روشنایی، درصد یا ولتاژ و مشاهدهٔ تغییر روشنایی.
- ۵. اندازه‌گیری ولتاژ متوسط خروجی در حالت‌های ۲۵٪، ۵۰٪، ۷۵٪ و ۱۰۰٪.
- ۶. تکرار با مقادیر مرزی ۰، ۱۲۷، ۲۵۵ و ولتاژهای ۰ و ۵ ولت.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: تنظیم روشنایی با ورودی سریال

**صورت مسئله:** مداری طراحی کن که LED با شدت روشنایی متغیر روشن شود؛ شدت روشنایی از ورودی سریال گرفته شود.

**مدار:** LED قرمز از پین ۹ (PWM) با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: مداری طراحی کن که LED با شدت روشنایی متغیر روشن شود؛
 * شدت روشنایی از ورودی سریال گرفته شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 * نکته: پین 9 روی Uno خروجی PWM دارد (timer1).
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
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_1: variable LED brightness (0-255)"));
}

void loop() {
  Serial.println(F("Enter brightness 0-255:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long b = line.toInt();
  if (b < 0 || b > 255) { Serial.println(F("Invalid brightness (0..255).")); return; }

  analogWrite(LED, (int)b);            // PWM با مقدار واردشده
  Serial.print(F("Brightness applied: "));
  Serial.print(b);
  Serial.print(F("  (duty = "));
  Serial.print((b * 100) / 255);
  Serial.println(F("%)"));
}
```

**توضیح:** عدد ورودی در بازهٔ ۰ تا ۲۵۵ اعتبارسنجی می‌شود و مستقیماً به `analogWrite` داده می‌شود. درصد دیوتی‌سیکل با تقسیم صحیح `b * 100 / 255` چاپ می‌شود.

**نتیجه:** برای ورودی ۱۲۸، LED با دیوتی‌سیکل ۵۰٪ و ولتاژ متوسط حدود ۲٫۵ ولت روشن می‌شود و پیام `Brightness applied: 128  (duty = 50%)` چاپ می‌گردد. برای ۰ خاموش و برای ۲۵۵ کاملاً روشن است.

### تمرین ۲: چشمک با شدت متفاوت در هر بار

**صورت مسئله:** با دستور analogWrite، LED را برای مدت مشخص روشن و خاموش کن؛ در هر بار چشمک زدن شدت روشنایی را تغییر بده.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با دستور analogWrite، LED را برای مدت مشخص روشن و خاموش
 * کن؛ در هر بار چشمک زدن شدت روشنایی را تغییر بده.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const unsigned long ON_MS  = 400;
const unsigned long OFF_MS = 250;

/* شدت روشنایی هر چشمک؛ از کم به زیاد */
const uint8_t LEVELS[] = {30, 80, 140, 200, 255};
const uint8_t N_LEVELS = sizeof(LEVELS) / sizeof(LEVELS[0]);

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_2: blinking with a different brightness each time"));
}

void loop() {
  for (uint8_t i = 0; i < N_LEVELS; i++) {
    Serial.print(F("Blink "));
    Serial.print(i + 1);
    Serial.print(F("/"));
    Serial.print(N_LEVELS);
    Serial.print(F(" at brightness "));
    Serial.println(LEVELS[i]);

    analogWrite(LED, LEVELS[i]);       // روشن با شدت این دور
    delay(ON_MS);
    analogWrite(LED, 0);               // خاموش (duty = 0)
    delay(OFF_MS);
  }
  Serial.println(F("Sequence finished. Repeating..."));
  delay(1500);
}
```

**توضیح:** آرایهٔ `LEVELS` پنج شدت ۳۰، ۸۰، ۱۴۰، ۲۰۰ و ۲۵۵ را نگه می‌دارد. در هر تکرار LED با شدت همان مرحله ۴۰۰ میلی‌ثانیه روشن و ۲۵۰ میلی‌ثانیه خاموش می‌شود. پس از پنج مرحله، ۱٫۵ ثانیه مکث و تکرار از ابتدا.

**نتیجه:** پنج چشمک با روشنایی افزایشی اجرا می‌شود؛ هر چرخه ۰٫۶۵ ثانیه و کل پنج مرحله ۳٫۲۵ ثانیه است. پیام‌های `Blink 1/5 at brightness 30` تا `Blink 5/5 at brightness 255` چاپ می‌شوند.

### تمرین ۳: تبدیل ولتاژ به مقدار analogWrite

**صورت مسئله:** ولتاژ اورجینال را از سریال بگیر، آن را به مقدار قابل نوشتن برای analogWrite تبدیل کن و LED را با آن روشن کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: ولتاژ اورجینال را از سریال بگیر، آن را به مقدار قابل
 * نوشتن برای analogWrite تبدیل کن و LED را با آن روشن کن.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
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

/* ولتاژ 0..5 را به مقدار PWM 0..255 تبدیل می‌کند */
int voltsToPwm(double v) {
  if (v <= 0.0) return 0;
  if (v >= 5.0) return 255;
  return (int)(v * 255.0 / 5.0 + 0.5);   // گرد کردن به نزدیک‌ترین عدد
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_3: voltage -> analogWrite value"));
}

void loop() {
  Serial.println(F("Enter a voltage between 0 and 5.0 V:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  int pwm = voltsToPwm(v);            // تبدیل اصلی مسئله

  analogWrite(LED, pwm);
  Serial.print(F("Voltage = "));  Serial.print(v, 2); Serial.print(F(" V"));
  Serial.print(F("  ->  PWM = ")); Serial.print(pwm);
  Serial.print(F("/255 ("));
  Serial.print((pwm * 100) / 255);
  Serial.println(F("%)"));
}
```

**توضیح:** تابع `voltsToPwm` برای ولتاژ صفر مقدار ۰، برای ۵ ولت مقدار ۲۵۵ و برای مقادیر میانی `v * 255 / 5 + 0.5` را گرد می‌کند. نتیجه به `analogWrite` داده می‌شود و درصد آن چاپ می‌گردد.

**نتیجه:** برای ۲٫۵ ولت، مقدار PWM برابر ۱۲۸ و دیوتی‌سیکل ۵۰٪ می‌شود؛ برای ۱ ولت مقدار ۵۱ و برای ۵ ولت مقدار ۲۵۵ اعمال می‌شود. ورودی خارج از بازه جداگانه رد نمی‌شود و تابع تبدیل آن را به مرز ۰ یا ۲۵۵ محدود می‌کند؛ بنابراین ۷ ولت مانند ۵ ولت و ولتاژ منفی مانند ۰ رفتار می‌کند.

### تمرین ۴: تنفس نوری LED

**صورت مسئله:** پروژه‌ای بنویس که LED شدت روشنایی خود را از کم به زیاد و سپس از زیاد به کم تغییر دهد.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: پروژه‌ای که در آن LED شدت روشنایی خود را از کم به زیاد
 * و سپس از زیاد به کم تغییر دهد (تنفس نوری).
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const uint8_t STEP = 5;         // گام تغییر شدت
const unsigned int DT = 25;     // میلی‌ثانیه بین گام‌ها

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_4: LED breathing (fade up and down)"));
}

void loop() {
  /* از کم به زیاد */
  for (int b = 0; b <= 255; b += STEP) {
    analogWrite(LED, b);
    delay(DT);
  }
  /* از زیاد به کم */
  for (int b = 255; b >= 0; b -= STEP) {
    analogWrite(LED, b);
    delay(DT);
  }
  Serial.println(F("breathing cycle completed"));
}
```

**توضیح:** دو حلقهٔ `for` یکی از ۰ تا ۲۵۵ و دیگری از ۲۵۵ تا ۰ با گام ۵ اجرا می‌شوند. بین هر گام ۲۵ میلی‌ثانیه تأخیر وجود دارد. چون ۲۵۵ مضرب ۵ است، هر دو حلقه به مقدار انتهایی دقیق می‌رسند.

**نتیجه:** روشنایی LED به نرمی زیاد و سپس کم می‌شود؛ هر جهت ۵۲ گام و حدود ۱٫۳ ثانیه و کل چرخه حدود ۲٫۶ ثانیه طول می‌کشد. پس از هر چرخه پیام `breathing cycle completed` چاپ می‌شود.

### تمرین ۵: شدت روشنایی به درصد

**صورت مسئله:** از کاربر شدت روشنایی LED را بپرس و LED را با آن روشن کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از کاربر شدت روشنایی LED را بپرس و LED را با آن روشن کن.
 *
 * برای سادگی ورودی به صورت درصد (0 تا 100) گرفته می‌شود و به بازه
 * PWM (0 تا 255) نگاشت می‌شود.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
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
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_5: brightness in percent"));
}

void loop() {
  Serial.println(F("Enter brightness percent (0-100):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long p = line.toInt();
  if (p < 0 || p > 100) { Serial.println(F("Invalid percent (0..100).")); return; }

  int pwm = map((int)p, 0, 100, 0, 255);   // درصد -> PWM
  analogWrite(LED, pwm);

  Serial.print(F("Requested "));
  Serial.print(p);
  Serial.print(F("%  ->  PWM "));
  Serial.print(pwm);
  Serial.println(F("/255"));
  if (p == 0) Serial.println(F("LED is fully off."));
}
```

**توضیح:** ورودی درصدی بین ۰ تا ۱۰۰ با `map` به بازهٔ ۰ تا ۲۵۵ نگاشت می‌شود. نتیجه به `analogWrite` داده می‌شود و مقدار PWM چاپ می‌گردد. برای صفر پیام خاموشی کامل نیز چاپ می‌شود.

**نتیجه:** برای ۵۰٪ مقدار PWM برابر ۱۲۷ و برای ۱۰۰٪ برابر ۲۵۵ است؛ برای ۰٪ LED کاملاً خاموش می‌شود و پیام `LED is fully off.` می‌آید.

### تمرین ۶: اعمال ولتاژ به LED و گزارش ولتاژ متوسط

**صورت مسئله:** ولتاژ اورجینال را از کاربر بگیر و آن را به LED اعمال کن تا شدت روشنایی LED تغییر کند.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: ولتاژ اورجینال را از کاربر بگیر و آن را به LED اعمال کن
 * تا شدت روشنایی LED تغییر کند.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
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
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_6: apply a voltage to the LED (PWM approximation)"));
}

void loop() {
  Serial.println(F("Enter voltage 0..5.0 V:"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  if (v < 0.0 || v > 5.0) { Serial.println(F("Invalid voltage.")); return; }

  /* ولتاژ متوسط خروجی PWM = duty × 5 V */
  int pwm = (int)(v / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);

  double outV = pwm * 5.0 / 255.0;
  Serial.print(F("Requested ")); Serial.print(v, 2);
  Serial.print(F(" V -> PWM ")); Serial.print(pwm);
  Serial.print(F(" -> average output ")); Serial.print(outV, 2);
  Serial.println(F(" V"));
}
```

**توضیح:** ولتاژ ۰ تا ۵ با `v / 5.0 * 255.0 + 0.5` به مقدار PWM گرد می‌شود. سپس ولتاژ متوسط خروجی از `pwm * 5.0 / 255.0` محاسبه و همراه با مقدار PWM چاپ می‌شود.

**نتیجه:** برای ۳ ولت، PWM برابر ۱۵۳ و ولتاژ متوسط گزارش‌شده ۳٫۰۰ ولت است؛ برای ۵ ولت PWM ۲۵۵ و برای ۰ ولت PWM صفر می‌شود. ورودی خارج از بازه با پیام `Invalid voltage.` رد می‌شود.

### تمرین ۷: شدت مستقل قرمز و زرد

**صورت مسئله:** LED قرمز با شدت متغیر روشن شود؛ شدت LED قرمز و زرد را از سریال بگیر و اعمال کن.

**مدار:** LED قرمز به پین ۹ و LED زرد به پین ۱۰ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab8_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: LED قرمز با شدت متغیر روشن شود؛ شدت LED قرمز و زرد را
 * از سریال بگیر و اعمال کن.
 *
 * سیم‌بندی: قرمز -> پین 9 (PWM) ، زرد -> پین 10 (PWM) ، هر کدام 220 اهم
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

int readBrightness(const __FlashStringHelper *prompt) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    long v = s.toInt();
    if (v >= 0 && v <= 255) return (int)v;
    Serial.println(F("Value must be 0..255."));
  }
}

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  analogWrite(RED, 0);
  analogWrite(YELLOW, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_7: independent brightness for red and yellow"));
}

void loop() {
  int r = readBrightness(F("Red brightness (0-255):"));
  int y = readBrightness(F("Yellow brightness (0-255):"));

  analogWrite(RED, r);                 // هر LED مقدار مستقل خودش
  analogWrite(YELLOW, y);

  Serial.print(F("RED = "));    Serial.print(r);
  Serial.print(F("  YELLOW = ")); Serial.println(y);
}
```

**توضیح:** تابع `readBrightness` برای هر LED جداگانه عددی بین ۰ تا ۲۵۵ می‌گیرد و تا ورودی معتبر ادامه می‌دهد. دو مقدار مستقیماً با `analogWrite` اعمال می‌شوند.

**نتیجه:** برای جفت ورودی ۶۴ و ۱۹۲، قرمز با ۲۵٪ و زرد با ۷۵٪ دیوتی‌سیکل روشن می‌شوند و پیام `RED = 64  YELLOW = 192` چاپ می‌شود. هر LED مستقل از دیگری تغییر می‌کند.

### تمرین ۸: پالس‌های زمان‌دار با چهار شدت

**صورت مسئله:** با analogWrite، LED را برای مدت مشخص با شدت‌های مختلف روشن و خاموش کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با analogWrite، LED را برای مدت مشخص با شدت‌های مختلف
 * روشن و خاموش کن.
 *
 * مدت هر پله از سریال گرفته می‌شود؛ چهار شدت 25%، 50%، 75% و 100%
 * پشت سر هم اعمال می‌شوند.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const uint8_t LEVELS[] = {64, 128, 192, 255};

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
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_8: timed pulses at different brightness levels"));
}

void loop() {
  Serial.println(F("Enter the duration of each step in ms (100-3000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long dur = line.toInt();
  if (dur < 100 || dur > 3000) { Serial.println(F("Invalid duration.")); return; }

  for (uint8_t i = 0; i < 4; i++) {
    Serial.print(F("level ")); Serial.print(i + 1);
    Serial.print(F("/4, PWM = ")); Serial.println(LEVELS[i]);

    analogWrite(LED, LEVELS[i]);       // روشن با شدت مشخص
    delay((unsigned long)dur);         // برای مدت مشخص
    analogWrite(LED, 0);               // خاموش
    delay(200);
  }
  Serial.println(F("All four levels completed."));
}
```

**توضیح:** مدت هر پله بین ۱۰۰ تا ۳۰۰۰ میلی‌ثانیه گرفته می‌شود. چهار سطح ۶۴، ۱۲۸، ۱۹۲ و ۲۵۵ به ترتیب اعمال می‌شوند و پس از هر سطح ۲۰۰ میلی‌ثانیه خاموشی است. این سطوح تقریباً ۲۵٪، ۵۰٪، ۷۵٪ و ۱۰۰٪ هستند.

**نتیجه:** برای مدت ۵۰۰ میلی‌ثانیه، چهار پالس با روشنایی پله‌ای اجرا می‌شود و مجموع زمان روشن ۲ ثانیه و زمان خاموشی بین پالس‌ها ۰٫۸ ثانیه است. پیام `All four levels completed.` در پایان چاپ می‌شود.

### تمرین ۹: تغییر روشنایی با هر ولتاژ جدید

**صورت مسئله:** برنامه‌ای بنویس که به ازای هر ولتاژ ورودی از کاربر، شدت روشنایی LED تغییر کند.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که به ازای هر ولتاژ ورودی از کاربر، شدت
 * روشنایی LED تغییر کند.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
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
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_9: every new voltage updates the brightness"));
}

void loop() {
  Serial.println(F("Enter voltage 0..5.0 V (q to quit is not needed; just keep entering):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  if (v < 0.0 || v > 5.0) { Serial.println(F("Invalid voltage.")); return; }

  int pwm = (int)(v / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);               // اعمال فوری ولتاژ جدید

  Serial.print(F("V = "));  Serial.print(v, 2);
  Serial.print(F("  PWM = ")); Serial.print(pwm);
  Serial.print(F("  duty = ")); Serial.print((pwm * 100) / 255);
  Serial.println(F("%"));
}
```

**توضیح:** هر خط ورودی به ولتاژ تبدیل می‌شود و در بازهٔ ۰ تا ۵ بررسی می‌گردد. مقدار PWM با گرد کردن `v / 5 * 255` ساخته و فوراً اعمال می‌شود. ولتاژ، PWM و درصد دیوتی‌سیکل چاپ می‌شوند.

**نتیجه:** هر ولتاژ جدید روشنایی را در همان لحظه تغییر می‌دهد؛ برای ۱٫۵ ولت PWM برابر ۷۷ و دیوتی‌سیکل ۳۰٪ گزارش می‌شود. ورودی نامعتبر با `Invalid voltage.` رد می‌شود و روشنایی قبلی حفظ می‌گردد.

### تمرین ۱۰: تبدیل ولتاژ با تابع اختصاصی

**صورت مسئله:** در یک پروژه مقدار ولتاژ ورودی را از کاربر بگیر و آن را به مقدار مناسب برای analogWrite تبدیل کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: در یک پروژه، مقدار ولتاژ ورودی را از کاربر بگیر و آن را
 * به مقدار مناسب برای analogWrite تبدیل کن.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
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

/* تبدیل خطی ولتاژ مرجع 5V به بازه 8 بیتی */
uint8_t voltageToDuty(double volts) {
  const double VREF = 5.0;
  if (volts <= 0.0)    return 0;
  if (volts >= VREF)   return 255;
  return (uint8_t)((volts / VREF) * 255.0 + 0.5);
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_10: voltage to analogWrite conversion"));
}

void loop() {
  Serial.println(F("Input voltage (V):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  double v = line.toFloat();
  if (v < 0.0 || v > 5.0) { Serial.println(F("Range is 0..5 V.")); return; }

  uint8_t duty = voltageToDuty(v);
  analogWrite(LED, duty);

  Serial.print(F("V_in = ")); Serial.print(v, 3);
  Serial.print(F(" V  =>  analogWrite(")); Serial.print(duty);
  Serial.print(F(")  =>  V_avg = "));
  Serial.print(duty * 5.0 / 255.0, 3);
  Serial.println(F(" V"));
}
```

**توضیح:** تابع `voltageToDuty` با ولتاژ مرجع ۵ ولت، مقدار ۰ تا ۲۵۵ را با گرد کردن محاسبه می‌کند و برای ولتاژهای کمتر از صفر یا بیشتر از ۵ مقدار مرزی برمی‌گرداند. خروجی شامل ولتاژ ورودی، مقدار `analogWrite` و ولتاژ متوسط است.

**نتیجه:** برای ۲٫۵ ولت، خروجی `analogWrite(128)` و ولتاژ متوسط ۲٫۵۱۰ ولت است. برای ۵ ولت مقدار ۲۵۵ و ولتاژ متوسط ۵٫۰۰۰ ولت و برای ۰ ولت مقدار ۰ گزارش می‌شود.

### تمرین ۱۱: جاروب ۰ تا ۲۵۵ با نمایش وضعیت

**صورت مسئله:** برنامه‌ای بنویس که شدت روشنایی LED را از ۰ تا ۲۵۵ تغییر دهد و وضعیت آن را در سریال نمایش دهد.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که شدت روشنایی LED را از 0 تا 255 تغییر دهد و
 * وضعیت آن را در سریال نمایش دهد.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const uint8_t STEP = 15;        // گام نمایش/تغییر

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_11: sweep 0..255 with serial status"));
}

void loop() {
  for (int b = 0; b <= 255; b += STEP) {
    analogWrite(LED, b);
    Serial.print(F("brightness = "));
    Serial.print(b);
    Serial.print(F("  duty = "));
    Serial.print((b * 100) / 255);
    Serial.println(F("%"));
    delay(120);
  }
  analogWrite(LED, 255);
  Serial.println(F("reached 255 (full on)"));
  delay(1000);
  analogWrite(LED, 0);
  Serial.println(F("reset to 0, sweeping again"));
  delay(500);
}
```

**توضیح:** حلقه با گام ۱۵ از ۰ تا ۲۵۵ می‌رود؛ چون ۲۵۵ مضرب ۱۵ است، مقدار ۲۵۵ نیز اعمال می‌شود. هر گام ۱۲۰ میلی‌ثانیه است و مقدار و درصد چاپ می‌شود. سپس یک ثانیه در ۲۵۵ و نیم ثانیه در صفر می‌ماند.

**نتیجه:** هجده سطح از ۰ تا ۲۵۵ با فاصلهٔ ۱۲۰ میلی‌ثانیه اجرا می‌شود و برای هر سطح خط `brightness = ...  duty = ...%` چاپ می‌گردد. در پایان پیام‌های `reached 255 (full on)` و `reset to 0, sweeping again` دیده می‌شود.

### تمرین ۱۲: روشنایی متغیر زمان‌دار و تغییر وضعیت

**صورت مسئله:** با analogWrite، LED را برای مدت مشخص با شدت متغیر روشن کن و پس از آن وضعیت آن را تغییر بده.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
/*
 * lab8_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با analogWrite، LED را برای مدت مشخص با شدت متغیر روشن
 * کن و پس از آن وضعیت آن را تغییر بده.
 *
 * سیم‌بندی: LED قرمز -> پین 9 (PWM) با مقاومت 220 اهم -> GND
 */
const uint8_t LED = 9;
const uint8_t LEVELS[] = {85, 170, 255};   // 33% ، 66% ، 100%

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
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab8_12: timed variable brightness, then state change"));
}

void loop() {
  Serial.println(F("Duration for each brightness in ms (200-3000):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  long dur = line.toInt();
  if (dur < 200 || dur > 3000) { Serial.println(F("Invalid duration.")); return; }

  for (uint8_t i = 0; i < 3; i++) {
    analogWrite(LED, LEVELS[i]);
    Serial.print(F("ON at PWM ")); Serial.print(LEVELS[i]);
    Serial.print(F(" for ")); Serial.print(dur); Serial.println(F(" ms"));
    delay((unsigned long)dur);

    analogWrite(LED, 0);               // تغییر وضعیت: خاموش
    Serial.println(F("state changed: OFF"));
    delay(300);
  }

  analogWrite(LED, 60);                // وضعیت پایانی: نور کم
  Serial.println(F("final state: dim (PWM 60)"));
  delay(1500);
}
```

**توضیح:** مدت هر سطح بین ۲۰۰ تا ۳۰۰۰ میلی‌ثانیه گرفته می‌شود. سه سطح ۸۵، ۱۷۰ و ۲۵۵ اعمال می‌شوند و پس از هر کدام LED خاموش و ۳۰۰ میلی‌ثانیه صبر می‌شود. در پایان LED با PWM ۶۰ به مدت ۱٫۵ ثانیه کم‌نور می‌ماند.

**نتیجه:** برای مدت ۴۰۰ میلی‌ثانیه، سه پالس با شدت‌های حدود ۳۳٪، ۶۷٪ و ۱۰۰٪ اجرا می‌شود، سپس LED ۰٫۳ ثانیه خاموش و در پایان ۱٫۵ ثانیه با PWM ۶۰ کم‌نور می‌ماند. پیام `final state: dim (PWM 60)` چاپ می‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | تنظیم روشنایی با ورودی سریال | شدت ۰ تا ۲۵۵ و چاپ درصد دیوتی‌سیکل |
| ۲ | چشمک با شدت متفاوت در هر بار | پنج چشمک با شدت‌های ۳۰ تا ۲۵۵ |
| ۳ | تبدیل ولتاژ به مقدار analogWrite | تبدیل ۰ تا ۵ ولت به PWM ۰ تا ۲۵۵ |
| ۴ | تنفس نوری LED | تنفس نوری با گام ۵ و تأخیر ۲۵ میلی‌ثانیه |
| ۵ | شدت روشنایی به درصد | نگاشت درصد ۰ تا ۱۰۰ به PWM |
| ۶ | اعمال ولتاژ به LED و گزارش ولتاژ متوسط | ولتاژ ورودی، PWM و ولتاژ متوسط خروجی |
| ۷ | شدت مستقل قرمز و زرد | دو مقدار مستقل ۰ تا ۲۵۵ برای دو LED |
| ۸ | پالس‌های زمان‌دار با چهار شدت | چهار سطح ۲۵، ۵۰، ۷۵ و ۱۰۰ درصد با مدت دلخواه |
| ۹ | تغییر روشنایی با هر ولتاژ جدید | به‌روزرسانی روشنایی با هر ولتاژ ورودی |
| ۱۰ | تبدیل ولتاژ با تابع اختصاصی | تبدیل دقیق ولتاژ به PWM و گزارش ولتاژ متوسط |
| ۱۱ | جاروب ۰ تا ۲۵۵ با نمایش وضعیت | جاروب ۰ تا ۲۵۵ با گام ۱۵ و چاپ وضعیت |
| ۱۲ | روشنایی متغیر زمان‌دار و تغییر وضعیت | سه سطح ۸۵، ۱۷۰ و ۲۵۵ و پایان کم‌نور |

## ۷. تحلیل

مقدار `analogWrite` یک عدد ۸ بیتی است؛ بنابراین گام ولتاژ متوسط حدود ۵ تقسیم بر ۲۵۵ یعنی نزدیک ۱۹٫۶ میلی‌ولت است. این دقت برای کنترل روشنایی کافی است، اما برای تولید ولتاژ دقیق آنالوگ باید فیلتر پایین‌گذر به خروجی اضافه شود.

در چند تمرین از گرد کردن با جمع ۰٫۵ استفاده شده است تا خطای تبدیل به نزدیک‌ترین مقدار کاهش یابد. در تمرین ۱ و ۹ درصد دیوتی‌سیکل با تقسیم صحیح محاسبه می‌شود و یک درصد اختلاف گرد کردن دارد.

مقدار ۲۵۵ به معنی روشنایی کامل است، نه ۲۵۶؛ بنابراین بازهٔ معتبر ۰ تا ۲۵۵ است. در تمرین ۴ نیز به همین دلیل گام ۵ دقیقاً به ۲۵۵ می‌رسد.

در Proteus روشنایی LED به مدل قطعه وابسته است، اما ولتاژ متوسط خروجی با ولت‌متر قابل اندازه‌گیری و با رابطهٔ دیوتی‌سیکل قابل پیش‌بینی است.

## ۸. نتیجه‌گیری

با PWM می‌توان روشنایی LED را به صورت پیوسته و قابل محاسبه کنترل کرد. دوازده تمرین نشان دادند که ورودی سریال، درصد یا ولتاژ را می‌توان به مقدار ۰ تا ۲۵۵ تبدیل کرد و رفتار LED دقیقاً از دیوتی‌سیکل پیروی می‌کند. تبدیل‌های خطی و گرد کردن درست، شرط اصلی دقت خروجی است.

## ۹. پیشنهادات

- ۱. برای ولتاژ آنالوگ واقعی، خروجی PWM با یک فیلتر RC یا تقویت‌کننده به ولتاژ صاف تبدیل شود.
- ۲. در محاسبات تبدیل از `float` و گرد کردن آگاهانه استفاده شود تا خطای یک واحدی کاهش یابد.
- ۳. فرکانس PWM برای کاربردهای صوتی یا موتور بررسی و در صورت نیاز با تغییر تایمر تنظیم شود.
- ۴. برای کنترل روشنایی چشم، مقدار PWM به صورت ادراکی (گاما) تصحیح شود تا تغییرات یکنواخت‌تر دیده شوند.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ هشتم: اعمال ولتاژهای آنالوگ در آردوینو، ۲۱ آذر ۱۴۰۵.
- ۲. Arduino Reference: analogWrite, map, delay (arduino.cc).
- ۳. Microchip ATmega328P Datasheet، بخش Timer/Counter و PWM.
