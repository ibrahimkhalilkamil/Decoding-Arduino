#include <Wire.h>
#include <Adafruit_MPU6050.h>

Adafruit_MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  if (!mpu.begin()) {
    Serial.println("Not found");
    while (true) {}
  }
}

void loop() {
  sensors_event_t a, g, t;
  mpu.getEvent(&a, &g, &t);
  float pitch = atan2(-a.acceleration.x,
                      a.acceleration.z) * 57.3;
  Serial.print("Pitch: ");
  Serial.println(pitch);
  delay(100);
}
