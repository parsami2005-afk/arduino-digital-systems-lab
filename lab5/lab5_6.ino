String Project="PROJECT: Lab5";
String author="AUTHOR: LILITH";
String teacher="TEACHER: SOLEYMANI";
void setup() {
  Serial.begin(9600);

}

void loop() {
  Serial.println("====================");
  Serial.println(Project);
  Serial.println(author);
  Serial.println(teacher);
  Serial.println ("====================");
  delay(1000);

}
