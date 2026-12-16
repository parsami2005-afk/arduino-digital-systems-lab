# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۱۱: کنترل LED با پتانسیومتر و آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | کنترل LED با پتانسیومتر و آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام دانشجو (۲)** | نورا هندی |
| **شماره دانشجویی (۲)** | ۴۰۳۶۱۲۰۰۷۵ |
| **تقسیم تمرین‌ها** | پارسا میرزاآقا تمرین‌های فرد و نورا هندی تمرین‌های زوج را انجام داده‌اند |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۲۶ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: تنظیم روشنایی و نمایش مقدار
- ۵.۲. تمرین ۲: روشنایی مکمل دو LED
- ۵.۳. تمرین ۳: روشن شدن LED بالای ۵۱۲
- ۵.۴. تمرین ۴: نمایش مقدار پتانسیومتر روی LCD
- ۵.۵. تمرین ۵: هشدار ولتاژ بالای ۳ ولت
- ۵.۶. تمرین ۶: تنظیم فرکانس بیزر با پتانسیومتر
- ۵.۷. تمرین ۷: کنترل سرعت موتور DC
- ۵.۸. تمرین ۸: تغییر رنگ RGB با پتانسیومتر
- ۵.۹. تمرین ۹: تنظیم زاویهٔ سروو
- ۵.۱۰. تمرین ۱۰: چشمک با نرخ متغیر
- ۵.۱۱. تمرین ۱۱: چشمک در پنجرهٔ ۲ تا ۴ ولت
- ۵.۱۲. تمرین ۱۲: تنظیم نور لامپ با رله
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، پتانسیومتر به عنوان ورودی آنالوگ برای کنترل روشنایی، رنگ، سرعت و زمان‌بندی استفاده شد. دوازده تمرین شامل کنترل یک و دو LED، نمایش روی LCD، هشدار ولتاژ، تنظیم فرکانس بیزر، کنترل موتور و سروو، تغییر رنگ RGB، چشمک با نرخ متغیر و کنترل رله اجرا شد. نتیجه نشان داد که یک ورودی آنالوگ می‌تواند به خروجی‌های مختلف PWM، دیجیتال، صوتی و مکانیکی نگاشت شود.

**کلمات کلیدی:** پتانسیومتر، map، PWM، LCD، بیزر، سروو، RGB، رله، چشمک متغیر

## ۲. مقدمه

در این جلسه، پتانسیومتر به عنوان یک ورودی ساده و ارزان برای تنظیم پارامترهای مختلف به کار رفت. مقدار ADC بین ۰ تا ۱۰۲۳ با `map` به بازهٔ مورد نیاز هر خروجی تبدیل می‌شود: ۰ تا ۲۵۵ برای روشنایی، ۰ تا ۱۸۰ برای زاویهٔ سروو، ۱۰۰ تا ۲۵۰۰ هرتز برای بیزر و ۰ تا ۱۰۰۰ میلی‌ثانیه برای رله.

خروجی‌های PWM فقط روی پین‌های مشخصی از Uno در دسترس‌اند: ۳، ۵، ۶، ۹، ۱۰ و ۱۱. کتابخانهٔ Servo از تایمر یک استفاده می‌کند و می‌تواند با PWM پین‌های ۹ و ۱۰ تداخل داشته باشد؛ به همین دلیل در تمرین سروو از پین ۱۲ برای سیگنال و از پین‌های دیگر برای PWM استفاده شده است.

رله یک کلید الکترومکانیکی است و برای روشن و خاموش کردن کامل بار مناسب است، نه برای کم کردن تدریجی نور. در تمرین ۱۲ برای شبیه‌سازی تنظیم نور، از روش زمان‌تناسب استفاده شده است: رله در هر پنجرهٔ یک‌ثانیه‌ای به نسبت مقدار پتانسیومتر روشن می‌ماند. این روش برای لامپ و بار مقاومتی قابل استفاده است، اما برای همهٔ بارها مناسب نیست.

