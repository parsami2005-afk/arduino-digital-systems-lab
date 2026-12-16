# گزارش کار آزمایشگاه شماره ۳

## کنترل مجزای دو LED با آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | کنترل مجزای دو LED با آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام دانشجو (۲)** | نورا هندی |
| **شماره دانشجویی (۲)** | ۴۰۳۶۱۲۰۰۷۵ |
| **تقسیم تمرین‌ها** | پارسا میرزاآقا تمرین‌های فرد و نورا هندی تمرین‌های زوج را انجام داده‌اند |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۱۴۰۵/۰۸/۱۴ |

---

## فهرست مطالب

1. چکیده
2. مقدمه
3. هدف آزمایش
4. تجهیزات و مدار کلی
5. تمرین‌های عملی (تمرین ۱ تا ۱۲)
6. نتیجه‌گیری
7. پیشنهادات
8. منابع

---

## ۱. چکیده

در این آزمایش، روشن و خاموش شدن دو LED به‌صورت مجزا و با استفاده از دو پین مختلف آردوینو کنترل شد. با دستورهای `digitalWrite()` و `delay()` و حلقه `for`، الگوهای مختلف چشمک‌زدن پیاده‌سازی شد. سپس ورودی دیجیتال (دکمه فشاری) و سنسور دمای LM35 به مدار اضافه شدند. ۱۲ تمرین انتهای جزوه در نرم‌افزار شبیه‌سازی پروتئوس (Proteus) اجرا شد و رفتار همه مدارها با خواسته هر تمرین مطابقت داشت.

**کلمات کلیدی:** آردوینو، کنترل مجزای LED، `digitalWrite`، `delay`، حلقه `for`، دکمه فشاری، LM35

---

## ۲. مقدمه

برای کنترل مستقل دو LED باید هر کدام به یک پین جداگانه وصل شود. پین‌ها به‌صورت متغیر سراسری (Global) تعریف می‌شوند تا در کل برنامه در دسترس باشند و تغییر شماره پین فقط در یک جا لازم باشد. همچنین سیم GND آردوینو به یک ردیف بردبرد وصل می‌شود (ریل Ground) تا هر قطعه فقط با یک سیم کوتاه به زمین وصل شود.

| مفهوم | توضیح |
|---|---|
| `pinMode(pin, OUTPUT)` | تنظیم پین به‌عنوان خروجی؛ در `setup()` نوشته می‌شود. |
| `digitalWrite(pin, HIGH/LOW)` | روشن (۵ ولت) یا خاموش (۰ ولت) کردن خروجی. |
| `delay(ms)` | توقف برنامه به‌اندازه چند میلی‌ثانیه. |
| حلقه `for` | تکرار چند دستور به تعداد مشخص. |
| متغیر سراسری | متغیر تعریف‌شده بیرون از توابع که در همه جای برنامه دیده می‌شود. |
| `digitalRead(pin)` | خواندن وضعیت ورودی (دکمه). |
| `analogRead(pin)` | خواندن ولتاژ ۰ تا ۵ ولت به‌صورت عدد ۰ تا ۱۰۲۳ (ADC ده‌بیتی). |
| LM35 | سنسور دمای آنالوگ با خروجی ۱۰ میلی‌ولت به ازای هر درجه سانتی‌گراد. |

---

## ۳. هدف آزمایش

1. کنترل مستقل دو LED با دو پین مختلف.
2. ساخت الگوهای زمانی مختلف با `delay()` و حلقه `for`.
3. استفاده از متغیر سراسری و تابع برای کنترل تعداد چشمک‌ها.
4. کار با ورودی دیجیتال (دکمه) و ورودی آنالوگ (LM35).

---

## ۴. تجهیزات و مدار کلی

