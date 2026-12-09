# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۱۳: کنترل RGB LED با آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | کنترل RGB LED با آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۲۹ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: نمایش هفت رنگ با فاصلهٔ دو ثانیه
- ۵.۲. تمرین ۲: تنظیم کانال قرمز با پتانسیومتر
- ۵.۳. تمرین ۳: افزایش و کاهش شدت قرمز با دو کلید
- ۵.۴. تمرین ۴: انتخاب رنگ با دکمه و تنظیم روشنایی با پتانسیومتر
- ۵.۵. تمرین ۵: چراغ شب با سنسور نور
- ۵.۶. تمرین ۶: دریافت مقدار RGB از سریال
- ۵.۷. تمرین ۷: تغییر رنگ بر اساس دما
- ۵.۸. تمرین ۸: پایش ولتاژ باتری
- ۵.۹. تمرین ۹: رنگ تصادفی هر پنج ثانیه
- ۵.۱۰. تمرین ۱۰: کنترل رنگ با بلوتوث
- ۵.۱۱. تمرین ۱۱: تغییر رنگ با دست زدن
- ۵.۱۲. تمرین ۱۲: تغییر رنگ بر اساس فاصله
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، کنترل LED RGB کاتد مشترک با PWM بررسی شد. دوازده برنامه شامل نمایش رنگ‌های ثابت، تنظیم کانال قرمز با پتانسیومتر، تغییر شدت با دو کلید، انتخاب رنگ با دکمه، واکنش به نور، دریافت RGB از سریال، رنگ بر اساس دما، پایش باتری، رنگ تصادفی، کنترل بلوتوث، واکنش به صدا و رنگ بر اساس فاصله اجرا شد. نتیجه نشان داد که ترکیب سه کانال PWM، طیف گسترده‌ای از رنگ‌ها را می‌سازد.

**کلمات کلیدی:** RGB LED، کاتد مشترک، PWM، HSV، LDR، TMP36، HC-SR04، بلوتوث، سنسور صدا

## ۲. مقدمه

LED RGB سه دیود قرمز، سبز و آبی را در یک بسته دارد. در نوع کاتد مشترک، پایهٔ مشترک به زمین وصل می‌شود و هر کانال با اعمال PWM روشن می‌شود. ترکیب شدت سه کانال رنگ‌های مختلف را می‌سازد: قرمز و سبز زرد، سبز و آبی فیروزه‌ای، قرمز و آبی ارغوانی و هر سه با هم سفید می‌سازند.

هر کانال باید مقاومت سری جداگانه داشته باشد تا جریان هر دیود محدود شود. پین‌های PWM مورد استفاده در این آزمایش ۳، ۵ و ۶ هستند؛ البته در برخی کدها از ۹، ۱۰ و ۱۱ نیز استفاده شده است. انتخاب پین باید با سیم‌بندی همان کد هماهنگ باشد.

برای تولید رنگ از مدل HSV استفاده می‌شود. در این مدل، زاویهٔ رنگ (Hue) بین ۰ تا ۳۶۰ درجه، اشباع (Saturation) و روشنایی (Value) بین ۰ و ۱ تعریف می‌شوند. تبدیل HSV به RGB سه مقدار ۰ تا ۲۵۵ تولید می‌کند که مستقیماً به `analogWrite` داده می‌شود. در سنسورها نیز مقدار آنالوگ یا پالس به بازه‌های تصمیم‌گیری نگاشت می‌شود.

| مفهوم | توضیح کوتاه |
|---|---|
| RGB LED کاتد مشترک | سه دیود با کاتد مشترک به GND |
| ترکیب رنگ | جمع نور سه کانال قرمز، سبز و آبی |
| مدل HSV | زاویهٔ رنگ، اشباع و روشنایی |
| LDR | مقاومت وابسته به نور در تقسیم‌کنندهٔ ولتاژ |
| TMP36 | سنسور دمای آنالوگ با خروجی ۱۰ میلی‌ولت بر درجه |
| HC-SR04 | سنسور اولتراسونیک فاصله با پالس اکو |
| PWM | تنظیم شدت هر کانال با مقدار ۰ تا ۲۵۵ |

## ۳. هدف آزمایش

- ۱. آشنایی با ساختار و سیم‌بندی LED RGB کاتد مشترک
- ۲. ساخت رنگ‌های مختلف با ترکیب سه کانال PWM
- ۳. کنترل رنگ با پتانسیومتر، دکمه، سریال و بلوتوث
- ۴. استفاده از سنسورهای نور، دما، صدا و فاصله برای تغییر رنگ
- ۵. پایش ولتاژ باتری و نمایش وضعیت با رنگ

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| LED RGB کاتد مشترک | ۱ عدد |
| مقاومت | ۳ عدد ۲۲۰ اهم برای کانال‌های رنگ |
| پتانسیومتر | ۱ عدد، ۱۰ کیلواهم |
| کلید فشاری | ۲ عدد، پین‌های ۲ و ۴ |
| LDR | ۱ عدد با مقاومت ۱۰ کیلواهم |
| TMP36 | ۱ عدد، خروجی به A2 |
| ماژول بلوتوث HC-05 یا HC-06 | ۱ عدد |
| سنسور صدا | ۱ عدد، خروجی آنالوگ به A1 |
| HC-SR04 | ۱ عدد، Trig به ۷ و Echo به ۸ |
| مقاومت تقسیم‌کننده | ۲ عدد ۱۰ کیلواهم برای پایش باتری |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با Virtual Terminal و مدل‌های سنسور
- کتابخانهٔ SoftwareSerial (هستهٔ آردوینو)

