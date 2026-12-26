const int RELAY = 8, BTN = 3;

void setup() {
  digitalWrite(RELAY, HIGH);        // LOW-trigger relay: off
  pinMode(RELAY, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(BTN) == LOW) {
    digitalWrite(RELAY, LOW);       // open
    delay(3000);                    // 3 seconds only
    digitalWrite(RELAY, HIGH);      // lock
    delay(500);
  }
}
