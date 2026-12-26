const int RELAY = 7;

void setup() {
  digitalWrite(RELAY, HIGH);   // OFF first
  pinMode(RELAY, OUTPUT);
}

void loop() {
  digitalWrite(RELAY, LOW);    // ON
  delay(3000);
  digitalWrite(RELAY, HIGH);   // OFF
  delay(3000);
}