**مراحل اجرا:**

- ۱. اتصال کاتد مشترک RGB به GND و هر کانال با مقاومت ۲۲۰ اهم به پین PWM.
- ۲. اتصال سنسور یا ورودی مربوط به هر تمرین طبق توضیح مدار.
- ۳. کامپایل و اجرای برنامه و باز کردن Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۴. تغییر ورودی و مشاهدهٔ رنگ یا پیام‌های سریال.
- ۵. در تمرین بلوتوث، جفت شدن ماژول و ارسال فرمان‌های متنی.
- ۶. در تمرین فاصله، قرار دادن جسم در فاصله‌های کمتر از ۲۰، ۲۰ تا ۵۰، ۵۰ تا ۱۰۰ و بیشتر از ۱۰۰ سانتی‌متر.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: نمایش هفت رنگ با فاصلهٔ دو ثانیه

**صورت مسئله:** برنامه‌ای بنویس که RGB LED را هر ۲ ثانیه یک رنگ جدید نمایش دهد.

**مدار:** RGB کاتد مشترک: قرمز به پین ۳، سبز به پین ۵ و آبی به پین ۶، هر کدام با مقاومت ۲۲۰ اهم؛ کاتد به GND.

```cpp
/*
 * lab13_1.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که LED RGB را هر 2 ثانیه یک رنگ جدید نمایش دهد.
 *
 * سیم‌بندی (کاتد مشترک):
 *   R -> پین 3 با 220 اهم
 *   G -> پین 5 با 220 اهم
 *   B -> پین 6 با 220 اهم
 *   کاتد مشترک -> GND
 */
const uint8_t R = 3, G = 5, B = 6;

/* هر سطر: {R, G, B} */
const uint8_t COLORS[][3] = {
  {255,   0,   0},   // قرمز
  {  0, 255,   0},   // سبز
  {  0,   0, 255},   // آبی
  {255, 255,   0},   // زرد
  {  0, 255, 255},   // فیروزه‌ای
  {255,   0, 255},   // ارغوانی
  {255, 255, 255},   // سفید
};
const uint8_t N = sizeof(COLORS) / sizeof(COLORS[0]);

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_1: new RGB color every 2 seconds"));
}

void loop() {
  for (uint8_t i = 0; i < N; i++) {
    showColor(COLORS[i][0], COLORS[i][1], COLORS[i][2]);
    Serial.print(F("color "));
    Serial.print(i + 1);
    Serial.print(F("/"));
    Serial.print(N);
    Serial.print(F("  R="));
    Serial.print(COLORS[i][0]);
    Serial.print(F(" G="));
    Serial.print(COLORS[i][1]);
    Serial.print(F(" B="));
    Serial.println(COLORS[i][2]);
    delay(2000);                         // هر 2 ثانیه
  }
}
```

**توضیح:** آرایهٔ `COLORS` هفت رنگ قرمز، سبز، آبی، زرد، فیروزه‌ای، ارغوانی و سفید را نگه می‌دارد. تابع `showColor` سه مقدار را با `analogWrite` اعمال می‌کند. هر رنگ ۲۰۰۰ میلی‌ثانیه نمایش داده می‌شود و شمارهٔ رنگ در سریال چاپ می‌گردد.

**نتیجه:** هفت رنگ به ترتیب و هر کدام ۲ ثانیه نمایش داده می‌شوند؛ کل چرخه ۱۴ ثانیه است و سپس از قرمز تکرار می‌شود. برای نمونه، رنگ چهارم `R=255 G=255 B=0` و زرد است.

### تمرین ۲: تنظیم کانال قرمز با پتانسیومتر

**صورت مسئله:** از پتانسیومتر برای تنظیم مقدار یک رنگ در RGB LED استفاده کن.

**مدار:** RGB: قرمز به ۳، سبز به ۵ و آبی به ۶ با مقاومت ۲۲۰ اهم؛ پتانسیومتر به A0.

```cpp
/*
 * lab13_2.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از پتانسیومتر برای تنظیم مقدار یک رنگ در LED RGB
 * استفاده کن.
 *
 * اینجا کانال قرمز با پتانسیومتر کنترل می‌شود و سبز/آبی خاموش‌اند.
 * سیم‌بندی: R->3 ، G->5 ، B->6 (هر کدام 220 اهم) ؛ کاتد -> GND
 *           پتانسیومتر: 5V / GND / وسط -> A0
 */
const uint8_t R = 3, G = 5, B = 6;
const uint8_t POT = A0;
const uint8_t CHANNEL = R;        // رنگ قابل تنظیم

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  analogWrite(G, 0);
  analogWrite(B, 0);
  analogWrite(R, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_2: pot controls the red channel"));
}

void loop() {
  int raw = analogRead(POT);
  int value = map(raw, 0, 1023, 0, 255);

  analogWrite(CHANNEL, value);       // فقط یک کانال
  Serial.print(F("raw=")); Serial.print(raw);
  Serial.print(F("  red=")); Serial.println(value);
  delay(80);
}
```

**توضیح:** مقدار پتانسیومتر با `map` به ۰ تا ۲۵۵ نگاشت می‌شود و فقط روی کانال قرمز نوشته می‌شود. سبز و آبی در `setup` صفر می‌شوند و تغییر نمی‌کنند. مقدار خام و قرمز هر ۸۰ میلی‌ثانیه چاپ می‌شود.

