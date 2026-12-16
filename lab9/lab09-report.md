# گزارش کار آزمایشگاه سیستم‌های دیجیتال ۱

## آزمایش ۹: قانون اهم و پتانسیومتر در آردوینو

| مورد | مشخصات |
|---|---|
| **دانشگاه** | دانشگاه بین‌المللی امام خمینی (ره) |
| **دانشکده** | فنی و مهندسی |
| **گروه** | مهندسی برق |
| **عنوان آزمایش** | قانون اهم و پتانسیومتر در آردوینو |
| **نام دانشجو** | پارسا میرزاآقا |
| **شماره دانشجویی** | ۴۰۳۶۳۲۳۰۳۷ |
| **نام دانشجو (۲)** | نورا هندی |
| **شماره دانشجویی (۲)** | ۴۰۳۶۱۲۰۰۷۵ |
| **تقسیم تمرین‌ها** | پارسا میرزاآقا تمرین‌های فرد و نورا هندی تمرین‌های زوج را انجام داده‌اند |
| **نام استاد** | آقای سلیمانی |
| **تاریخ** | ۲۳ آذر ۱۴۰۵ |

---

## فهرست مطالب

- ۱. چکیده
- ۲. مقدمه
- ۳. هدف آزمایش
- ۴. شرح مدار و تجهیزات
- ۵. کد و توضیح / قسمت عملی
- ۵.۱. تمرین ۱: کنترل روشنایی LED با پتانسیومتر
- ۵.۲. تمرین ۲: اعمال ولتاژ پتانسیومتر و نمایش آن
- ۵.۳. تمرین ۳: محاسبهٔ ولتاژ با قانون اهم
- ۵.۴. تمرین ۴: کنترل روشنایی با نگاشت کامل
- ۵.۵. تمرین ۵: دریافت ولتاژ پتانسیومتر از سریال
- ۵.۶. تمرین ۶: ولتاژ لازم برای جریان ۱۰ میلی‌آمپر
- ۵.۷. تمرین ۷: کنترل مستقل دو LED با دو پتانسیومتر
- ۵.۸. تمرین ۸: اعمال یک ولتاژ به سه LED
- ۵.۹. تمرین ۹: ثبت پیوستهٔ ولتاژ پتانسیومتر
- ۵.۱۰. تمرین ۱۰: محاسبهٔ جریان عبوری از مقاومت
- ۵.۱۱. تمرین ۱۱: نمایش ولتاژ اعمال‌شده به LED
- ۵.۱۲. تمرین ۱۲: کنترل پیوسته با گزارش وضعیت
- ۶. نتایج
- ۷. تحلیل
- ۸. نتیجه‌گیری
- ۹. پیشنهادات
- ۱۰. منابع

---

## ۱. چکیده

در این آزمایش، پتانسیومتر به عنوان یک تقسیم‌کنندهٔ ولتاژ متغیر به آردوینو متصل شد و مقدار آن با `analogRead` خوانده شد. دوازده تمرین شامل کنترل روشنایی LED، محاسبهٔ ولتاژ و جریان با قانون اهم، کنترل دو LED به صورت مستقل، نمایش پیوستهٔ ولتاژ و محاسبهٔ ولتاژ لازم برای جریان ۱۰ میلی‌آمپر اجرا شد. نتیجه نشان داد که مقدار ADC به ولتاژ و سپس به رفتار LED یا عدد گزارش‌شده تبدیل می‌شود.

**کلمات کلیدی:** قانون اهم، پتانسیومتر، analogRead، تقسیم ولتاژ، ADC، جریان، مقاومت سری

## ۲. مقدمه

قانون اهم رابطهٔ بین ولتاژ، جریان و مقاومت را بیان می‌کند: V = I × R. در مدار LED، مقاومت سری جریان را محدود می‌کند؛ برای مثال با جریان ۱۰ میلی‌آمپر و مقاومت ۲۲۰ اهم، افت ولتاژ روی مقاومت ۲٫۲ ولت می‌شود. این محاسبه مبنای تمرین ۶ است.

پتانسیومتر یک مقاومت سه‌پایه است. دو سر آن به ۵ ولت و زمین و پایهٔ وسط (wiper) به ورودی آنالوگ وصل می‌شود. با چرخاندن محور، نسبت مقاومت دو بخش تغییر می‌کند و ولتاژ پایهٔ وسط بین ۰ تا ۵ ولت تغییر می‌کند: V_out = (R2 / R_total) × V_in.

