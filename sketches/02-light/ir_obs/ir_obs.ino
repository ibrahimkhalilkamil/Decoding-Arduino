const int IR = 7;
const int LED = 13;

void setup() {
  pinMode(IR, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  bool found = (digitalRead(IR) == LOW);
  digitalWrite(LED, found);
}
