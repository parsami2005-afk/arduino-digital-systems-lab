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

  unsigned long dur = pulseIn(ECHO, HIGH, 30000UL);  // max 30 ms
  if (dur == 0) return -1.0;                          // no echo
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

  if (d < 0)            showColor(0, 0, 0);        // error / no object
  else if (d < 20.0)    showColor(255, 0, 0);      // near: red
  else if (d < 50.0)    showColor(255, 255, 0);    // mid-range: yellow
  else if (d < 100.0)   showColor(0, 255, 0);      // far: green
  else                  showColor(0, 0, 255);      // very far: blue

  Serial.print(F("distance = "));
  if (d < 0) Serial.println(F("no echo"));
  else { Serial.print(d, 1); Serial.println(F(" cm")); }
  delay(200);
}
