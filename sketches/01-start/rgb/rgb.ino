const int R = 9, G = 10, B = 11;

void color(int r, int g, int b) {
  analogWrite(R, r);
  analogWrite(G, g);
  analogWrite(B, b);
}

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
}

void loop() {
  color(255, 0, 0);    delay(700);  // red
  color(0, 255, 0);    delay(700);  // green
  color(0, 0, 255);    delay(700);  // blue
  color(255, 120, 0);  delay(700);  // orange
}
