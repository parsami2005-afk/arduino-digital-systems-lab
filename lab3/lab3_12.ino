uint8_t led_pin_1 = 9;
uint8_t led_pin_2 = 10;

void setup() {
  // put your setup code here, to run once:

  pinMode(9, OUTPUT);
  pinMode(10, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 1);
  delay(1000);
  digitalWrite(led_pin_1, 0);
  delay(1000);
  digitalWrite(led_pin_1, 1);
  digitalWrite(led_pin_2, 0);
  delay(1000);
  digitalWrite(led_pin_1, 0);
  delay(1000);
}
