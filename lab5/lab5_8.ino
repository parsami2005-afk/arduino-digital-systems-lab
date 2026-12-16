int RLP=9;
int YLP=13;
String yellowM="yellow LED is blinking";
String redM="red LED is blinking";

void setup() {
  Serial.begin(9600);
  pinMode(RLP,OUTPUT);
  pinMode(YLP,OUTPUT);

}

void loop() {
  digitalWrite(RLP,HIGH);
  Serial.println(redM);
  delay(1000);
  digitalWrite(RLP,LOW);
  delay(1000);

  digitalWrite(YLP,HIGH);
  Serial.println(yellowM);
  delay(1000);
  digitalWrite(YLP,LOW);
  delay(1000);

}
