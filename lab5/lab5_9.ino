int  RLP = 9;
String test="testing the LED...";
int count=0 ;

void setup() {
  Serial.begin(9600);
  pinMode(RLP,OUTPUT);

}

void loop() {
  if (count==0){
    Serial.println(test);
  }
  
  digitalWrite(RLP,HIGH);
  count++ ;
  Serial.println(count);
  delay(1000);
  digitalWrite(RLP,LOW);
  delay(1000);

}
