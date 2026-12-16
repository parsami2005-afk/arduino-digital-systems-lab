String onMessage = "Red LED is ON";
String offMessage = "Red LED is OFF";
int redLED = 9;

void setup() {
  Serial.begin(9600);
  pinMode(redLED, OUTPUT);
}

void loop() {
  digitalWrite(redLED, HIGH);
  Serial.println(onMessage);
  delay(1000);

  digitalWrite(redLED, LOW);
  Serial.println(offMessage);
  delay(1000);
}