آردوینو Uno شش ورودی آنالوگ دارد که ولتاژ ۰ تا ۵ ولت را به عدد ۰ تا ۱۰۲۳ تبدیل می‌کنند. برای برگرداندن عدد به ولتاژ از `V = raw × 5.0 / 1023.0` استفاده می‌شود. برای کنترل روشنایی، این عدد باید به بازهٔ ۰ تا ۲۵۵ نگاشت شود؛ `map(raw, 0, 1023, 0, 255)` این کار را انجام می‌دهد و تقسیم بر ۴ نیز تقریباً همان نتیجه را می‌دهد.

| مفهوم | توضیح کوتاه |
|---|---|
| قانون اهم | V = I × R؛ رابطهٔ ولتاژ، جریان و مقاومت |
| پتانسیومتر | مقاومت متغیر سه‌پایه برای ساخت ولتاژ متغیر |
| تقسیم ولتاژ | V_out = R2 / (R1 + R2) × V_in |
| analogRead | تبدیل ولتاژ ۰ تا ۵ ولت به عدد ۰ تا ۱۰۲۳ |
| map | نگاشت خطی ۰ تا ۱۰۲۳ به ۰ تا ۲۵۵ |
| مقاومت سری LED | محدود کردن جریان LED و جلوگیری از آسیب |

## ۳. هدف آزمایش

- ۱. آشنایی با اتصال و عملکرد پتانسیومتر
- ۲. خواندن ولتاژ متغیر با analogRead و تبدیل آن به ولتاژ واقعی
- ۳. کنترل شدت روشنایی LED با پتانسیومتر
- ۴. محاسبهٔ ولتاژ و جریان با قانون اهم و نمایش نتیجه
- ۵. کنترل مستقل چند LED و نمایش پیوستهٔ تغییرات ولتاژ

## ۴. شرح مدار و تجهیزات

| قطعه | مشخصات |
|---|---|
| Arduino Uno | ۱ عدد |
| پتانسیومتر | ۱ یا ۲ عدد، ۱۰ کیلواهم |
| LED قرمز | ۱ عدد، پین ۹ با مقاومت ۲۲۰ اهم |
| LED زرد | ۱ عدد، پین ۱۰ با مقاومت ۲۲۰ اهم |
| مقاومت | ۲ عدد ۲۲۰ اهم |
| سیم‌کشی شماتیک Proteus | اتصال قطعات در محیط شماتیک | به تعداد لازم |

**نرم‌افزار:**

- Arduino IDE 2.x
- Proteus 8 با پتانسیومتر و Virtual Terminal
- Arduino AVR Core

**مراحل اجرا:**

- ۱. اتصال دو سر پتانسیومتر به ۵ ولت و GND و پایهٔ وسط به A0.
- ۲. اتصال LEDها به پین‌های ۹ و ۱۰ با مقاومت ۲۲۰ اهم.
- ۳. کامپایل و اجرای هر تمرین و باز کردن Virtual Terminal با نرخ ۹۶۰۰ باد.
- ۴. چرخاندن پتانسیومتر از حداقل تا حداکثر و ثبت مقدار ADC، ولتاژ و PWM.
- ۵. در تمرین‌های محاسباتی، ورودی جریان و مقاومت را وارد و نتیجه را بررسی کردن.
- ۶. مقایسهٔ مقدار محاسبه‌شده با اندازه‌گیری ولت‌متر در Proteus.

## ۵. کد و توضیح / قسمت عملی

### تمرین ۱: کنترل روشنایی LED با پتانسیومتر

**صورت مسئله:** مداری طراحی کن که با پتانسیومتر شدت روشنایی LED تغییر کند؛ از analogRead و analogWrite استفاده کن.

**مدار:** پتانسیومتر ۱۰ کیلواهم: دو سر به ۵ ولت و GND، وسط به A0. LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_1: potentiometer -> LED brightness"));
}

