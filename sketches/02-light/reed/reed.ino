const int DOOR = 2;
const int BUZ = 8;

void setup() {
  pinMode(DOOR, INPUT_PULLUP);
  pinMode(BUZ, OUTPUT);
}

void loop() {
  if (digitalRead(DOOR) == HIGH) {   // magnet away
    tone(BUZ, 1500);
  } else {
    noTone(BUZ);
  }
}
