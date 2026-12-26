#include <Servo.h>

Servo esc;

void setup() {
  esc.attach(9, 1000, 2000);
  esc.writeMicroseconds(1000);      // arm: zero throttle
  delay(3000);                      // wait for the beeps
}

void loop() {
  int v = analogRead(A0);           // potentiometer
  int us = map(v, 0, 1023, 1000, 1600);
  esc.writeMicroseconds(us);
  delay(20);
}
