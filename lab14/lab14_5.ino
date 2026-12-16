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

/* remove spaces, ZWNJ and control characters from the string */
String normalizeName(const String &in) {
  String out;
  const char zwnj[] = "\xE2\x80\x8C";     // U+200C ZWNJ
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

  /* "Ali" with Arabic yeh (U+064A) vs Persian yeh (U+06CC) */
  bool isAli = (n == "\xD8\xB9\xD9\x84\xD9\x8A") ||
               (n == "\xD8\xB9\xD9\x84\xDB\x8C");

  if (isAli) {
    Serial.println(F("سلام علي"));        // special reply for name "Ali" (Arabic yeh)
  } else {
    Serial.println(F("نام شما ثبت شد"));
  }
}
