uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;
int led_blink_times = 5;
void blink(int blink_times){
    for(int i = 0; i < blink_times; i++){
    digitalWrite(led_pin_1, 1);
    delay(500);
    digitalWrite(led_pin_1, 0);
    delay(500);
  }

}
void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
  blink(led_blink_times);
}

void loop() {
  // put your main code here, to run repeatedly:

}
