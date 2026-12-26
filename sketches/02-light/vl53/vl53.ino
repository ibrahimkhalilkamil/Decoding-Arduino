#include <Wire.h>
#include <VL53L0X.h>

VL53L0X sensor;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  sensor.setTimeout(500);
  if (!sensor.init()) Serial.println("Not found");
}

void loop() {
  int mm = sensor.readRangeSingleMillimeters();
  if (sensor.timeoutOccurred()) {
    Serial.println("Timeout");
  } else {
    Serial.print(mm);
    Serial.println(" mm");
  }
  delay(100);
}