**نتیجه:** با چرخاندن پتانسیومتر، LED از خاموش به قرمز کم‌رنگ و سپس قرمز کامل می‌رود و سبز و آبی خاموش می‌مانند. در وسط مسیر مقدار قرمز ۱۲۷ و رنگ حاصل قرمز نیمه‌روشن است.

### تمرین ۳: افزایش و کاهش شدت قرمز با دو کلید

**صورت مسئله:** با دو کلید فشاری، یکی شدت نور قرمز را زیاد و دیگری کم کند.

**مدار:** کلید افزایش به پین ۲ و کلید کاهش به پین ۴، هر دو به GND با INPUT_PULLUP؛ RGB روی پین‌های ۳، ۵ و ۶ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab13_3.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با دو کلید فشاری، یکی شدت نور قرمز را زیاد و دیگری
 * کم کند.
 *
 * سیم‌بندی: کلید افزایش -> D2 ، کلید کاهش -> D4 (هر دو به GND،
 *           با INPUT_PULLUP)
 *           R->3 ، G->5 ، B->6 (هر کدام 220 اهم) ، کاتد -> GND
 */
const uint8_t UP_BTN = 2;
const uint8_t DOWN_BTN = 4;
const uint8_t R = 3, G = 5, B = 6;

int redLevel = 128;                // شروع از وسط

bool pressed(uint8_t pin, bool &last) {
  bool now = (digitalRead(pin) == LOW);
  bool edge = now && !last;        // فقط لحظه فشرده شدن
  last = now;
  return edge;
}

void setup() {
  pinMode(UP_BTN, INPUT_PULLUP);
  pinMode(DOWN_BTN, INPUT_PULLUP);
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  analogWrite(G, 0); analogWrite(B, 0);
  analogWrite(R, redLevel);
  Serial.begin(9600);
  Serial.println(F("lab13_3: two buttons adjust red intensity"));
  Serial.print(F("start red = ")); Serial.println(redLevel);
}

void loop() {
  static bool lastUp = false, lastDown = false;

  if (pressed(UP_BTN, lastUp)) {
    redLevel = min(255, redLevel + 15);      // افزایش
    analogWrite(R, redLevel);
    Serial.print(F("UP   -> ")); Serial.println(redLevel);
  }
  if (pressed(DOWN_BTN, lastDown)) {
    redLevel = max(0, redLevel - 15);        // کاهش
    analogWrite(R, redLevel);
    Serial.print(F("DOWN -> ")); Serial.println(redLevel);
  }
  delay(20);                                 // پایداری کلید
}
```

**توضیح:** سطح قرمز از ۱۲۸ شروع می‌شود. تابع `pressed` فقط لبهٔ فشرده شدن را تشخیص می‌دهد تا نگه داشتن کلید باعث تغییر پیوسته نشود. هر فشار ۱۵ واحد به سطح قرمز اضافه یا کم می‌کند و مقدار بین ۰ و ۲۵۵ محدود می‌ماند.

**نتیجه:** با هر فشار کلید افزایش، مقدار قرمز ۱۵ واحد بیشتر می‌شود تا به ۲۵۵ برسد؛ با کلید کاهش تا ۰ پایین می‌آید. برای نمونه، پس از دو فشار افزایش از ۱۲۸ به ۱۵۸ می‌رسد و پیام `UP   -> 158` چاپ می‌شود.

### تمرین ۴: انتخاب رنگ با دکمه و تنظیم روشنایی با پتانسیومتر

**صورت مسئله:** با پتانسیومتر و دکمه فشاری رنگ RGB LED را تغییر بده.

**مدار:** RGB روی پین‌های ۳، ۵ و ۶؛ پتانسیومتر به A0؛ دکمه بین پین ۲ و GND با INPUT_PULLUP.

```cpp
/*
 * lab13_4.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با پتانسیومتر و دکمه فشاری، رنگ LED RGB را تغییر بده.
 *
 * عملکرد: دکمه بین شش رنگ از پیش تعریف‌شده می‌چرخد و پتانسیومتر
 * روشنایی (مقدار) رنگ انتخاب‌شده را تنظیم می‌کند.
 *
 * سیم‌بندی: R->3 ، G->5 ، B->6 (220 اهم) ؛ کاتد -> GND
 *           پتانسیومتر: 5V / GND / وسط -> A0
 *           دکمه: D2 -> GND (INPUT_PULLUP)
 */
const uint8_t R = 3, G = 5, B = 6;
const uint8_t POT = A0;
const uint8_t BUTTON = 2;

const uint8_t BASE[][3] = {
  {255, 0, 0}, {0, 255, 0}, {0, 0, 255},
  {255, 255, 0}, {0, 255, 255}, {255, 0, 255}
};
const uint8_t N = 6;
uint8_t selected = 0;

void showScaled(uint8_t idx, uint8_t scale) {
  uint8_t r = (uint16_t)BASE[idx][0] * scale / 255;
  uint8_t g = (uint16_t)BASE[idx][1] * scale / 255;
  uint8_t b = (uint16_t)BASE[idx][2] * scale / 255;
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);
  analogWrite(R, 0); analogWrite(G, 0); analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_4: button selects color, pot sets brightness"));
}

