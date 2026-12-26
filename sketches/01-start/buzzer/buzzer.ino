const int BUZ = 8;
int notes[] = {262, 294, 330, 349, 392};

void setup() {
  for (int i = 0; i < 5; i++) {
    tone(BUZ, notes[i], 200);
    delay(250);
  }
}

void loop() {
  tone(BUZ, 1000, 100);   // beep
  delay(2000);
}
