const int ENA = 5, IN1 = 7, IN2 = 8;

void motor(int speed) {        // -255 .. 255
  digitalWrite(IN1, speed > 0);
  digitalWrite(IN2, speed < 0);
  analogWrite(ENA, abs(speed));
}

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
}

void loop() {
  motor(200);   delay(2000);   // forward
  motor(-120);  delay(2000);   // backward
  motor(0);     delay(1000);   // stop
}
