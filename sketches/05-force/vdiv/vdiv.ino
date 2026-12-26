const float R1 = 30000.0;
const float R2 = 7500.0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  float vout = analogRead(A0) * 5.0 / 1023;
  float vin = vout * (R1 + R2) / R2;
  Serial.print(vin, 2);
  Serial.println(" V");
  if (vin < 11.0) Serial.println("Battery low");
  delay(1000);
}
