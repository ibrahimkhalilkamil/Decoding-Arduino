const int EN = 9, IN1 = 7, IN2 = 8;

void setup() {
  pinMode(EN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
}

void loop() {
  int v = analogRead(A0);           // potentiometer
  int s = map(v, 0, 1023, -255, 255);
  if (abs(s) < 25) s = 0;           // dead zone
  digitalWrite(IN1, s > 0);
  digitalWrite(IN2, s < 0);
  analogWrite(EN, abs(s));
  delay(20);
}
