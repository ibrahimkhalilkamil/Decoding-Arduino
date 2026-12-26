#include <Wire.h>
#include <BH1750.h>

BH1750 meter;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  meter.begin();
}

void loop() {
  float lux = meter.readLightLevel();
  Serial.print(lux);
  Serial.println(" lx");
  delay(500);
}
