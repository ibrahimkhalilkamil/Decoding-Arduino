#include <Servo.h>

Servo s;

void setup() {
  s.attach(9);
}

void loop() {
  int raw = analogRead(A0);
  int angle = map(raw, 0, 1023, 0, 180);
  s.write(angle);
  delay(15);
}