void loop() {
  int raw = analogRead(POT);        // 0..1023
  int pwm = raw / 4;                // 1023/4 = 255 -> simple mapping

  analogWrite(LED, pwm);

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  PWM = ")); Serial.println(pwm);
  delay(100);
}
```

**توضیح:** مقدار خام ADC بین ۰ تا ۱۰۲۳ خوانده می‌شود و با تقسیم بر ۴ به بازهٔ ۰ تا ۲۵۵ تبدیل می‌شود. نتیجه به `analogWrite` داده می‌شود و مقدار ADC و PWM هر ۱۰۰ میلی‌ثانیه چاپ می‌گردد.

**نتیجه:** با چرخاندن پتانسیومتر از صفر تا حداکثر، PWM از ۰ تا ۲۵۵ تغییر می‌کند و LED از خاموشی کامل تا روشنایی کامل می‌رود. در وسط مسیر مقدار ADC حدود ۵۱۲ و PWM حدود ۱۲۸ است.

### تمرین ۲: اعمال ولتاژ پتانسیومتر و نمایش آن

**صورت مسئله:** با پتانسیومتر ولتاژ ورودی را به LED اعمال کن و شدت روشنایی را تغییر بده؛ مقدار ولتاژ را در سریال نمایش بده.

**مدار:** پتانسیومتر: ۵ ولت، GND و وسط به A0. LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_2: pot voltage -> LED, voltage printed"));
}

void loop() {
  int raw = analogRead(POT);
  double volts = raw * 5.0 / 1023.0;    // convert ADC to voltage
  int pwm = raw / 4;

  analogWrite(LED, pwm);

  Serial.print(F("V = ")); Serial.print(volts, 2);
  Serial.print(F(" V   PWM = ")); Serial.print(pwm);
  Serial.print(F("   duty = ")); Serial.print((pwm * 100) / 255);
  Serial.println(F("%"));
  delay(150);
}
```

**توضیح:** ولتاژ از `raw * 5.0 / 1023.0` محاسبه و با دو رقم اعشار چاپ می‌شود. مقدار PWM از تقسیم خام بر ۴ به دست می‌آید و درصد دیوتی‌سیکل نیز گزارش می‌شود.

**نتیجه:** در ابتدای مسیر ولتاژ حدود ۰٫۰۰ ولت و PWM صفر است؛ در وسط حدود ۲٫۵۰ ولت و PWM ۱۲۸؛ در انتها حدود ۵٫۰۰ ولت و PWM ۲۵۵. روشنایی LED متناسب با همین ولتاژ تغییر می‌کند.

### تمرین ۳: محاسبهٔ ولتاژ با قانون اهم

**صورت مسئله:** با قانون اهم از جریان و مقاومت یک مدار، ولتاژ اعمال‌شده به LED را تعیین کن و نتیجه را در سریال چاپ کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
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

double readInRange(const __FlashStringHelper *prompt, double minv, double maxv) {
  for (;;) {
    Serial.println(prompt);
    String s = readLine();
    if (s.length() == 0) { Serial.println(F("Timeout, retry.")); continue; }
    char *end = nullptr;
    double v = strtod(s.c_str(), &end);
    if (end != s.c_str() && *end == '\0' && v >= minv && v <= maxv) return v;
    Serial.println(F("Invalid value, retry."));
  }
}

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_3: Ohm's law  V = I * R"));
}

void loop() {
  double iMa = readInRange(F("Current I in mA (0-100):"), 0.0, 100.0);
  double r   = readInRange(F("Resistance R in ohm (1-100000):"), 1.0, 100000.0);

  double iA = iMa / 1000.0;            // milliamps -> amps
  double v  = iA * r;                  // Ohm's law

  Serial.print(F("V = I * R = "));
  Serial.print(iA, 4); Serial.print(F(" A * "));
  Serial.print(r, 0);  Serial.print(F(" ohm = "));
  Serial.print(v, 3);  Serial.println(F(" V"));

  /* show result on LED: 0..5 V -> brightness 0..255 */
  int pwm = (v >= 5.0) ? 255 : (int)(v / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);
  Serial.print(F("LED brightness set to PWM "));
  Serial.println(pwm);
}
```

**توضیح:** جریان بر حسب میلی‌آمپر (بازهٔ ۰ تا ۱۰۰) و مقاومت بر حسب اهم (بازهٔ ۱ تا ۱۰۰۰۰۰) با `readInRange` و `strtod` از یک خط کامل گرفته می‌شود؛ ورودی دارای کاراکتر اضافه یا خارج از بازه دوباره پرسیده می‌شود. جریان به آمپر تبدیل شده و با `V = I × R` ولتاژ محاسبه می‌شود. سپس ولتاژ ۰ تا ۵ به PWM ۰ تا ۲۵۵ نگاشت می‌شود.

**نتیجه:** برای جریان ۱۰ میلی‌آمپر و مقاومت ۲۲۰ اهم، ولتاژ ۲٫۲ ولت محاسبه می‌شود و PWM برابر ۱۱۲ می‌گردد. برای ۵ میلی‌آمپر و ۱۰۰۰ اهم، ولتاژ ۵ ولت و PWM ۲۵۵ گزارش می‌شود.

### تمرین ۴: کنترل روشنایی با نگاشت کامل

**صورت مسئله:** پتانسیومتر را به آردوینو وصل کن، ولتاژ ورودی را تغییر بده و با analogWrite شدت روشنایی LED را تغییر بده.

**مدار:** پتانسیومتر به A0؛ LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_4: turn the pot to change the LED brightness"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = map(raw, 0, 1023, 0, 255);   // full-range mapping
  analogWrite(LED, pwm);

  Serial.print(F("pot = ")); Serial.print(raw);
  Serial.print(F(" / 1023  ->  PWM = ")); Serial.println(pwm);
  delay(100);
}
```

