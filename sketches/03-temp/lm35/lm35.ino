void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(A0);
  float volts = raw * 5.0 / 1023;
  float temp = volts * 100;      // 10 mV per C
  Serial.print(temp);
  Serial.println(" C");
  delay(1000);
}
