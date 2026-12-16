int RLP = 9;
int YLP = 10;
int Delay = 1000;
int j = 1;
int i = 1;
String redM = "the red LED is blinking";
String yellowM = "The yellow LED is blinking";
void setup() {
Serial.begin(9600);
pinMode(RLP,OUTPUT);
pinMode(YLP,OUTPUT);

}

void loop() {
digitalWrite(RLP,HIGH);
delay(Delay);
Serial.print(redM);
Serial.println(j);
digitalWrite(RLP,LOW);
delay(Delay);
j=j+1;

digitalWrite(YLP,HIGH);
delay(Delay);
Serial.print(yellowM);
Serial.println(i);
digitalWrite(YLP,LOW);
delay(Delay);
i=i+1;


}