void loop() {
  static bool lastBtn = false;
  bool nowBtn = (digitalRead(BUTTON) == LOW);

  if (nowBtn && !lastBtn) {                 // لبه فشرده شدن
    selected = (selected + 1) % N;
    Serial.print(F("selected color #")); Serial.println(selected + 1);
    delay(30);                              // debounce
  }
  lastBtn = nowBtn;

  int raw = analogRead(POT);
  uint8_t bright = map(raw, 0, 1023, 0, 255);
  showScaled(selected, bright);

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  brightness=")); Serial.println(bright);
  delay(80);
}
```

**توضیح:** شش رنگ پایه در آرایهٔ `BASE` تعریف شده است. هر فشار دکمه رنگ بعدی را انتخاب می‌کند و پتانسیومتر روشنایی همان رنگ را مقیاس می‌دهد. تابع `showScaled` هر مؤلفه را در نسبت روشنایی ضرب می‌کند.

**نتیجه:** پیش از اولین فشار رنگ قرمز است؛ با هر فشار، رنگ به ترتیب سبز، آبی، زرد، فیروزه‌ای، ارغوانی و سپس قرمز عوض می‌شود. پتانسیومتر در هر رنگ، روشنایی را از خاموش تا کامل تغییر می‌دهد. پیام `selected color #n` و مقدار روشنایی چاپ می‌شود.

### تمرین ۵: چراغ شب با سنسور نور

**صورت مسئله:** یک سنسور نور (LDR) به مدار اضافه کن تا شدت روشنایی LED بر اساس نور محیط تنظیم شود.

**مدار:** LDR بین ۵ ولت و A1 و مقاومت ۱۰ کیلواهم بین A1 و GND؛ LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab13_5.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: یک سنسور نور (LDR) به مدار اضافه کن تا شدت روشنایی
 * LED بر اساس نور محیط تنظیم شود.
 *
 * منطق: در تاریکی LED روشن‌تر و در روشنایی LED کم‌نورتر می‌شود
 * (چراغ شب).
 *
 * سیم‌بندی: LDR بین 5V و A1 ؛ مقاومت 10k بین A1 و GND (تقسیم‌کننده)
 *           LED قرمز -> پین 9 (PWM) با 220 اهم -> GND
 */
const uint8_t LDR = A1;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_5: LDR-controlled night light"));
}

void loop() {
  int light = analogRead(LDR);        // نور بیشتر -> عدد بزرگ‌تر

  /* نور 0..1023 -> روشنایی 255..0 (معکوس) */
  int brightness = map(light, 0, 1023, 255, 0);
  analogWrite(LED, brightness);

  Serial.print(F("light ADC=")); Serial.print(light);
  Serial.print(F("  LED PWM=")); Serial.println(brightness);
  delay(120);
}
```

**توضیح:** مقدار LDR با `analogRead` خوانده می‌شود. هرچه نور بیشتر باشد عدد بزرگ‌تر است؛ بنابراین با `map(light, 0, 1023, 255, 0)` رابطه معکوس ساخته می‌شود. خروجی PWM هر ۱۲۰ میلی‌ثانیه چاپ می‌گردد.

**نتیجه:** در تاریکی کامل مقدار LDR نزدیک ۰ و PWM نزدیک ۲۵۵ است و LED تقریباً کامل روشن می‌شود؛ در نور زیاد PWM به ۰ می‌رسد و LED خاموش می‌شود. در نور متوسط، روشنایی متناسب و معکوس با نور محیط است.

### تمرین ۶: دریافت مقدار RGB از سریال

**صورت مسئله:** از پورت سریال مقدار RGB را دریافت کن و رنگ LED را تنظیم کن.

**مدار:** RGB روی پین‌های ۳، ۵ و ۶ با مقاومت ۲۲۰ اهم؛ کاتد به GND.

```cpp
/*
 * lab13_6.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: از پورت سریال مقدار RGB را دریافت کن و رنگ LED را
 * تنظیم کن.
 *
 * قالب ورودی:  R,G,B   مثلاً  255,0,128
 * سیم‌بندی: R->3 ، G->5 ، B->6 (هر کدام 220 اهم) ، کاتد -> GND
 */
const uint8_t R = 3, G = 5, B = 6;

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
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  analogWrite(R, 0); analogWrite(G, 0); analogWrite(B, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_6: send R,G,B (0..255 each)"));
}

