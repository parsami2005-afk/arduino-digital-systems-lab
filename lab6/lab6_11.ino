void setup() {
  Serial.begin(9600);
  Serial.println(F("lab6_11: message echo"));
  Serial.println(F("Type a message and press Enter:"));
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
  String msg = readLine();
  if (msg.length() == 0) {
    Serial.println(F("No message received (timeout)."));
    return;
  }
  Serial.println(F("----- your message -----"));
  Serial.println(msg);                  // print user's message
  Serial.println(F("------------------------"));
  Serial.println(F("Send another message."));
}
