#include <Stepper.h>

const int STEPS = 2048;          // one turn
Stepper m(STEPS, 8, 10, 9, 11);  // note the order

void setup() {
  m.setSpeed(10);                // RPM
}

void loop() {
  m.step(STEPS);                 // full turn
  delay(500);
  m.step(-STEPS / 2);            // half turn back
  delay(500);
}