void loop() {
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  int r, g, b;
  int n = sscanf(line.c_str(), "%d,%d,%d", &r, &g, &b);
  if (n != 3 || r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
    Serial.println(F("Invalid format. Use R,G,B with values 0..255."));
    return;
  }

  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);

  Serial.print(F("RGB set to "));
  Serial.print(r); Serial.print(F(", "));
  Serial.print(g); Serial.print(F(", "));
  Serial.println(b);
}
```

**توضیح:** ورودی به قالب `R,G,B` خوانده می‌شود و با `sscanf` سه عدد تجزیه می‌گردد. هر مقدار باید بین ۰ و ۲۵۵ باشد. در صورت معتبر بودن، سه مقدار با `analogWrite` اعمال و در سریال تأیید می‌شوند.

**نتیجه:** برای ورودی `255,0,128`، رنگ ارغوانی مایل به صورتی ساخته می‌شود و پیام `RGB set to 255, 0, 128` چاپ می‌گردد. ورودی نامعتبر مانند `300,0,0` با پیام `Invalid format` رد می‌شود و رنگ قبلی تغییر نمی‌کند.

### تمرین ۷: تغییر رنگ بر اساس دما

**صورت مسئله:** با استفاده از یک سنسور دما، رنگ LED را بر اساس دمای محیط تغییر بده.

**مدار:** TMP36: پایهٔ ۱ به ۵ ولت، پایهٔ ۲ به A2 و پایهٔ ۳ به GND؛ RGB روی پین‌های ۳، ۵ و ۶.

```cpp
/*
 * lab13_7.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از یک سنسور دما، رنگ LED را بر اساس دمای
 * محیط تغییر بده.
 *
 * سنسور: TMP36 (خروجی آنالوگ خطی، 10 mV/°C با آفست 500 mV)
 *   temp C = (Vout - 0.5) * 100
 *
 * سیم‌بندی: TMP36: پایه ۱ -> 5V ، پایه ۲ (خروجی) -> A2 ، پایه ۳ -> GND
 *           R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t SENSOR = A2;
const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_7: temperature -> RGB color"));
}

void loop() {
  int raw = analogRead(SENSOR);
  double volts = raw * 5.0 / 1023.0;
  double tempC = (volts - 0.5) * 100.0;    // تبدیل TMP36

  if (tempC < 20.0)       showColor(0, 0, 255);       // آبی: سرد
  else if (tempC < 25.0)  showColor(0, 200, 255);     // فیروزه‌ای
  else if (tempC < 30.0)  showColor(0, 255, 0);       // سبز: معتدل
  else if (tempC < 35.0)  showColor(255, 120, 0);     // نارنجی
  else                    showColor(255, 0, 0);       // قرمز: گرم

  Serial.print(F("TMP36 ADC=")); Serial.print(raw);
  Serial.print(F("  V=")); Serial.print(volts, 3);
  Serial.print(F("  T=")); Serial.print(tempC, 1);
  Serial.println(F(" C"));
  delay(500);
}
```

**توضیح:** ولتاژ TMP36 خوانده و با `(volts - 0.5) * 100` به دمای سلسیوس تبدیل می‌شود. پنج بازهٔ دمایی رنگ‌های آبی، فیروزه‌ای، سبز، نارنجی و قرمز را انتخاب می‌کنند. دما هر ۵۰۰ میلی‌ثانیه چاپ می‌شود.

**نتیجه:** برای دمای کمتر از ۲۰ درجه رنگ آبی، از ۲۰ تا کمتر از ۲۵ فیروزه‌ای، از ۲۵ تا کمتر از ۳۰ سبز، از ۳۰ تا کمتر از ۳۵ نارنجی و از ۳۵ به بالا قرمز نمایش داده می‌شود. در دمای حدود ۲۵ درجه، رنگ سبز است.

### تمرین ۸: پایش ولتاژ باتری

**صورت مسئله:** برنامه‌ای بنویس که اگر ولتاژ باتری کمتر از ۳٫۵ ولت شد، RGB LED قرمز شود.

**مدار:** باتری از طریق دو مقاومت ۱۰ کیلواهم به A4 تقسیم می‌شود؛ RGB روی پین‌های ۳، ۵ و ۶.

```cpp
/*
 * lab13_8.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای بنویس که اگر ولتاژ باتری کمتر از 3.5 ولت شد،
 * LED RGB قرمز شود.
 *
 * اندازه‌گیری باتری با تقسیم‌کننده مقاومتی (دو مقاومت 10k):
 *   Vbat --10k-- A4 --10k-- GND
 *   ولتاژ A4 = Vbat / 2  →  Vbat = 2 × V_A4
 * (برای باتری تا 10 ولت ایمن است)
 *
 * سیم‌بندی: R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t VBAT_PIN = A4;
const uint8_t R = 3, G = 5, B = 6;
const double LOW_LIMIT = 3.5;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_8: battery monitor (<3.5 V -> red)"));
}

void loop() {
  int raw = analogRead(VBAT_PIN);
  double vAdc = raw * 5.0 / 1023.0;
  double vBat = vAdc * 2.0;                 // نسبت تقسیم 1:2

  if (vBat < LOW_LIMIT) {
    showColor(255, 0, 0);                   // قرمز: باتری کم
    Serial.print(F("LOW BATTERY  "));
  } else {
    showColor(0, 255, 0);                   // سبز: سالم
    Serial.print(F("battery OK   "));
  }
  Serial.print(F("Vbat = ")); Serial.print(vBat, 2);
  Serial.println(F(" V"));
  delay(500);
}
```

**توضیح:** ولتاژ A4 خوانده و چون تقسیم مقاومتی ۱ به ۲ است، در ۲ ضرب می‌شود تا ولتاژ باتری به دست آید. اگر کمتر از ۳٫۵ ولت باشد رنگ قرمز و در غیر این صورت سبز نمایش داده می‌شود. مقدار باتری هر ۵۰۰ میلی‌ثانیه چاپ می‌گردد.

**نتیجه:** برای باتری ۳٫۲ ولت، ولتاژ A4 حدود ۱٫۶ ولت است، رنگ قرمز و پیام `LOW BATTERY  Vbat = 3.20 V` چاپ می‌شود. برای ۴٫۰ ولت رنگ سبز و پیام `battery OK` می‌آید.

### تمرین ۹: رنگ تصادفی هر پنج ثانیه

**صورت مسئله:** برنامه‌ای بنویس که هر ۵ ثانیه یک رنگ تصادفی برای RGB LED انتخاب کند.

**مدار:** RGB روی پین‌های ۳، ۵ و ۶ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab13_9.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که هر 5 ثانیه یک رنگ تصادفی برای LED RGB
 * انتخاب کند.
 *
 * سیم‌بندی: R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);

  /* بذر تصادفی از نویز پین آنالوگ آزاد + زمان */
  randomSeed(analogRead(A5) + micros());

  Serial.begin(9600);
  Serial.println(F("lab13_9: random color every 5 seconds"));
}

