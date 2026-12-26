#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm(0x40);

void angle(int ch, int deg) {
  int us = map(deg, 0, 180, 500, 2400);
  pwm.writeMicroseconds(ch, us);
}

void setup() {
  pwm.begin();
  pwm.setPWMFreq(50);               // servo = 50 Hz
  delay(10);
}

void loop() {
  for (int d = 0; d <= 180; d += 2) {
    angle(0, d);
    angle(1, 180 - d);
    delay(15);
  }
  delay(500);
  angle(0, 0);
  angle(1, 180);
  delay(1000);
}
