const uint8_t R = 3, G = 5, B = 6;

/* each row: {R, G, B} */
const uint8_t COLORS[][3] = {
  {255,   0,   0},   // red
  {  0, 255,   0},   // green
  {  0,   0, 255},   // blue
  {255, 255,   0},   // yellow
  {  0, 255, 255},   // turquoise
  {255,   0, 255},   // purple
  {255, 255, 255},   // white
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
    delay(2000);                         // every 2 s
  }
}
