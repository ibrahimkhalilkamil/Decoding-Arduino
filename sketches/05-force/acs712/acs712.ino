const float SENS = 0.185;   // V/A for 5A type
float zero = 2.5;

float volts() {
  long s = 0;
  for (int i = 0; i < 200; i++) s += analogRead(A0);
  return (s / 200.0) * 5.0 / 1023;
}

void setup() {
  Serial.begin(9600);
  zero = volts();           // no load at start
  if (zero < 2.3 || zero > 2.7) {
    Serial.println("Load is ON or wiring is wrong");
  }
}

void loop() {
  float amps = (volts() - zero) / SENS;
  Serial.print(amps, 2);
  Serial.println(" A");
  delay(500);
}