| قطعه | توضیح |
|---|---|
| آردوینو (مثلاً UNO) | کنترلر اصلی |
| دو LED (قرمز و زرد) | قرمز روی پین ۹ و زرد روی پین ۱۰ |
| دو مقاومت محدودکننده | ۲۲۰ اهم (مقدار نمونه؛ مطابق مدار خود اصلاح شود) |
| دکمه فشاری و مقاومت Pull-Up | ۱۰ کیلواهم (مقدار نمونه) |
| سنسور LM35 | برای تمرین ۱۱ |
| نرم‌افزارها | Proteus و Arduino IDE |

**اتصالات:** آند هر LED از طریق مقاومت به پین مربوطه و کاتد به ریل GND وصل است.

**مراحل کلی اجرا (برای همه تمرین‌ها):** مدار را در Proteus ببندید، کد را در Arduino IDE کامپایل کنید، فایل HEX را روی برد در پروتئوس بارگذاری کنید و شبیه‌سازی را اجرا کنید.


---

## ۵. تمرین‌های عملی

### تمرین ۱: کنترل مستقل دو LED

**صورت مسئله:** مداری طراحی کنید که دو LED به پین‌های مختلف وصل باشند و مستقل از هم روشن و خاموش شوند.

**مدار:** LED1 روی پین ۹ و LED2 روی پین ۱۰.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 1);
  delay(500);
  digitalWrite(led_pin_1, 0);
  delay(500);
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 0);
  delay(500);
  digitalWrite(led_pin_1, 0);
  delay(500);
}
```

**توضیح:** هر LED پین و فرمان مخصوص خود را دارد. در هر چرخه ۲ ثانیه‌ای: ثانیه ۰ تا ۰٫۵ هر دو روشن، ۰٫۵ تا ۱ فقط LED2، ۱ تا ۱٫۵ فقط LED1 و ۱٫۵ تا ۲ هر دو خاموش‌اند.

**نتیجه:** LED1 هر ۰٫۵ ثانیه و LED2 هر ۱ ثانیه تغییر وضعیت می‌دهد؛ یعنی دو LED مستقل از هم کنترل می‌شوند.

![t1](/images/c8d3f414-74e9-4be8-b077-b3341070947b.jpg)

---

### تمرین ۲: ۱۰ چشمک قرمز، سپس ۱ چشمک زرد

**صورت مسئله:** LED قرمز ۱۰ بار چشمک بزند و سپس LED زرد یک بار؛ با حلقه `for`.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  for(int i = 0; i < 10; i++){
    digitalWrite(led_pin_1, 1);
    delay(250);
    digitalWrite(led_pin_1, 0);
    delay(250);
  }
  digitalWrite(led_pin_2,1);
  delay(250);
  digitalWrite(led_pin_2,0);
  delay(250);
}
```

**توضیح:** حلقه `for` ده بار بدنه را تکرار می‌کند (هر چشمک ۰٫۵ ثانیه، جمعاً ۵ ثانیه). سپس LED زرد یک چشمک ۰٫۵ ثانیه‌ای می‌زند. کل چرخه ۵٫۵ ثانیه است.

**نتیجه:** ۱۰ چشمک LED قرمز و بعد ۱ چشمک LED زرد دیده شد و چرخه تکرار شد.

![t4](/images/897436ec-3ce6-4c0a-9df9-224069d6d1e0.jpg)


---

### تمرین ۳: روشن شدن ۲ ثانیه‌ای LED با دکمه

**صورت مسئله:** با فشردن دکمه، ۲LED ثانیه روشن شود و سپس خاموش گردد.

**مدار:** دکمه بین پین A0 و GND با مقاومت Pull-Up؛ فشردن دکمه یعنی LOW. LED روی پین ۹.

```cpp
uint8_t led_pin = 9;
uint8_t input_pin = A0;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(input_pin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(input_pin) == 0){
    digitalWrite(led_pin, 1);
    delay(2000);
    digitalWrite(led_pin, 0);
  }
}
```

**توضیح:** شرط `== 0` یعنی دکمه فشرده است (منطق فعال-پایین). در این حالت LED روشن می‌شود، ۲ ثانیه می‌ماند و خاموش می‌شود. در این ۲ ثانیه برنامه روی `delay` متوقف است و ورودی را نمی‌خواند.

