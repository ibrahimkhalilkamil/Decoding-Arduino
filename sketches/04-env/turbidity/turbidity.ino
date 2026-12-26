void setup() {
  Serial.begin(9600);
}

void loop() {
  long sum = 0;
  for (int i = 0; i < 20; i++) {
    sum += analogRead(A0);
    delay(5);
  }
  float v = (sum / 20.0) * 5.0 / 1023;
  Serial.print(v);
  if (v > 3.8)      Serial.println(" V  clear");
  else if (v > 2.5) Serial.println(" V  cloudy");
  else              Serial.println(" V  dirty");
  delay(1000);
}
