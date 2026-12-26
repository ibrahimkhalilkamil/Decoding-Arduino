#include <max6675.h>

const int SO = 4, CS = 5, SCK_PIN = 6;
MAX6675 tc(SCK_PIN, CS, SO);

void setup() {
  Serial.begin(9600);
  delay(500);
}

void loop() {
  float t = tc.readCelsius();
  if (isnan(t)) Serial.println("Probe open");
  else {
    Serial.print(t);
    Serial.println(" C");
  }
  delay(1000);
}
