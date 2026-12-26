#include <Servo.h>

Servo s;

void setup() {
  s.attach(9);
}

void loop() {
  s.write(180);        // full speed, one way
  delay(2000);
  s.write(90);         // stop
  delay(1000);
  s.write(0);          // full speed, other way
  delay(2000);
  s.write(100);        // slow
  delay(2000);
}
