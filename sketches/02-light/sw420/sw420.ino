const int VIB = 2;
const int LED = 13;

void setup() {
  pinMode(VIB, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  long pulse = pulseIn(VIB, HIGH, 50000);
  if (pulse > 1000) {
    digitalWrite(LED, HIGH);
    delay(1000);
    digitalWrite(LED, LOW);
  }
}
