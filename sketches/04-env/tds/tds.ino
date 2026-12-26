void setup() {
  Serial.begin(9600);
}

void loop() {
  long sum = 0;
  for (int i = 0; i < 30; i++) {
    sum += analogRead(A0);
    delay(10);
  }
  float v = (sum / 30.0) * 5.0 / 1023;
  float ppm = (133.42 * v * v * v
             - 255.86 * v * v
             + 857.39 * v) * 0.5;
  Serial.print(ppm, 0);
  Serial.println(" ppm");
  delay(1000);
}
