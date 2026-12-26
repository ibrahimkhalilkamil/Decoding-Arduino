#include <Wire.h>
#include <Adafruit_ADXL345_U.h>

Adafruit_ADXL345_Unified acc(12345);

void setup() {
  Serial.begin(9600);
  if (!acc.begin()) Serial.println("Not found");
  acc.setRange(ADXL345_RANGE_4_G);
}

void loop() {
  sensors_event_t e;
  acc.getEvent(&e);
  Serial.print(e.acceleration.x); Serial.print("  ");
  Serial.print(e.acceleration.y); Serial.print("  ");
  Serial.println(e.acceleration.z);
  delay(200);
}
