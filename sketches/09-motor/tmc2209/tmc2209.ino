#include <AccelStepper.h>

const int EN = 8;
AccelStepper m(AccelStepper::DRIVER, 3, 2);

void setup() {
  m.setEnablePin(EN);
  m.setPinsInverted(false, false, true);  // EN active LOW
  m.enableOutputs();
  m.setMaxSpeed(3200);       // 1 rev/s at 1/16 step
  m.setAcceleration(3200);
}

void loop() {
  m.move(3200);              // one turn
  m.runToPosition();
  m.disableOutputs();        // cool and silent
  delay(2000);
  m.enableOutputs();
}
