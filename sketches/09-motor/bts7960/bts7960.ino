const int R_EN = 7, L_EN = 8, RPWM = 5, LPWM = 6;

void motor(int s) {                 // -255..255
  analogWrite(RPWM, s > 0 ? s : 0);
  analogWrite(LPWM, s < 0 ? -s : 0);
}

void setup() {
  pinMode(R_EN, OUTPUT); pinMode(L_EN, OUTPUT);
  pinMode(RPWM, OUTPUT); pinMode(LPWM, OUTPUT);
  digitalWrite(R_EN, HIGH);
  digitalWrite(L_EN, HIGH);
}

void loop() {
  for (int s = 0; s <= 200; s++) { motor(s); delay(10); }
  for (int s = 200; s >= 0; s--) { motor(s); delay(10); }
  delay(500);
  for (int s = 0; s >= -200; s--) { motor(s); delay(10); }
  motor(0);
  delay(1500);
}