| مفهوم | توضیح کوتاه |
|---|---|
| map | نگاشت خطی ADC به بازهٔ خروجی مورد نیاز |
| PWM | خروجی پالسی برای کنترل روشنایی و سرعت |
| tone | تولید موج مربعی با فرکانس مشخص برای بیزر |
| Servo | کتابخانهٔ کنترل زاویهٔ سروو با پالس |
| مدل رنگ HSV | تبدیل زاویهٔ رنگ به سه مؤلفهٔ قرمز، سبز و آبی |
| رله | کلید الکترومکانیکی برای روشن و خاموش کردن بار |

## ۳. هدف آزمایش

- ۱. کنترل روشنایی یک یا دو LED با پتانسیومتر
- ۲. نمایش مقدار پتانسیومتر روی LCD و سریال
- ۳. ایجاد هشدار بر اساس آستانهٔ ولتاژ
- ۴. تنظیم فرکانس بیزر، سرعت موتور و زاویهٔ سروو
- ۵. تغییر رنگ RGB و کنترل نرخ چشمک و رله

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| پتانسیومتر | ۱ تا ۳ عدد، ۱۰ کیلواهم |
| LED قرمز و زرد | هر کدام ۱ عدد با مقاومت ۲۲۰ اهم |
| LCD 16x2 | ۱ عدد |
| بیزر پیزو | ۱ عدد، پین ۴ با مقاومت ۱۰۰ اهم |
| موتور DC | ۱ عدد با ترانزیستور 2N2222 و دیود 1N4007 |
| سروو SG90 | ۱ عدد، سیگنال به پین ۱۲ |
| LED RGB | ۱ عدد کاتد مشترک، پین‌های ۳، ۵ و ۶ |
| ماژول رله | ۱ عدد، ورودی به پین ۷ |
| مقاومت | ۲۲۰ اهم و ۱ کیلواهم به تعداد لازم |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با LCD، اسیلوسکوپ و Virtual Terminal
- کتابخانه‌های LiquidCrystal 1.0.7 و Servo 1.3.0

**مراحل اجرا:**

- ۱. اتصال پتانسیومتر به ۵ ولت، GND و A0.
- ۲. اتصال خروجی مربوط به هر تمرین: LED، LCD، بیزر، موتور، سروو، RGB یا رله.
- ۳. کامپایل و اجرای برنامه و باز کردن Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۴. چرخاندن پتانسیومتر و ثبت تغییر روشنایی، فرکانس، زاویه یا رنگ.
- ۵. در تمرین رله، ابتدا با بار کم‌ولتاژ و منبع جداگانه آزمایش شود.
- ۶. بررسی مرزهای ۰، ۵۱۲ و ۱۰۲۳ برای هر خروجی.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: تنظیم روشنایی و نمایش مقدار

**صورت مسئله:** با پتانسیومتر مقدار روشنایی LED را تنظیم کن و مقدار آن را در سریال نمایش بده.

**مدار:** پتانسیومتر به A0؛ LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_1: pot brightness + serial readout"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = map(raw, 0, 1023, 0, 255);
  analogWrite(LED, pwm);

  Serial.print(F("ADC=")); Serial.print(raw);
  Serial.print(F("  PWM=")); Serial.print(pwm);
  Serial.print(F("  brightness="));
  Serial.print((pwm * 100) / 255);
  Serial.println(F("%"));
  delay(120);
}
```

**توضیح:** مقدار خام با `map` به ۰ تا ۲۵۵ تبدیل و به `analogWrite` داده می‌شود. مقدار ADC، PWM و درصد روشنایی هر ۱۲۰ میلی‌ثانیه چاپ می‌شود.

**نتیجه:** در raw برابر ۰ خروجی `ADC=0  PWM=0  brightness=0%`، در ۵۱۲ حدود `ADC=512  PWM=127  brightness=49%` و در ۱۰۲۳ `PWM=255  brightness=100%` است. روشنایی LED پیوسته تغییر می‌کند.

### تمرین ۲: روشنایی مکمل دو LED

**صورت مسئله:** با یک پتانسیومتر و دو LED، یکی را روشن و دیگری را کم‌نور کن.

**مدار:** پتانسیومتر به A0؛ LED قرمز به پین ۹ و زرد به پین ۱۰ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t RED = 9;
const uint8_t YELLOW = 10;

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  analogWrite(RED, 0);
  analogWrite(YELLOW, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_2: complementary brightness on two LEDs"));
}

void loop() {
  int raw = analogRead(POT);
  int a = map(raw, 0, 1023, 0, 255);

  analogWrite(RED, a);              // one brighter
  analogWrite(YELLOW, 255 - a);     // the other dimmer

  Serial.print(F("RED=")); Serial.print(a);
  Serial.print(F("  YELLOW=")); Serial.println(255 - a);
  delay(100);
}
```

