const int LED = 9;   // PWM pin (~)

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  for (int v = 0; v <= 255; v += 5) {
    analogWrite(LED, v);
    delay(20);
  }
  for (int v = 255; v >= 0; v -= 5) {
    analogWrite(LED, v);
    delay(20);
  }
}
