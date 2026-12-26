#include <HX711.h>

HX711 scale;
float FACTOR = 420.0;    // calibrate this

void setup() {
  Serial.begin(9600);
  scale.begin(3, 2);     // DT, SCK
  scale.set_scale(FACTOR);
  scale.tare();          // zero
}

void loop() {
  if (scale.wait_ready_timeout(1000)) {
    Serial.print(scale.get_units(10), 1);
    Serial.println(" g");
  } else {
    Serial.println("HX711 not found");
  }
  delay(300);
}