**توضیح:** مقدار پتانسیومتر به بازهٔ ۰ تا ۲۵۵ نگاشت می‌شود و به LED قرمز داده می‌شود. LED زرد مقدار `255 - a` می‌گیرد؛ بنابراین مجموع دیوتی‌سیکل دو LED ثابت و برابر ۲۵۵ است.

**نتیجه:** در یک انتها قرمز کاملاً روشن و زرد خاموش است؛ در انتهای دیگر برعکس. در وسط قرمز ۱۲۷ و زرد ۱۲۸ است و روشنایی هر دو تقریباً برابر است. پیام‌هایی مانند `RED=64  YELLOW=191` چاپ می‌شود.

### تمرین ۳: روشن شدن LED بالای ۵۱۲

**صورت مسئله:** اگر مقدار پتانسیومتر از ۵۱۲ بیشتر شد LED روشن شود، در غیر این صورت خاموش بماند.

**مدار:** پتانسیومتر به A0؛ LED از پین ۹ با مقاومت ۲۲۰ اهم. ⚠️ جزوه در نمونهٔ 11_03 پین ۱۳ را آورده، اما کد از پین ۹ استفاده می‌کند؛ سیم‌بندی کد ملاک است.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;
const int THRESHOLD = 512;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab11_3: LED on when ADC > 512"));
}

void loop() {
  int raw = analogRead(POT);
  bool on = (raw > THRESHOLD);       // exact condition of the exercise
  digitalWrite(LED, on ? HIGH : LOW);

  Serial.print(F("ADC=")); Serial.print(raw);
  Serial.print(F("  LED=")); Serial.println(on ? F("ON") : F("OFF"));
  delay(80);
}
```

**توضیح:** شرط `raw > 512` بررسی می‌شود و نتیجه به صورت دیجیتال به LED اعمال می‌گردد. مقدار ADC و وضعیت هر ۸۰ میلی‌ثانیه چاپ می‌شود.

**نتیجه:** برای ADC 512 LED خاموش و پیام `LED=OFF` و برای ADC 513 LED روشن و پیام `LED=ON` چاپ می‌شود. مرز دقیقاً بالای ۵۱۲ است.

### تمرین ۴: نمایش مقدار پتانسیومتر روی LCD

**صورت مسئله:** مقدار خوانده‌شده از پتانسیومتر را روی LCD 16x2 نمایش بده.

**مدار:** LCD چهار بیتی با RS به ۱۲، E به ۱۱ و D4 تا D7 به ۵، ۴، ۳ و ۲؛ پتانسیومتر اندازه‌گیری به A0.

```cpp
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
const uint8_t POT = A0;

