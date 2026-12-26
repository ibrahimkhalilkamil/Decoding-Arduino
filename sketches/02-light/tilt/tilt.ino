const int TILT = 2;
const int LED = 13;

void setup() {
  pinMode(TILT, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
}

void loop() {
  bool upright = digitalRead(TILT) == LOW;
  digitalWrite(LED, !upright);   // tilted -> ON
  delay(50);
}