**نتیجه:** با هر بار فشردن دکمه، LED دقیقاً ۲ ثانیه روشن ماند.

![t3](/images/dc2a642d-ef8f-42f0-9ba3-c4918ec32dbd.jpg)


---

### تمرین ۴: ۵ ثانیه LED اول، سپس ۳ ثانیه LED دوم

**صورت مسئله:** یک LED ۵ ثانیه روشن بماند و خاموش شود؛ بعد LED دیگر ۳ ثانیه روشن شود.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(led_pin_1, 1);
  delay(5000);
  digitalWrite(led_pin_1, 0);
  digitalWrite(led_pin_2, 1);
  delay(3000);
  digitalWrite(led_pin_2, 0);
}
```

**توضیح:** LED1 به‌مدت ۵ ثانیه و بلافاصله بعد از آن LED2 به‌مدت ۳ ثانیه روشن است. چرخه ۸ ثانیه‌ای تکرار می‌شود.

**نتیجه:** توالی ۵ ثانیه و ۳ ثانیه مطابق خواسته مشاهده شد.

تصویر مدار دقیقا مانند تمرین ۱ یا ۲.

---

### تمرین ۵: ۵ چشمک ۵۰۰ میلی‌ثانیه‌ای قرمز، سپس زرد

**صورت مسئله:** LED قرمز هر ۵۰۰ میلی‌ثانیه روشن و خاموش شود؛ پس از ۵ بار، LED زرد ۱ ثانیه روشن بماند.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  for(int i = 0; i < 5; i++){
    digitalWrite(led_pin_1, 1);
    delay(500);
    digitalWrite(led_pin_1, 0);
    delay(500);
  }
  digitalWrite(led_pin_2, 1);
  delay(1000);
  digitalWrite(led_pin_2, 0);
}
```

**توضیح:** ۵ چشمک قرمز (جمعاً ۵ ثانیه) و سپس روشن ماندن LED زرد. چرخه ۸ ثانیه‌ای است.


**نتیجه:** ۵ چشمک LED قرمز و سپس روشن ماندن LED زرد مشاهده شد.
تصویر مدار دقیقا مانند تمرین ۲.

---

### تمرین ۶: دو LED با تأخیرهای متفاوت

**صورت مسئله:** دو LED به‌طور متناوب و با زمان‌های تأخیر متفاوت روشن و خاموش شوند.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 1);
  delay(500);
  digitalWrite(led_pin_1, 0);
  delay(500);
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 0);
  delay(500);
  digitalWrite(led_pin_1, 0);
  delay(500);
}
```

**توضیح:** این کد با کد تمرین ۱ یکسان است. LED1 هر ۰٫۵ ثانیه و LED2 هر ۱ ثانیه تغییر وضعیت می‌دهد؛ پس تأخیر دو LED متفاوت است.

**نتیجه:** LED1 دو برابر سریع‌تر از LED2 چشمک زد.

تصویر مدار دقیقا مانند تمرین ۱.

---

### تمرین ۷: کنترل تعداد چشمک با متغیر سراسری

**صورت مسئله:** تعداد چشمک‌ها با یک متغیر سراسری کنترل شود؛ مقدار پیش‌فرض ۵ و بعداً قابل تغییر.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;
int led_blink_times = 5;
void blink(int blink_times){
    for(int i = 0; i < blink_times; i++){
    digitalWrite(led_pin_1, 1);
    delay(500);
    digitalWrite(led_pin_1, 0);
    delay(500);
  }

}
void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  blink(led_blink_times);
}

void loop() {
  // put your main code here, to run repeatedly:

}
```

**توضیح:** تابع `blink()` تعداد چشمک را به‌عنوان ورودی می‌گیرد و متغیر سراسری `led_blink_times` (مقدار ۵) به آن داده می‌شود. چون فراخوانی در `setup()` است و `loop()` خالی است، چشمک‌ها فقط یک بار بعد از ریست اجرا می‌شوند. با تغییر عدد این متغیر، تعداد چشمک‌ها عوض می‌شود.

