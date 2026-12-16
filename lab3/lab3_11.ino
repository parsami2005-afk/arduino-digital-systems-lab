uint8_t led_pin = 9;
uint8_t input_pin = A0;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(input_pin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  if(analogRead(input_pin) > 61){
    digitalWrite(led_pin, 1);
  }
    if(analogRead(input_pin) <= 61){
    digitalWrite(led_pin, 0);
  }
}
