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
