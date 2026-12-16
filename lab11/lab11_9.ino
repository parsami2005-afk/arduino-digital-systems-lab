#include <Servo.h>

Servo myservo;
const uint8_t POT = A0;
const uint8_t SERVO_PIN = 12;

void setup() {
  myservo.attach(SERVO_PIN);
  myservo.write(90);
  Serial.begin(9600);
  Serial.println(F("lab11_9: pot -> servo angle 0..180"));
}

void loop() {
  int raw = analogRead(POT);
  int angle = map(raw, 0, 1023, 0, 180);
  myservo.write(angle);

  Serial.print(F("pot=")); Serial.print(raw);
  Serial.print(F("  angle=")); Serial.print(angle);
  Serial.println(F(" deg"));
  delay(50);
}