void setup() {
  lcd.begin(16, 2);
  lcd.print(F("lab11_4 pot"));
  Serial.begin(9600);
  Serial.println(F("lab11_4: pot value on LCD"));
  delay(800);
  lcd.clear();
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  lcd.setCursor(0, 0);
  lcd.print(F("ADC: "));
  lcd.print(raw);
  lcd.print(F("     "));

  lcd.setCursor(0, 1);
  lcd.print(F("V: "));
  lcd.print(v, 3);
  lcd.print(F("      "));

  Serial.print(F("ADC=")); Serial.print(raw);
  Serial.print(F(" V=")); Serial.println(v, 3);
  delay(250);
}
```

**توضیح:** در سطر اول مقدار ADC و در سطر دوم ولتاژ با سه رقم اعشار نوشته می‌شود. پس از هر مقدار، چند فاصله چاپ می‌شود تا ارقام قبلی باقی نمانند. همان مقادیر در سریال نیز می‌آیند.

**نتیجه:** در سطر اول `ADC: 512` و در سطر دوم `V: 2.502` دیده می‌شود و با چرخش پتانسیومتر هر دو مقدار به‌روز می‌شوند. در ابتدا و انتها مقادیر ۰ و ۱۰۲۳ و ولتاژهای ۰ و ۵ ولت نمایش داده می‌شوند.

### تمرین ۵: هشدار ولتاژ بالای ۳ ولت

**صورت مسئله:** اگر مقدار پتانسیومتر از ۳ ولت بیشتر شد، پیام «ولتاژ بالاست» را در Serial Monitor نمایش بده.

**مدار:** پتانسیومتر به A0.

```cpp
const uint8_t POT = A0;
const double LIMIT = 3.0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab11_5: over-voltage message"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  Serial.print(F("V = ")); Serial.print(v, 2); Serial.print(F(" V  "));

  if (v > LIMIT) {
    Serial.println(F("ولتاژ بالاست"));     // Persian message (UTF-8)
  } else {
    Serial.println(F("voltage OK"));
  }
  delay(200);
}
```

**توضیح:** ولتاژ از ADC محاسبه و با ۳٫۰ مقایسه می‌شود. در حالت بیشتر، رشتهٔ فارسی `ولتاژ بالاست` و در غیر این صورت `voltage OK` چاپ می‌گردد. پیام فارسی به صورت UTF-8 ارسال می‌شود.

**نتیجه:** برای ۲٫۹۹ ولت `voltage OK` و برای ۳٫۰۱ ولت `ولتاژ بالاست` چاپ می‌شود. در Serial Monitor با کدگذاری UTF-8 متن فارسی درست دیده می‌شود؛ در Virtual Terminal پروتئوس که فقط ASCII نشان می‌دهد، این خط به صورت بایت‌های ناخوانا ظاهر می‌شود.

### تمرین ۶: تنظیم فرکانس بیزر با پتانسیومتر

**صورت مسئله:** یک بیزر را به آردوینو وصل کن و فرکانس آن را با پتانسیومتر تنظیم کن.

**مدار:** بیزر پیزو پسیو: پایهٔ مثبت به پین ۴ با مقاومت ۱۰۰ اهم و پایهٔ منفی به GND؛ پتانسیومتر به A0.

```cpp
const uint8_t POT = A0;
const uint8_t BUZZER = 4;

void setup() {
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("lab11_6: pot sets buzzer frequency (100-2500 Hz)"));
}

void loop() {
  int raw = analogRead(POT);
  int freq = map(raw, 0, 1023, 100, 2500);   // map to audible range

  tone(BUZZER, freq);                        // generate wave at given frequency

  Serial.print(F("freq = ")); Serial.print(freq);
  Serial.println(F(" Hz"));
  delay(100);
}
```

**توضیح:** مقدار ADC با `map` به بازهٔ ۱۰۰ تا ۲۵۰۰ هرتز نگاشت می‌شود و با `tone(BUZZER, freq)` به بیزر داده می‌شود. فرکانس هر ۱۰۰ میلی‌ثانیه چاپ می‌گردد.

**نتیجه:** در ابتدای مسیر فرکانس ۱۰۰ هرتز (صدای بم) و در انتها ۲۵۰۰ هرتز (صدای زیر) شنیده می‌شود. در وسط، فرکانس حدود ۱۳۰۰ هرتز است و تغییر فرکانس با چرخش پیوسته است.

### تمرین ۷: کنترل سرعت موتور DC

**صورت مسئله:** از پتانسیومتر برای تنظیم سرعت موتور DC استفاده کن.

**مدار:** پتانسیومتر به A0؛ پین ۶ با مقاومت ۱ کیلواهم به بیس 2N2222، امیتر به GND، کلکتور به منفی موتور، مثبت موتور به منبع جداگانه و دیود موازی.

```cpp
const uint8_t POT = A0;
const uint8_t MOTOR = 6;