void loop() {
  uint8_t r = random(0, 256);          // 0..255
  uint8_t g = random(0, 256);
  uint8_t b = random(0, 256);

  showColor(r, g, b);
  Serial.print(F("random color  R=")); Serial.print(r);
  Serial.print(F(" G=")); Serial.print(g);
  Serial.print(F(" B=")); Serial.println(b);
  delay(5000);                          // هر 5 ثانیه
}
```

**توضیح:** بذر تصادفی از `analogRead(A5)` و `micros()` گرفته می‌شود تا توالی در هر اجرا متفاوت باشد. سه مقدار تصادفی ۰ تا ۲۵۵ تولید و اعمال می‌شود. هر رنگ ۵ ثانیه می‌ماند و مقادیر آن چاپ می‌گردد.

**نتیجه:** هر ۵ ثانیه یک رنگ جدید و معمولاً نامنظم نمایش داده می‌شود و مقادیر `R`، `G` و `B` در سریال چاپ می‌شوند. رنگ‌ها تکرارپذیر نیستند و به بذر تصادفی وابسته‌اند.

### تمرین ۱۰: کنترل رنگ با بلوتوث

**صورت مسئله:** با استفاده از بلوتوث و اپلیکیشن موبایل، رنگ LED را تغییر بده.

**مدار:** HC-05 یا HC-06: TX ماژول به پین ۲ و RX ماژول به پین ۳؛ RGB روی پین‌های ۹، ۱۰ و ۱۱ با مقاومت ۲۲۰ اهم.

```cpp
/*
 * lab13_10.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از بلوتوث و اپلیکیشن موبایل، رنگ LED را
 * تغییر بده.
 *
 * ماژول HC-05/HC-06 در حالت UART:
 *   TX ماژول -> D2 (RX نرم‌افزاری)
 *   RX ماژول -> D3 (TX نرم‌افزاری)
 *   VCC -> 5V ، GND -> GND
 * توجه: RX ماژول 3.3V است؛ برای امنیت از تقسیم‌کننده (1k/2k) استفاده کنید.
 *
 * دستورات (از اپلیکیشن Serial Bluetooth Terminal):
 *   R,G,B    → مثلاً 255,0,128
 *   OFF      → خاموش
 *   RANDOM   → رنگ تصادفی
 *
 * چون D2/D3 برای بلوتوث استفاده شده‌اند، کانال‌های RGB به پین‌های
 * PWM 9، 10 و 11 منتقل شده‌اند.
 */
#include <SoftwareSerial.h>

SoftwareSerial bt(2, 3);        // RX, TX
const uint8_t R = 9, G = 10, B = 11;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  bt.begin(9600);                       // نرخ پیش‌فرض HC-05/06
  randomSeed(analogRead(A5) + micros());
  Serial.println(F("lab13_10: Bluetooth RGB control"));
  Serial.println(F("commands: R,G,B | OFF | RANDOM"));
  bt.println(F("RGB ready. Send R,G,B | OFF | RANDOM"));
}

