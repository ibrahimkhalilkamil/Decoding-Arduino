const float BETA = 3950;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(A0);
  float r = 10000.0 * (1023.0 / raw - 1);
  float k = 1 / (log(r / 10000.0) / BETA + 1 / 298.15);
  Serial.print(k - 273.15);
  Serial.println(" C");
  delay(1000);
}
