int base = 0;

void setup() {
  Serial.begin(9600);
  delay(20000);                 // heater warm-up
  for (int i = 0; i < 50; i++) {
    base += analogRead(A0) / 50;
    delay(20);
  }
}

void loop() {
  int now = analogRead(A0);
  Serial.print("Change: ");
  Serial.println(now - base);
  delay(500);
}
