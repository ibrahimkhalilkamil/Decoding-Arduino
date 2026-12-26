#include <Servo.h>

Servo neck;
const byte TRIG = 11, ECHO = 12;

int distance() {                            // (1)
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 12000);   // up to 2 m
  return t ? t / 58 : 0;
}

void look(int a) {                          // (2)
  neck.write(a);
  delay(30);
  Serial.print(a);
  Serial.print(',');
  Serial.println(distance());
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  neck.attach(9);
}

void loop() {                               // (3)
  for (int a = 15; a < 165; a += 2) look(a);
  for (int a = 165; a > 15; a -= 2) look(a);
}