void setup() {
  pinMode(MOTOR, OUTPUT);
  analogWrite(MOTOR, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_7: pot -> DC motor speed"));
}

void loop() {
  int raw = analogRead(POT);
  int speed = map(raw, 0, 1023, 0, 255);
  analogWrite(MOTOR, speed);

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  speed PWM=")); Serial.print(speed);
  Serial.print(F(" ("));
  Serial.print((speed * 100) / 255);
  Serial.println(F("%)"));
  delay(120);
}
```

**توضیح:** مقدار پتانسیومتر با `map` به PWM ۰ تا ۲۵۵ تبدیل و روی پین ۶ اعمال می‌شود. سرعت و درصد آن هر ۱۲۰ میلی‌ثانیه چاپ می‌گردد.

**نتیجه:** در ابتدا موتور متوقف، در وسط با PWM ۱۲۷ و در انتها با PWM ۲۵۵ می‌چرخد. گزارش سریال شامل مقدار پتانسیومتر، PWM و درصد است.

### تمرین ۸: تغییر رنگ RGB با پتانسیومتر

**صورت مسئله:** برنامه‌ای بنویس که با چرخاندن پتانسیومتر رنگ یک LED RGB تغییر کند.

**مدار:** LED RGB کاتد مشترک: قرمز به پین ۳، سبز به پین ۵ و آبی به پین ۶، هر کدام با مقاومت ۲۲۰ اهم؛ کاتد به GND. پتانسیومتر به A0.

```cpp
const uint8_t POT = A0;
const uint8_t R = 3, G = 5, B = 6;

void hsvToRgb(float h, float s, float v, uint8_t &r, uint8_t &g, uint8_t &b) {
  float c = v * s;
  float hp = h / 60.0;
  float x = c * (1 - fabs(fmod(hp, 2) - 1));
  float m = v - c;
  float rr = 0, gg = 0, bb = 0;

  if      (hp < 1) { rr = c; gg = x; }
  else if (hp < 2) { rr = x; gg = c; }
  else if (hp < 3) { gg = c; bb = x; }
  else if (hp < 4) { gg = x; bb = c; }
  else if (hp < 5) { rr = x; bb = c; }
  else             { rr = c; bb = x; }

  r = (uint8_t)((rr + m) * 255.0 + 0.5);
  g = (uint8_t)((gg + m) * 255.0 + 0.5);
  b = (uint8_t)((bb + m) * 255.0 + 0.5);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  analogWrite(R, 0); analogWrite(G, 0); analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab11_8: pot -> RGB hue"));
}

void loop() {
  int raw = analogRead(POT);
  float hue = map(raw, 0, 1023, 0, 359);   // 0..359 degrees

  uint8_t r, g, b;
  hsvToRgb(hue, 1.0, 1.0, r, g, b);        // full saturation and brightness
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);

  Serial.print(F("hue=")); Serial.print(hue, 0);
  Serial.print(F("  R=")); Serial.print(r);
  Serial.print(F(" G=")); Serial.print(g);
  Serial.print(F(" B=")); Serial.println(b);
  delay(80);
}
```

**توضیح:** مقدار پتانسیومتر به زاویهٔ رنگ ۰ تا ۳۵۹ درجه نگاشت می‌شود. تابع `hsvToRgb` با اشباع و روشنایی کامل، سه مقدار قرمز، سبز و آبی را تولید می‌کند و با `analogWrite` اعمال می‌شود.

**نتیجه:** در زاویهٔ ۰ رنگ قرمز، در ۱۲۰ سبز، در ۲۴۰ آبی و در محدوده‌های میانی رنگ‌های ترکیبی مانند زرد، فیروزه‌ای و ارغوانی دیده می‌شود. رنگ به صورت پیوسته و بدون پرش تغییر می‌کند.

### تمرین ۹: تنظیم زاویهٔ سروو

**صورت مسئله:** با پتانسیومتر زاویهٔ یک سروو موتور را تنظیم کن.

**مدار:** سیگنال سروو SG90 به پین ۱۲، تغذیهٔ سروو از ۵ ولت با منبع مناسب و GND مشترک؛ پتانسیومتر به A0.

```cpp
#include <Servo.h>

