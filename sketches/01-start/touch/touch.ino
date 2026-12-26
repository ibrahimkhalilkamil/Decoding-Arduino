const int TOUCH = 2;
const int LED = 13;
bool on = false, last = false;

void setup() {
  pinMode(TOUCH, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  bool now = digitalRead(TOUCH);
  if (now && !last) {       // new touch
    on = !on;
    digitalWrite(LED, on);
  }
  last = now;
  delay(20);
}