void loop() {
  if (!bt.available()) return;

  String cmd = bt.readStringUntil('\n');
  cmd.trim();
  cmd.toUpperCase();
  Serial.print(F("BT cmd: ")); Serial.println(cmd);

  if (cmd == "OFF") {
    showColor(0, 0, 0);
    bt.println(F("OFF"));
    return;
  }
  if (cmd == "RANDOM") {
    uint8_t r = random(0, 256), g = random(0, 256), b = random(0, 256);
    showColor(r, g, b);
    bt.print(F("RANDOM ")); bt.print(r); bt.print(','); bt.print(g);
    bt.print(','); bt.println(b);
    return;
  }

  int r, g, b;
  if (sscanf(cmd.c_str(), "%d,%d,%d", &r, &g, &b) == 3 &&
      r >= 0 && r <= 255 && g >= 0 && g <= 255 && b >= 0 && b <= 255) {
    showColor(r, g, b);
    bt.print(F("OK ")); bt.print(r); bt.print(','); bt.print(g);
    bt.print(','); bt.println(b);
  } else {
    bt.println(F("ERR: use R,G,B | OFF | RANDOM"));
  }
}
```

**توضیح:** یک پورت نرم‌افزاری با `SoftwareSerial bt(2, 3)` ساخته می‌شود. فرمان‌های `R,G,B`، `OFF` و `RANDOM` پذیرفته می‌شوند. ورودی با `readStringUntil` خوانده، `trim` و به حروف بزرگ تبدیل می‌شود. پاسخ فرمان روی بلوتوث و سریال چاپ می‌گردد.

**نتیجه:** با ارسال `255,0,0` رنگ قرمز، با `OFF` خاموشی و با `RANDOM` یک رنگ تصادفی اعمال می‌شود. پاسخ `OK 255,0,0` یا `RANDOM ...` از ماژول بلوتوث دریافت می‌شود. فرمان نامعتبر پیام `ERR: use R,G,B | OFF | RANDOM` می‌دهد.

### تمرین ۱۱: تغییر رنگ با دست زدن

**صورت مسئله:** برنامه‌ای بنویس که با دست زدن (سنسور صدا) رنگ RGB LED تغییر کند.

**مدار:** سنسور صدا: VCC به ۵ ولت، GND به GND و خروجی آنالوگ به A1؛ RGB روی پین‌های ۳، ۵ و ۶.

```cpp
/*
 * lab13_11.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: برنامه‌ای که با دست زدن (سنسور صدا) رنگ LED RGB تغییر
 * کند.
 *
 * سنسور صدا (ماژول KY-038 یا مشابه): خروجی آنالوگ AO -> A1
 *   یک دست زدن، یک پیک ولتاژ ایجاد می‌کند؛ برنامه با آستانه و
 *   زمان مرده (refractory) آن را تشخیص می‌دهد.
 *
 * سیم‌بندی: سنسور صدا VCC->5V ، GND->GND ، AO->A1
 *           R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t SOUND = A1;
const uint8_t R = 3, G = 5, B = 6;

const uint8_t COLORS[][3] = {
  {255, 0, 0}, {0, 255, 0}, {0, 0, 255}, {255, 255, 0}, {255, 0, 255}
};
const uint8_t N = 5;
uint8_t idx = 0;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(255, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_11: clap to change RGB color"));
  Serial.println(F("adjust threshold in code for your sensor"));
}

void loop() {
  static unsigned long lastClap = 0;
  static bool armed = true;

  int level = analogRead(SOUND);
  const int THRESHOLD = 550;
  const int QUIET = 300;

  if (armed && level > THRESHOLD && millis() - lastClap > 400) {
    idx = (idx + 1) % N;
    showColor(COLORS[idx][0], COLORS[idx][1], COLORS[idx][2]);
    lastClap = millis();
    armed = false;                        // منتظر فروکش صدا
    Serial.print(F("CLAP detected (level "));
    Serial.print(level);
    Serial.print(F(") -> color #"));
    Serial.println(idx + 1);
  }
  if (!armed && level < QUIET) armed = true;   // آماده دست بعدی

  delay(5);
}
```

**توضیح:** سطح صدا با `analogRead` خوانده می‌شود. اگر از آستانهٔ ۵۵۰ بالاتر برود و از آخرین دست حداقل ۴۰۰ میلی‌ثانیه گذشته باشد، رنگ بعدی انتخاب می‌شود. برنامه تا پایین آمدن سطح زیر ۳۰۰ صبر می‌کند تا یک دست چند بار شمرده نشود.

**نتیجه:** در شروع رنگ قرمز است؛ با هر دست زدن رنگ به ترتیب سبز، آبی، زرد، ارغوانی و سپس قرمز می‌شود و پیام `CLAP detected` با شمارهٔ رنگ چاپ می‌گردد. صداهای پیوسته و طولانی تغییر رنگ پشت سر هم ایجاد نمی‌کنند.

### تمرین ۱۲: تغییر رنگ بر اساس فاصله

**صورت مسئله:** با استفاده از سنسور فاصله، رنگ LED را بر اساس فاصلهٔ جسم تغییر بده.

**مدار:** HC-SR04: VCC به ۵ ولت، GND به GND، Trig به ۷ و Echo به ۸؛ RGB روی پین‌های ۳، ۵ و ۶.

```cpp
/*
 * lab13_12.ino  —  Arduino Uno (ATmega328P)
 * صورت مسئله: با استفاده از سنسور فاصله، رنگ LED را بر اساس فاصله
 * جسم تغییر بده.
 *
 * سنسور: HC-SR04 (اولتراسونیک)
 *   VCC->5V ، GND->GND ، Trig->D7 ، Echo->D8
 *   فاصله (cm) = مدت پالس بازگشت (µs) ÷ 58
 *
 * سیم‌بندی RGB: R->3 ، G->5 ، B->6 (220 اهم) ، کاتد -> GND
 */
const uint8_t TRIG = 7;
const uint8_t ECHO = 8;
const uint8_t R = 3, G = 5, B = 6;

void showColor(uint8_t r, uint8_t g, uint8_t b) {
  analogWrite(R, r); analogWrite(G, g); analogWrite(B, b);
}

double readDistanceCm() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  unsigned long dur = pulseIn(ECHO, HIGH, 30000UL);  // حداکثر 30 ms
  if (dur == 0) return -1.0;                          // بدون اکو
  return dur / 58.0;
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(R, OUTPUT); pinMode(G, OUTPUT); pinMode(B, OUTPUT);
  showColor(0, 0, 0);
  Serial.begin(9600);
  Serial.println(F("lab13_12: distance -> RGB color"));
}