**توضیح:** این تمرین از `map(raw, 0, 1023, 0, 255)` استفاده می‌کند که نگاشت خطی کامل‌تری نسبت به تقسیم بر ۴ دارد. مقدار خام و PWM هر ۱۰۰ میلی‌ثانیه چاپ می‌شوند.

**نتیجه:** در raw برابر ۰ خروجی صفر، در ۵۱۲ خروجی حدود ۱۲۷ و در ۱۰۲۳ خروجی ۲۵۵ است. روشنایی در تمام مسیر پتانسیومتر به صورت پیوسته تغییر می‌کند.

### تمرین ۵: دریافت ولتاژ پتانسیومتر از سریال

**صورت مسئله:** ولتاژ ورودی به پتانسیومتر را از طریق سریال از کاربر دریافت کن و با آن شدت روشنایی LED را تنظیم کن.

**مدار:** LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم به GND.

```cpp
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
  Serial.println(F("lab9_5: enter the pot voltage (0..5 V) via serial"));
}

void loop() {
  Serial.println(F("Pot voltage (V):"));
  String line = readLine();
  if (line.length() == 0) { Serial.println(F("Timeout.")); return; }

  char *end = nullptr;
  double v = strtod(line.c_str(), &end);
  if (end == line.c_str() || *end != '\0') { Serial.println(F("Invalid number.")); return; }
  if (!(v >= 0.0 && v <= 5.0)) { Serial.println(F("Range 0..5 V.")); return; }

  int raw = (int)(v / 5.0 * 1023.0 + 0.5);  // equivalent ADC value
  int pwm = raw / 4;
  analogWrite(LED, pwm);

  Serial.print(F("V = ")); Serial.print(v, 2);
  Serial.print(F("  ADC~")); Serial.print(raw);
  Serial.print(F("  PWM = ")); Serial.println(pwm);
}
```

**توضیح:** ولتاژ بین ۰ تا ۵ به صورت خط کامل سریال گرفته می‌شود و با `strtod` تجزیه می‌گردد؛ ورودی غیرعددی، دارای کاراکتر اضافه یا خارج از بازه رد می‌شود. معادل ADC آن با `v / 5.0 * 1023.0 + 0.5` محاسبه می‌گردد. سپس PWM از تقسیم بر ۴ به دست می‌آید. در این تمرین پتانسیومتر در شماتیک لازم نیست و مقدار سریال جای ولتاژ پتانسیومتر قرار می‌گیرد.

**نتیجه:** برای ورودی ۲٫۵ ولت، ADC معادل ۵۱۲ و PWM برابر ۱۲۸ می‌شود. برای ۰ ولت خروجی صفر و برای ۵ ولت خروجی ۲۵۵ است. ورودی نامعتبر یا خارج از بازهٔ ۰ تا ۵ ولت بدون تغییر LED رد می‌شود.

### تمرین ۶: ولتاژ لازم برای جریان ۱۰ میلی‌آمپر

**صورت مسئله:** با پتانسیومتر و قانون اهم محاسبه کن چه ولتاژی باید به LED اعمال شود تا جریان آن برابر ۱۰ میلی‌آمپر باشد.

**مدار:** پتانسیومتر به A0؛ LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;
const double TARGET_I = 0.010;   // 10 mA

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
  Serial.println(F("lab9_6: voltage needed for 10 mA through the series resistor"));
}