Servo myservo;
const uint8_t POT = A0;
const uint8_t SERVO_PIN = 12;

void setup() {
  myservo.attach(SERVO_PIN);
  myservo.write(90);
  Serial.begin(9600);
  Serial.println(F("lab11_9: pot -> servo angle 0..180"));
}

void loop() {
  int raw = analogRead(POT);
  int angle = map(raw, 0, 1023, 0, 180);
  myservo.write(angle);

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  angle=")); Serial.print(angle);
  Serial.println(F(" deg"));
  delay(50);
}
```

**توضیح:** کتابخانهٔ Servo با `attach(12)` راه‌اندازی می‌شود. مقدار ADC با `map` به ۰ تا ۱۸۰ درجه تبدیل و با `myservo.write` اعمال می‌گردد. زاویه هر ۵۰ میلی‌ثانیه چاپ می‌شود.

**نتیجه:** در ابتدای مسیر زاویه ۰، در وسط حدود ۹۰ و در انتها ۱۸۰ درجه است و بازوی سروو متناسب با پتانسیومتر می‌چرخد. گزارش سریال شامل مقدار پتانسیومتر و زاویه است.

### تمرین ۱۰: چشمک با نرخ متغیر

**صورت مسئله:** یک LED چشمک‌زن طراحی کن که سرعت چشمک زدن آن با پتانسیومتر تغییر کند.

**مدار:** پتانسیومتر به A0؛ LED از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;

unsigned long lastToggle = 0;
bool ledState = false;
unsigned long interval = 500;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab11_10: pot sets blink rate (100..2000 ms)"));
}

void loop() {
  int raw = analogRead(POT);
  interval = map(raw, 0, 1023, 100, 2000);   // blink half-period

  if (millis() - lastToggle >= interval) {   // timing without delay()
    lastToggle = millis();
    ledState = !ledState;
    digitalWrite(LED, ledState ? HIGH : LOW);

    Serial.print(F("interval=")); Serial.print(interval);
    Serial.print(F(" ms  state=")); Serial.println(ledState ? F("ON") : F("OFF"));
  }
}
```

**توضیح:** بازهٔ نیم‌دوره بین ۱۰۰ تا ۲۰۰۰ میلی‌ثانیه نگاشت می‌شود. با `millis` و بدون `delay`، هر بار که زمان سپری شد وضعیت LED معکوس می‌شود. نرخ و وضعیت در سریال چاپ می‌گردد.

**نتیجه:** در یک انتها LED هر ۱۰۰ میلی‌ثانیه وضعیت عوض می‌کند (دورهٔ ۰٫۲ ثانیه) و در انتهای دیگر هر ۲۰۰۰ میلی‌ثانیه (دورهٔ ۴ ثانیه). در وسط، دوره حدود ۲٫۱ ثانیه است.

### تمرین ۱۱: چشمک در پنجرهٔ ۲ تا ۴ ولت

**صورت مسئله:** اگر مقدار پتانسیومتر بین ۲ تا ۴ ولت بود، LED چشمک بزند.

**مدار:** پتانسیومتر به A0؛ LED از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;
const double VMIN = 2.0, VMAX = 4.0;

