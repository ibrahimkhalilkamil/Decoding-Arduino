#include <HX711.h>

HX711 press;                 // HX710B uses same protocol
const float FACTOR = 1.0;    // calibrate
long zero = 0;

void setup() {
  Serial.begin(9600);
  press.begin(3, 2);         // OUT, SCK
  zero = press.read_average(20);
}

void loop() {
  if (press.is_ready()) {
    float p = (press.read() - zero) / FACTOR;
    Serial.println(p);
  }
  delay(50);
}