void loop() {
  Serial.println(F("Series resistance R in ohm (default 220):"));
  String line = readLine();
  double r = line.length() ? line.toFloat() : 220.0;
  if (r <= 0.0 || r > 100000.0) { Serial.println(F("Invalid R.")); return; }

  double vNeeded = TARGET_I * r;       // Ohm's law
  Serial.print(F("For I = 10 mA and R = "));
  Serial.print(r, 0); Serial.print(F(" ohm -> V = "));
  Serial.print(vNeeded, 3); Serial.println(F(" V"));

  int pwm = vNeeded >= 5.0 ? 255 : (int)(vNeeded / 5.0 * 255.0 + 0.5);
  analogWrite(LED, pwm);
  Serial.print(F("PWM set to ")); Serial.println(pwm);

  int raw = analogRead(POT);
  Serial.print(F("Current pot voltage: "));
  Serial.print(raw * 5.0 / 1023.0, 2);
  Serial.println(F(" V (for comparison)"));
  delay(300);
}
```

**توضیح:** جریان هدف ۰٫۰۱۰ آمپر است. مقاومت سری از سریال گرفته می‌شود و در صورت خالی بودن، ۲۲۰ اهم در نظر گرفته می‌شود. ولتاژ لازم از `V = 0.010 × R` محاسبه و به PWM تبدیل می‌شود. ولتاژ فعلی پتانسیومتر نیز برای مقایسه چاپ می‌گردد.

**نتیجه:** برای مقاومت ۲۲۰ اهم، ولتاژ لازم ۲٫۲ ولت و PWM برابر ۱۱۲ است؛ برای ۱۰۰۰ اهم ولتاژ ۱۰ ولت محاسبه می‌شود که از بازهٔ ۵ ولت بیرون است و PWM روی ۲۵۵ محدود می‌شود.

### تمرین ۷: کنترل مستقل دو LED با دو پتانسیومتر

**صورت مسئله:** از پتانسیومتر برای تغییر شدت روشنایی دو LED قرمز و زرد استفاده کن؛ شدت هر LED مستقل از دیگری تغییر کند.

**مدار:** پتانسیومتر قرمز به A0 و پتانسیومتر زرد به A1؛ LED قرمز به پین ۹ و زرد به پین ۱۰ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT_R = A0;
const uint8_t POT_Y = A1;
const uint8_t LED_R = 9;
const uint8_t LED_Y = 10;

void setup() {
  pinMode(LED_R, OUTPUT);
  pinMode(LED_Y, OUTPUT);
  analogWrite(LED_R, 0);
  analogWrite(LED_Y, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_7: two pots, two independent LED intensities"));
}

void loop() {
  int rawR = analogRead(POT_R);          // red potentiometer
  int rawY = analogRead(POT_Y);          // yellow potentiometer

  int pwmR = rawR / 4;
  int pwmY = rawY / 4;

  analogWrite(LED_R, pwmR);              // independent control
  analogWrite(LED_Y, pwmY);

  Serial.print(F("RED pot = ")); Serial.print(rawR);
  Serial.print(F(" -> "));       Serial.print(pwmR);
  Serial.print(F("   YELLOW pot = ")); Serial.print(rawY);
  Serial.print(F(" -> "));       Serial.println(pwmY);
  delay(100);
}
```

**توضیح:** دو مقدار خام جداگانه خوانده می‌شوند و هر کدام با تقسیم بر ۴ به PWM مستقل تبدیل می‌شود. نتیجهٔ هر دو کانال در یک خط چاپ می‌گردد.

**نتیجه:** چرخاندن پتانسیومتر A0 فقط روشنایی قرمز و چرخاندن A1 فقط روشنایی زرد را تغییر می‌دهد. برای هر دو پتانسیومتر در وسط، هر LED با PWM حدود ۱۲۸ روشن است.

### تمرین ۸: اعمال یک ولتاژ به سه LED

**صورت مسئله:** با پتانسیومتر ولتاژ خروجی را کنترل کن و این ولتاژ را به LEDهای مختلف اعمال کن.

**مدار:** پتانسیومتر به A0؛ سه LED به پین‌های ۹، ۱۰ و ۱۱ هر کدام با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LEDS[] = {9, 10, 11};
const uint8_t N = 3;

