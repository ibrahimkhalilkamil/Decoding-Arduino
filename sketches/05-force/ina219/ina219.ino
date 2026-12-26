#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina;

void setup() {
  Serial.begin(9600);
  if (!ina.begin()) Serial.println("Not found");
}

void loop() {
  float v = ina.getBusVoltage_V();
  float ma = ina.getCurrent_mA();
  Serial.print(v);        Serial.print(" V  ");
  Serial.print(ma);       Serial.print(" mA  ");
  Serial.print(v * ma);   Serial.println(" mW");
  delay(500);
}