unsigned long lastToggle = 0;
bool state = false;

void setup() {
  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);
  Serial.begin(9600);
  Serial.println(F("lab11_11: blink only inside 2..4 V window"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;
  bool inside = (v >= VMIN && v <= VMAX);

  if (inside) {
    if (millis() - lastToggle >= 400) {      // 400 ms blink
      lastToggle = millis();
      state = !state;
      digitalWrite(LED, state ? HIGH : LOW);
    }
  } else {
    digitalWrite(LED, LOW);                  // outside window: off
    state = false;
  }

  Serial.print(F("V=")); Serial.print(v, 2);
  Serial.print(F("  ")); Serial.println(inside ? F("BLINKING") : F("OFF"));
  delay(100);
}
```

**توضیح:** ولتاژ محاسبه و بررسی می‌شود که بین ۲٫۰ و ۴٫۰ باشد. در این حالت هر ۴۰۰ میلی‌ثانیه وضعیت LED معکوس می‌شود؛ خارج از پنجره LED خاموش و حالت صفر می‌شود.

**نتیجه:** برای ۱٫۹ و ۴٫۱ ولت LED خاموش و پیام `OFF` چاپ می‌شود. برای ۲٫۰ تا ۴٫۰ ولت LED با دورهٔ ۰٫۸ ثانیه چشمک می‌زند و پیام `BLINKING` می‌آید. پس از خروج از پنجره، LED بلافاصله خاموش می‌ماند.

### تمرین ۱۲: تنظیم نور لامپ با رله

**صورت مسئله:** از پتانسیومتر برای تنظیم نور یک لامپ با استفاده از رله استفاده کن.

**مدار:** پتانسیومتر به A0؛ ماژول رله فعال-پایین با ورودی به پین ۷؛ کنتاکت NO رله سری با لامپ و منبع لامپ.

```cpp
const uint8_t POT = A0;
const uint8_t RELAY = 7;
const bool RELAY_ACTIVE_LOW = true;   // common relay modules are active-low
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
    while (millis() - t0 < onMs) { }        // on at start of window
    relayWrite(false);
  }
  while (millis() - t0 < WINDOW_MS) { }     // rest of window: off

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  duty=")); Serial.print(onMs);
  Serial.println(F(" ms/s"));
}
```

**توضیح:** رله فقط روشن و خاموش می‌کند؛ برای تنظیم نور از روش زمان‌تناسب استفاده شده است. در هر پنجرهٔ ۱۰۰۰ میلی‌ثانیه‌ای، رله به مدت `onMs` روشن و بقیهٔ پنجره خاموش می‌ماند. `onMs` از ۰ تا ۱۰۰۰ نگاشت می‌شود.

**نتیجه:** در ابتدای مسیر رله همیشه خاموش و لامپ خاموش است؛ در وسط، رله ۵۰۰ میلی‌ثانیه در هر ثانیه روشن می‌شود و لامپ با نیم‌توان روشن است؛ در انتها رله در تمام هر پنجره روشن است. گزارش `duty=... ms/s` چاپ می‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | تنظیم روشنایی و نمایش مقدار | روشنایی ۰ تا ۱۰۰٪ و گزارش ADC و PWM |
| ۲ | روشنایی مکمل دو LED | شدت قرمز و زرد مکمل یکدیگرند |
| ۳ | روشن شدن LED بالای ۵۱۲ | آستانهٔ دقیق ۵۱۲ برای روشن شدن LED |
| ۴ | نمایش مقدار پتانسیومتر روی LCD | نمایش ADC و ولتاژ روی LCD |
| ۵ | هشدار ولتاژ بالای ۳ ولت | آستانهٔ ۳ ولت و پیام فارسی هشدار |
| ۶ | تنظیم فرکانس بیزر با پتانسیومتر | فرکانس ۱۰۰ تا ۲۵۰۰ هرتز با tone |
| ۷ | کنترل سرعت موتور DC | کنترل سرعت موتور با PWM پین ۶ |
| ۸ | تغییر رنگ RGB با پتانسیومتر | نگاشت زاویهٔ رنگ ۰ تا ۳۵۹ به RGB |
| ۹ | تنظیم زاویهٔ سروو | زاویهٔ ۰ تا ۱۸۰ درجه با پتانسیومتر |
| ۱۰ | چشمک با نرخ متغیر | نیم‌دورهٔ ۱۰۰ تا ۲۰۰۰ میلی‌ثانیه با millis |
| ۱۱ | چشمک در پنجرهٔ ۲ تا ۴ ولت | چشمک ۴۰۰ میلی‌ثانیه‌ای فقط در بازهٔ ۲ تا ۴ ولت |
| ۱۲ | تنظیم نور لامپ با رله | تنظیم نور لامپ با رله و روش زمان‌تناسب |

## ۷. تحلیل

یک ورودی آنالوگ می‌تواند هم‌زمان چند نوع خروجی را کنترل کند، اما هر خروجی بازهٔ نگاشت خودش را دارد. انتخاب بازهٔ درست (۰ تا ۲۵۵ برای PWM، ۰ تا ۱۸۰ برای سروو، ۱۰۰ تا ۲۵۰۰ برای بیزر) از اشباع یا رفتار غیرخطی جلوگیری می‌کند.

در تمرین ۱۰، استفاده از `millis` به جای `delay` باعث می‌شود تغییر نرخ چشمک تقریباً بلافاصله پس از چرخش پتانسیومتر اثر کند. در روش `delay`، تغییر نرخ تا پایان تأخیر جاری به تعویق می‌افتاد.

کتابخانهٔ Servo از تایمر یک استفاده می‌کند و روی Uno با PWM پین‌های ۹ و ۱۰ تداخل دارد. در این آزمایش سیگنال سروو روی پین ۱۲ قرار گرفته و LED روی پین ۹ است؛ بنابراین در حالت واقعی باید به این تداخل توجه شود.

در تمرین ۱۲، رله یک عنصر مکانیکی با عمر محدود است و کلیدزنی مکرر آن می‌تواند باعث فرسایش شود. روش زمان‌تناسب برای لامپ رشته‌ای تا حدی کار می‌کند، اما برای LED و بارهای حساس مناسب نیست و برای برق شهر باید با عایق‌بندی و زیر نظر مربی انجام شود.

## ۸. نتیجه‌گیری

پتانسیومتر به عنوان یک ورودی آنالوگ ساده، کنترل پارامترهای گوناگون را ممکن کرد. در دوازده تمرین، روشنایی، رنگ، زاویه، فرکانس، سرعت، نرخ چشمک و زمان روشن بودن رله به مقدار پتانسیومتر نگاشت شد و رفتار خروجی‌ها با محاسبهٔ نظری مطابقت داشت. انتخاب بازهٔ نگاشت و توجه به محدودیت سخت‌افزاری هر خروجی، نکتهٔ اصلی این آزمایش است.

## ۹. پیشنهادات

- ۱. برای کنترل هم‌زمان چند خروجی، تداخل تایمرها و پین‌های PWM بررسی شود.
- ۲. در کاربردهای صوتی، فرکانس بیزر و زمان روشن بودن آن محدود شود تا شنونده آزار نبیند.
- ۳. برای سروو، منبع تغذیهٔ جداگانه با جریان کافی و خازن نزدیک سروو در نظر گرفته شود.
- ۴. کار با رله و برق شهر فقط با ماژول ایزوله، فیوز و زیر نظر مربی انجام شود.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ یازدهم: کنترل LED با استفاده از پتانسیومتر و آردوینو، ۲۶ آذر ۱۴۰۵.
- ۲. Arduino Reference: analogRead, map, tone, Servo, LiquidCrystal (arduino.cc).
- ۳. Microchip ATmega328P Datasheet، بخش تایمرها و PWM.
- ۴. TowerPro SG90 Servo Datasheet.
