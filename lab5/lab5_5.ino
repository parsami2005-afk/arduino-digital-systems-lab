int RLP=9;
String on="red LED is on ";
String  off="red LED is off";

void setup() {
  Serial.begin(9600);
  pinMode(RLP,OUTPUT);

}

void loop() {
  Serial.println(on);
  digitalWrite(RLP,HIGH);
  delay(1000);

  Serial.println(off);
  digitalWrite(RLP,LOW);
  delay(1000);

}
