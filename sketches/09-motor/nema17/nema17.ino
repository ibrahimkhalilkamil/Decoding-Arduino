#include <AccelStepper.h>

AccelStepper m(AccelStepper::DRIVER, 3, 2);  // STEP, DIR

void setup() {
  m.setMaxSpeed(800);        // steps per second
  m.setAcceleration(400);
}

void loop() {
  m.moveTo(200);             // one full turn
  m.runToPosition();
  delay(500);
  m.moveTo(0);               // and back
  m.runToPosition();
  delay(500);
}