void loop() {
  double d = readDistanceCm();

  if (d < 0)            showColor(0, 0, 0);        // خطا/بدون جسم
  else if (d < 20.0)    showColor(255, 0, 0);      // نزدیک: قرمز
  else if (d < 50.0)    showColor(255, 255, 0);    // میانی: زرد
  else if (d < 100.0)   showColor(0, 255, 0);      // دور: سبز
  else                  showColor(0, 0, 255);      // خیلی دور: آبی

  Serial.print(F("distance = "));
  if (d < 0) Serial.println(F("no echo"));
  else { Serial.print(d, 1); Serial.println(F(" cm")); }
  delay(200);
}
```

**توضیح:** یک پالس ۱۰ میکروثانیه‌ای به Trig داده می‌شود و مدت پالس Echo با `pulseIn` اندازه‌گیری می‌شود. فاصله از `duration / 58` به سانتی‌متر تبدیل می‌شود. بازه‌های کمتر از ۲۰، ۲۰ تا ۵۰، ۵۰ تا ۱۰۰ و بیشتر از ۱۰۰ سانتی‌متر به ترتیب قرمز، زرد، سبز و آبی می‌دهند.

**نتیجه:** جسم نزدیک‌تر از ۲۰ سانتی‌متر رنگ قرمز، از ۲۰ تا کمتر از ۵۰ زرد، از ۵۰ تا کمتر از ۱۰۰ سبز و از ۱۰۰ به بالا آبی ایجاد می‌کند. اگر اکو دریافت نشود، LED خاموش می‌ماند و `no echo` چاپ می‌شود. فاصله هر ۲۰۰ میلی‌ثانیه به‌روز می‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | نمایش هفت رنگ با فاصلهٔ دو ثانیه | هفت رنگ ثابت هر ۲ ثانیه |
| ۲ | تنظیم کانال قرمز با پتانسیومتر | کنترل فقط کانال قرمز با پتانسیومتر |
| ۳ | افزایش و کاهش شدت قرمز با دو کلید | تغییر پله‌ای ۱۵ واحدی شدت قرمز با دو کلید |
| ۴ | انتخاب رنگ با دکمه و تنظیم روشنایی با پتانسیومتر | شش رنگ قابل انتخاب و روشنایی پیوسته |
| ۵ | چراغ شب با سنسور نور | روشن شدن LED در تاریکی و خاموشی در نور |
| ۶ | دریافت مقدار RGB از سریال | تنظیم رنگ با فرمان R,G,B از سریال |
| ۷ | تغییر رنگ بر اساس دما | پنج رنگ متناظر با پنج بازهٔ دمایی |
| ۸ | پایش ولتاژ باتری | قرمز برای باتری زیر ۳٫۵ ولت و سبز برای بالای آن |
| ۹ | رنگ تصادفی هر پنج ثانیه | تولید رنگ تصادفی هر ۵ ثانیه |
| ۱۰ | کنترل رنگ با بلوتوث | کنترل RGB با فرمان‌های بلوتوث |
| ۱۱ | تغییر رنگ با دست زدن | تغییر رنگ با هر دست زدن و زمان مردهٔ ۴۰۰ میلی‌ثانیه |
| ۱۲ | تغییر رنگ بر اساس فاصله | چهار رنگ برای چهار بازهٔ فاصله |

## ۷. تحلیل

چشم انسان به نسبت سه کانال RGB حساس است و یک مقدار PWM یکسان در هر سه کانال، سفید خنثی نمی‌سازد؛ LEDهای واقعی بازدهی متفاوتی دارند. به همین دلیل رنگ سفید در عمل مایل به آبی یا سبز دیده می‌شود و در صورت نیاز باید با ضریب اصلاح همراه شود.

در تمرین ۱، جزوه پین‌های ۹، ۱۰ و ۱۱ را پیشنهاد داده اما کد از پین‌های ۳، ۵ و ۶ استفاده می‌کند. هر دو مجموعه PWM هستند و رفتار یکسان است؛ سیم‌بندی باید مطابق کد باشد. ⚠️

در تمرین ۱۰، استفاده از `SoftwareSerial` روی پین‌های ۲ و ۳ باعث می‌شود این پین‌ها برای RGB در دسترس نباشند؛ بنابراین کد کانال‌ها را به ۹، ۱۰ و ۱۱ منتقل کرده است. در Proteus، شبیه‌سازی کامل بلوتوث معمولاً با ترمینال مجازی روی همان پین‌ها انجام می‌شود.

در تمرین ۱۱، آستانهٔ ۵۵۰ و سطح سکوت ۳۰۰ برای یک ماژول خاص انتخاب شده‌اند و برای سنسورهای دیگر باید کالیبره شوند. در تمرین ۱۲ نیز ضریب ۵۸ تقریب سرعت صوت در هواست و دقت آن به دما و مشخصات سنسور وابسته است.

## ۸. نتیجه‌گیری

LED RGB با سه کانال PWM، ترکیب رنگ‌های گسترده‌ای را ممکن می‌کند. در این آزمایش، رنگ‌های ثابت، تنظیم دستی، انتخاب با دکمه، واکنش به نور، دما، صدا و فاصله و کنترل سریال و بلوتوث پیاده شد. همهٔ برنامه‌ها رنگ یا رفتار تعریف‌شده را تولید کردند و نکتهٔ اصلی، هماهنگی پین‌ها، مقاومت هر کانال و کالیبراسیون سنسورها بود.

## ۹. پیشنهادات

- ۱. برای رنگ سفید دقیق، سه کانال با ضریب اصلاح و اندازه‌گیری نوری کالیبره شوند.
- ۲. برای سنسورهای صدا و فاصله، آستانه و ضریب تبدیل با شرایط محیط تنظیم شود.
- ۳. در استفاده از بلوتوث، سطح ولتاژ RX ماژول با تقسیم‌کننده به ۳٫۳ ولت محدود شود.
- ۴. برای هر کانال RGB مقاومت جداگانه و جریان مجاز دیود در نظر گرفته شود.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ سیزدهم: کنترل RGB LED با آردوینو، ۲۹ آذر ۱۴۰۵.
- ۲. Arduino Reference: analogWrite, map, tone, SoftwareSerial, pulseIn (arduino.cc).
- ۳. Analog Devices TMP36 Datasheet.
- ۴. HC-SR04 Ultrasonic Sensor Datasheet.
- ۵. HC-05 Bluetooth Module Datasheet.
