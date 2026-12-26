const int FLAME = 7;
const int BUZ = 8;

void setup() {
  pinMode(FLAME, INPUT);
  pinMode(BUZ, OUTPUT);
}

void loop() {
  if (digitalRead(FLAME) == LOW) {
    tone(BUZ, 2000);
  } else {
    noTone(BUZ);
  }
  delay(50);
}
