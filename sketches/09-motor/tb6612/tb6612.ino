const int PWMA = 9, AIN1 = 7, AIN2 = 8, STBY = 6;

void motor(int s) {                 // -255..255
  digitalWrite(AIN1, s > 0);
  digitalWrite(AIN2, s < 0);
  analogWrite(PWMA, abs(s));
}

void setup() {
  pinMode(PWMA, OUTPUT); pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT); pinMode(STBY, OUTPUT);
  digitalWrite(STBY, HIGH);         // wake up
}

void loop() {
  for (int s = 0; s <= 255; s += 5) { motor(s); delay(30); }
  motor(0);
  delay(1000);
  motor(-150);
  delay(2000);
  motor(0);
  delay(1000);
}