**نتیجه:** LED1 پنج بار (جمعاً ۵ ثانیه) چشمک زد و سپس خاموش ماند.

![t7](/images/b1b4cc7b-0ec7-4211-85b5-7e46fe370a0e.jpg)


---

### تمرین ۸: ۲ ثانیه روشن، سپس خاموش‌شدن با دکمه

**صورت مسئله:** LED ۲ ثانیه روشن باشد و بعد با فشردن دکمه خاموش شود.

**مدار:** مانند تمرین ۳ (دکمه روی A0، LED روی پین ۹).

```cpp
uint8_t led_pin_1 = 9;
uint8_t input_pin = A0;
void setup() {
  // put your setup code here, to run once:
  pinMode(input_pin, INPUT);
  pinMode(9, OUTPUT);
  digitalWrite(led_pin_1, 1);
  delay(2000);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(input_pin) == 0){
    digitalWrite(led_pin_1, 0);
  }
}
```

**توضیح:** در `setup()` LED روشن می‌شود و ۲ ثانیه صبر می‌کند. سپس `loop()` مدام دکمه را می‌خواند و با فشرده شدن آن (LOW) LED را خاموش می‌کند.

**نتیجه:** LED بعد از ۲ ثانیه آماده خاموش شدن بود و با فشردن دکمه خاموش شد.

تصویر مدار دقیقا مانند تمرین ۳.

---

### تمرین ۹: ۱۰ چشمک قرمز و ۱ ثانیه زرد در حلقه

**صورت مسئله:** LED قرمز ۱۰ بار روشن و خاموش شود، سپس LED زرد ۱ ثانیه روشن بماند و این کار تکرار شود.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  for(int i = 0; i < 10; i++){
    digitalWrite(led_pin_1, 1);
    delay(250);
    digitalWrite(led_pin_1, 0);
    delay(250);
  }
  digitalWrite(led_pin_2, 1);
  delay(1000);
  digitalWrite(led_pin_2, 0);
}
```

**توضیح:** ده چشمک ۰٫۵ ثانیه‌ای (۵ ثانیه) و سپس ۱ ثانیه روشن بودن LED زرد؛ چرخه ۶ ثانیه‌ای در `loop()` مدام تکرار می‌شود.

**نتیجه:** الگوی ۱۰ چشمک قرمز و ۱ ثانیه زرد به‌صورت پیوسته تکرار شد.

تصویر مدار دقیقا مانند تمرین ۲.

---

### تمرین ۱۰: روشن شدن نوبتی هر LED برای ۵ ثانیه

**صورت مسئله:** هر ۵ ثانیه یک LED روشن شود و ۵ ثانیه بعد خاموش شود؛ سپس همین کار برای LED دیگر.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  delay(5000);
  digitalWrite(led_pin_1, 1);
  delay(5000);
  digitalWrite(led_pin_1, 0);
  delay(5000);
  digitalWrite(led_pin_2, 1);
  delay(5000);
  digitalWrite(led_pin_2, 0);
}
```

**توضیح:** چرخه ۲۰ ثانیه‌ای است: ثانیه ۵ تا ۱۰ فقط LED1 و ثانیه ۱۵ تا ۲۰ فقط LED2 روشن است؛ در بقیه زمان هر دو خاموش‌اند.

**نتیجه:** LED1 و LED2 به‌نوبت و هر کدام ۵ ثانیه روشن شدند.

تصویر مدار دقیقا مانند تمرین ۱ یا ۲.

---

### تمرین ۱۱: روشن شدن LED قرمز با دمای بالای ۳۰ درجه (LM35)

**صورت مسئله:** با سنسور دمای LM35، وقتی دما بیشتر از ۳۰ درجه شد LED قرمز روشن شود.

**مدار:** خروجی LM35 به A0 (تغذیه ۵ ولت و GND)، LED روی پین ۹.

