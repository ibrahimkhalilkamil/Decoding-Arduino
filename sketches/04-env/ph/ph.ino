float V7 = 2.50;     // volts in pH 7 buffer
float V4 = 3.04;     // volts in pH 4 buffer

void setup() {
  Serial.begin(9600);
}

void loop() {
  long sum = 0;
  for (int i = 0; i < 40; i++) {
    sum += analogRead(A0);
    delay(10);
  }
  float v = (sum / 40.0) * 5.0 / 1023;
  float slope = (7.0 - 4.0) / (V7 - V4);
  float ph = 7.0 + (v - V7) * slope;
  Serial.print("pH ");
  Serial.println(ph, 2);
  delay(1000);
}
