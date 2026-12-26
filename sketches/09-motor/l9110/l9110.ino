void motor(int a, int b, int s) {   // s: -255..255
  if (s >= 0) { analogWrite(a, s); analogWrite(b, 0); }
  else        { analogWrite(a, 0); analogWrite(b, -s); }
}

void setup() {
  pinMode(5, OUTPUT);  pinMode(6, OUTPUT);
  pinMode(9, OUTPUT);  pinMode(10, OUTPUT);
}

void loop() {
  motor(5, 6, 180);  motor(9, 10, 180);   // forward
  delay(2000);
  motor(5, 6, 0);    motor(9, 10, 0);     // stop
  delay(500);
  motor(5, 6, -180); motor(9, 10, -180);  // back
  delay(2000);
}
