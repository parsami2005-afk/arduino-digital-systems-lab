String redM="Red LED is blinking#";
int count=0;
int RLP=9;

void setup() {

  Serial.begin(9600);
  pinMode(RLP,OUTPUT);

}

void loop() {
  digitalWrite(RLP,HIGH);
  count++;

  Serial.print(redM);
  Serial.println(count);
  delay(1000);
  digitalWrite(RLP,LOW);
  delay(1000);
  


}
