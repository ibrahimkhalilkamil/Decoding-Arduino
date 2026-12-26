const int MIC = 2;
const int LED = 13;
bool on = false;

void setup() {
  pinMode(MIC, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  if (digitalRead(MIC) == HIGH) {
    on = !on;
    digitalWrite(LED, on);
    delay(300);          // ignore the echo
  }
}
