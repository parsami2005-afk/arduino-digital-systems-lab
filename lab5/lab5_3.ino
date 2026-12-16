int RLP=9;
String redM="the red LED is blinking";
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(RLP,OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println(redM);
  for(int j=1 ; j<=5 ; j++ ){
    Serial.print("You are on blink#");
    Serial.println(j);
    digitalWrite(RLP,HIGH);
    delay(1000);
    digitalWrite(RLP,LOW);
  }

}
