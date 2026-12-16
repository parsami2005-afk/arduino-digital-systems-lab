uint8_t led_pin_1 = 9;
uint8_t input_pin = A0;
void setup() {
  // put your setup code here, to run once:
  pinMode(input_pin, INPUT);
  pinMode(9, OUTPUT);
  digitalWrite(led_pin_1, 1);
  delay(2000);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(digitalRead(input_pin) == 0){
    digitalWrite(led_pin_1, 0);
  }
}