void setup() {
  for (uint8_t i = 0; i < N; i++) {
    pinMode(LEDS[i], OUTPUT);
    analogWrite(LEDS[i], 0);
  }
  Serial.begin(9600);
  Serial.println(F("lab9_8: one pot voltage applied to three LEDs"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = raw / 4;

  for (uint8_t i = 0; i < N; i++) {
    analogWrite(LEDS[i], pwm);           // all LEDs share one voltage
  }

  Serial.print(F("V = ")); Serial.print(raw * 5.0 / 1023.0, 2);
  Serial.print(F(" V, PWM = ")); Serial.print(pwm);
  Serial.println(F(" -> LEDs 9,10,11"));
  delay(100);
}
```

**توضیح:** یک مقدار خام خوانده می‌شود و پس از تقسیم بر ۴، همان PWM روی هر سه پین نوشته می‌شود. ولتاژ معادل و مقدار PWM چاپ می‌گردد.

**نتیجه:** هر سه LED هم‌زمان و با شدت یکسان تغییر می‌کنند. در وسط مسیر ولتاژ حدود ۲٫۵۰ ولت و PWM حدود ۱۲۸ است و هر سه LED با همان شدت روشن می‌شوند.

### تمرین ۹: ثبت پیوستهٔ ولتاژ پتانسیومتر

**صورت مسئله:** مداری طراحی کن که ولتاژ ورودی به پتانسیومتر را به صورت پیوسته تغییر دهد و تغییرات را در سریال نمایش دهد.

**مدار:** پتانسیومتر ۱۰ کیلواهم به A0.

```cpp
const uint8_t POT = A0;

void setup() {
  Serial.begin(9600);
  Serial.println(F("lab9_9: continuous potentiometer voltage logging"));
}

void loop() {
  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;

  Serial.print(F("ADC = ")); Serial.print(raw);
  Serial.print(F("  V = ")); Serial.print(v, 3);
  Serial.print(F(" V  ("));
  /* simple text plot to see changes */
  int bar = raw / 64;                    // 0..15
  for (int i = 0; i < bar; i++) Serial.print('#');
  Serial.println(F(")"));
  delay(200);                            // 5 samples/s
}
```

**توضیح:** برنامه هر ۲۰۰ میلی‌ثانیه مقدار خام و ولتاژ را با سه رقم اعشار چاپ می‌کند. برای دیدن سریع تغییرات، یک نوار متنی با `raw / 64` ساخته می‌شود که طول آن بین ۰ تا ۱۵ کاراکتر تغییر می‌کند.

**نتیجه:** با چرخاندن پتانسیومتر، خطوط سریال پشت سر هم مقدار ADC و ولتاژ جدید را نشان می‌دهند و طول نوار `#` متناسب با ولتاژ کم و زیاد می‌شود. نرخ به‌روزرسانی پنج نمونه در ثانیه است.

### تمرین ۱۰: محاسبهٔ جریان عبوری از مقاومت

**صورت مسئله:** با پتانسیومتر و قانون اهم، شدت جریان عبوری از یک مقاومت را محاسبه کن و نتیجه را در سریال نمایش بده.

**مدار:** پتانسیومتر به A0.

```cpp
const uint8_t POT = A0;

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
  Serial.begin(9600);
  Serial.println(F("lab9_10: current through a resistor, I = V/R"));
  Serial.println(F("Enter the resistor value in ohm:"));
}

double g_r = 1000.0;   // default value 1k

void loop() {
  if (Serial.available()) {
    String line = readLine();
    double r = line.toFloat();
    if (r > 0.0 && r <= 1000000.0) {
      g_r = r;
      Serial.print(F("R = ")); Serial.print(g_r, 0); Serial.println(F(" ohm"));
    } else {
      Serial.println(F("Invalid R; keeping previous value."));
    }
    Serial.println(F("Enter a new R or just watch the current:"));
  }

  int raw = analogRead(POT);
  double v = raw * 5.0 / 1023.0;
  double iMa = (v / g_r) * 1000.0;      // amps -> milliamps

  Serial.print(F("V_pot = ")); Serial.print(v, 3);
  Serial.print(F(" V,  I = ")); Serial.print(iMa, 3);
  Serial.println(F(" mA"));
  delay(500);
}
```

**توضیح:** مقدار مقاومت به صورت پیش‌فرض ۱۰۰۰ اهم است و کاربر می‌تواند آن را از سریال تغییر دهد. ولتاژ پتانسیومتر خوانده و جریان با `I = V / R` محاسبه می‌شود؛ نتیجه به میلی‌آمپر تبدیل و با سه رقم اعشار چاپ می‌گردد.

**نتیجه:** برای مقاومت ۱۰۰۰ اهم و ولتاژ ۲٫۵ ولت، جریان ۲٫۵۰۰ میلی‌آمپر گزارش می‌شود. با تغییر مقاومت به ۲۲۰ اهم، در همان ولتاژ جریان حدود ۱۱٫۳۶ میلی‌آمپر می‌شود. ورودی مقاومت نامعتبر مقدار قبلی را حفظ می‌کند.

### تمرین ۱۱: نمایش ولتاژ اعمال‌شده به LED

**صورت مسئله:** با پتانسیومتر ولتاژ ورودی را تغییر بده و مقدار ولتاژ اعمال‌شده به LED را در سریال چاپ کن.

**مدار:** پتانسیومتر به A0؛ LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_11: applied LED voltage reported on serial"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = raw / 4;
  analogWrite(LED, pwm);

  double vIn   = raw * 5.0 / 1023.0;    // potentiometer voltage
  double vLed  = pwm * 5.0 / 255.0;     // average voltage applied to LED

  Serial.print(F("V_pot = ")); Serial.print(vIn, 2);
  Serial.print(F(" V  ->  V_LED(avg) = ")); Serial.print(vLed, 2);
  Serial.println(F(" V"));
  delay(200);
}
```

**توضیح:** ولتاژ پتانسیومتر از روی ADC و ولتاژ متوسط LED از روی PWM محاسبه می‌شود: `pwm × 5 / 255`. هر دو مقدار با دو رقم اعشار چاپ می‌شوند.

**نتیجه:** در وسط مسیر، ولتاژ پتانسیومتر حدود ۲٫۵۰ ولت و ولتاژ متوسط LED نیز حدود ۲٫۵۰ ولت گزارش می‌شود؛ در ابتدا و انتها هر دو نزدیک ۰ و ۵ ولت هستند. اختلاف جزئی ناشی از گرد کردن PWM است.

### تمرین ۱۲: کنترل پیوسته با گزارش وضعیت

**صورت مسئله:** سیستمی بساز که شدت روشنایی LED را به طور مداوم از طریق پتانسیومتر کنترل کند و وضعیت را در سریال نمایش دهد.

**مدار:** پتانسیومتر به A0؛ LED قرمز از پین ۹ با مقاومت ۲۲۰ اهم.

```cpp
const uint8_t POT = A0;
const uint8_t LED = 9;

int lastPwm = -1;                 // print only on change

void setup() {
  pinMode(LED, OUTPUT);
  analogWrite(LED, 0);
  Serial.begin(9600);
  Serial.println(F("lab9_12: continuous pot control with status output"));
}

void loop() {
  int raw = analogRead(POT);
  int pwm = raw / 4;
  analogWrite(LED, pwm);

  if (abs(pwm - lastPwm) >= 2) {          // noticeable change
    lastPwm = pwm;
    double v = raw * 5.0 / 1023.0;
    Serial.print(F("pot "));
    Serial.print(raw);
    Serial.print(F("/1023 = "));
    Serial.print(v, 2);
    Serial.print(F(" V -> PWM "));
    Serial.print(pwm);
    Serial.print(F(" ("));
    Serial.print((pwm * 100) / 255);
    Serial.println(F("%)"));
  }
  delay(60);
}
```

**توضیح:** مقدار PWM از تقسیم خام بر ۴ به دست می‌آید و همیشه اعمال می‌شود. برای جلوگیری از پر شدن سریال، فقط وقتی اختلاف PWM با مقدار قبلی حداقل ۲ باشد گزارش چاپ می‌شود. گزارش شامل ADC، ولتاژ، PWM و درصد است.

**نتیجه:** با حرکت آرام پتانسیومتر، LED پیوسته تغییر می‌کند و گزارش‌ها فقط در تغییرهای محسوس چاپ می‌شوند. در وسط مسیر گزارش `pot 512/1023 = 2.50 V -> PWM 128 (50%)` دیده می‌شود.

## ۶. نتایج

| # | تمرین | نتیجهٔ کلیدی |
|---|---|---|
| ۱ | کنترل روشنایی LED با پتانسیومتر | پتانسیومتر مستقیماً روشنایی LED را تغییر می‌دهد |
| ۲ | اعمال ولتاژ پتانسیومتر و نمایش آن | نمایش ولتاژ ۰ تا ۵ ولت و کنترل روشنایی |
| ۳ | محاسبهٔ ولتاژ با قانون اهم | محاسبهٔ V = I×R و نمایش روی LED |
| ۴ | کنترل روشنایی با نگاشت کامل | نگاشت کامل ۰ تا ۱۰۲۳ به ۰ تا ۲۵۵ |
| ۵ | دریافت ولتاژ پتانسیومتر از سریال | تبدیل ولتاژ سریال به ADC معادل و PWM |
| ۶ | ولتاژ لازم برای جریان ۱۰ میلی‌آمپر | محاسبهٔ ولتاژ ۲٫۲ ولت برای ۱۰ میلی‌آمپر با ۲۲۰ اهم |
| ۷ | کنترل مستقل دو LED با دو پتانسیومتر | دو پتانسیومتر و دو LED با کنترل مستقل |
| ۸ | اعمال یک ولتاژ به سه LED | یک پتانسیومتر و سه LED با شدت یکسان |
| ۹ | ثبت پیوستهٔ ولتاژ پتانسیومتر | نمایش پیوستهٔ ADC، ولتاژ و نوار متنی |
| ۱۰ | محاسبهٔ جریان عبوری از مقاومت | محاسبهٔ I = V/R با مقاومت قابل تنظیم |
| ۱۱ | نمایش ولتاژ اعمال‌شده به LED | مقایسهٔ ولتاژ پتانسیومتر و ولتاژ متوسط LED |
| ۱۲ | کنترل پیوسته با گزارش وضعیت | کنترل پیوسته و چاپ فقط هنگام تغییر محسوس |

## ۷. تحلیل

⚠️ در چند تمرین به جای `map(raw, 0, 1023, 0, 255)` از تقسیم بر ۴ استفاده شده است. این دو در بیشتر نقاط یک واحد اختلاف دارند، چون `map` حاصل ضرب و تقسیم صحیح را انجام می‌دهد و تقسیم بر ۴ مستقیماً بیت‌های پایین را حذف می‌کند. مقدار حداکثر در هر دو روش ۲۵۵ است، اما نگاشت دقیق‌تر همان `map` است.

رزولوشن ADC ده بیت و برابر ۱۰۲۴ سطح است؛ بنابراین هر پله حدود ۴٫۸۹ میلی‌ولت است. این رزولوشن برای کنترل روشنایی کافی است، اما برای اندازه‌گیری دقیق ولتاژ باید خطای مرجع و نویز را در نظر گرفت.

در تمرین ۶، جریان ۱۰ میلی‌آمپر و مقاومت ۲۲۰ اهم ولتاژ ۲٫۲ ولت می‌دهد. اگر ولتاژ محاسبه‌شده از ۵ ولت بیشتر شود، PWM روی ۲۵۵ محدود می‌شود و دیگر رابطهٔ خطی برقرار نیست؛ این محدودیت در کد پیش‌بینی شده است.

در Proteus مقدار پتانسیومتر با درصد مشخصی تنظیم می‌شود و مقدار ADC متناظر با آن نمایش داده می‌شود؛ بنابراین نتیجه‌ها با محاسبهٔ نظری مطابقت دارند.

## ۸. نتیجه‌گیری

پتانسیومتر با تقسیم ولتاژ، یک ورودی آنالوگ پیوسته می‌سازد و آردوینو آن را با analogRead به عدد ۰ تا ۱۰۲۳ تبدیل می‌کند. ترکیب این ورودی با قانون اهم و نگاشت به PWM، کنترل روشنایی و محاسبهٔ ولتاژ و جریان را ممکن کرد. همهٔ تمرین‌ها رابطهٔ مستقیم بین موقعیت پتانسیومتر و خروجی گزارش‌شده را نشان دادند.

## ۹. پیشنهادات

- ۱. برای اندازه‌گیری دقیق‌تر، میانگین چند نمونهٔ ADC گرفته شود تا نویز کاهش یابد.
- ۲. به جای تقسیم بر ۴ از `map` استفاده شود تا نگاشت کاملاً خطی و مستند باشد.
- ۳. مقدار مقاومت سری LED با جریان مجاز آن محاسبه و انتخاب شود، نه به صورت تجربی.
- ۴. برای کاربردهای واقعی، محدودهٔ ولتاژ و جریان با ولت‌متر و آمپرمتر بررسی شود.

## ۱۰. منابع

- ۱. جزوهٔ آزمایشگاه سیستم‌های دیجیتال ۱، جلسهٔ نهم: قانون اهم و پتانسیومترها در ارتباط با آردوینو، ۲۳ آذر ۱۴۰۵.
- ۲. Arduino Reference: analogRead, analogWrite, map (arduino.cc).
- ۳. Microchip ATmega328P Datasheet، بخش ADC.