```cpp
uint8_t led_pin = 9;
uint8_t input_pin = A0;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(input_pin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(analogRead(input_pin) > 61){
    digitalWrite(led_pin, 1);
  }
    if(analogRead(input_pin) <= 61){
    digitalWrite(led_pin, 0);
  }
}
```

**توضیح:** LM35 ده میلی‌ولت بر درجه می‌دهد؛ پس در ۳۰ درجه ولتاژ ۰٫۳ ولت است. عدد ADC معادل: ۰٫۳ ÷ ۵ × ۱۰۲۳ ≈ ۶۱٫۴. هر پله ADC برابر ۵ ÷ ۱۰۲۳ ≈ ۴٫۸۹ میلی‌ولت (حدود ۰٫۴۹ درجه) است. عدد ۶۱ معادل ۲۹٫۸ درجه و عدد ۶۲ معادل ۳۰٫۳ درجه است؛ بنابراین شرط `> 61` یعنی LED از حدود ۳۰ درجه به بالا روشن شود.

**نتیجه:** با تنظیم دما بالاتر از ۳۰ درجه LED قرمز روشن و با پایین‌تر آمدن دما خاموش شد.

![t11](/images/e0588fef-439a-4b0c-ae93-90de75070161.jpg)


---

### تمرین ۱۲: چشمک‌زدن دو LED با تأخیر ۱ و ۲ ثانیه

**صورت مسئله:** LED اول هر ۱ ثانیه و LED دوم هر ۲ ثانیه روشن و خاموش شود.

```cpp
uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 1);
  delay(1000);
  digitalWrite(led_pin_1, 0);
  delay(1000);
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 0);
  delay(1000);
  digitalWrite(led_pin_1, 0);
  delay(1000);
}
```

**توضیح:** ساختار مانند تمرین ۶ است ولی تأخیرها ۱ ثانیه‌اند: LED1 هر ۱ ثانیه و LED2 هر ۲ ثانیه تغییر وضعیت می‌دهد. چرخه کل ۴ ثانیه است.

**نتیجه:** LED2 دو برابر کندتر از LED1 تغییر وضعیت داد.

تصویر مدار دقیقا مانند تمرین ۱.

---

## ۶. نتیجه‌گیری

با اختصاص یک پین به هر LED، دو LED را مستقل از هم کنترل کردیم و با `digitalWrite()`، `delay()`، حلقه `for` و تابع، الگوهای زمانی مختلف ساختیم. ورودی دیجیتال (دکمه) و ورودی آنالوگ (LM35 با آستانه ۳۰ درجه) نیز با موفقیت خوانده شدند و رفتار همه تمرین‌ها در پروتئوس با خواسته جزوه مطابقت داشت.

**نکته مهم:** `delay()` کل برنامه را متوقف می‌کند. به همین دلیل «استقلال» دو LED در این تمرین‌ها با یک زمان‌بندی ثابت در یک حلقه ساخته شده است و در این مدت ورودی‌ها هم خوانده نمی‌شوند (مثلاً در تمرین ۳).

---

## ۷. پیشنهادات

1. جایگزینی `delay()` با `millis()` برای زمان‌بندی واقعاً مستقل دو LED و خواندن دکمه در لحظه.
2. استفاده از `INPUT_PULLUP` برای حذف مقاومت Pull-Up خارجی دکمه.
3. افزودن هیسترزیس (مثلاً روشن در ۳۰ و خاموش در ۲۸ درجه) به تمرین ۱۱ برای جلوگیری از چشمک‌زدن نزدیک آستانه.
4. نوشتن توابع کمکی بیشتر (مثل `blink(pin, times, ms)`) برای کوتاه‌تر شدن و تمیزتر شدن کد.

---

## ۸. منابع

1. م. ه. سلیمانی الموتی، جزوه آزمایشگاه سیستم‌های دیجیتال، «Arduino Learning notes».
2. مستندات رسمی آردوینو (Arduino Language Reference)، arduino.cc.
3. Texas Instruments، برگه‌اطلاعات LM35.