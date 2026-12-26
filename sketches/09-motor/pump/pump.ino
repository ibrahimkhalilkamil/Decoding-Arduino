const int PUMP = 9, SOIL = A0;
const int DRY = 600;                // calibrate this

void setup() {
  pinMode(PUMP, OUTPUT);
}

void loop() {
  if (analogRead(SOIL) > DRY) {
    for (int s = 80; s <= 255; s += 5) {   // soft start
      analogWrite(PUMP, s);
      delay(10);
    }
    delay(3000);                    // water for 3 s
    analogWrite(PUMP, 0);
  }
  delay(5000);
}
