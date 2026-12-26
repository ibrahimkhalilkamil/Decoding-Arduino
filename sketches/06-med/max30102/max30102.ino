#include <Wire.h>
#include <MAX30105.h>
#include <heartRate.h>

MAX30105 sensor;
long lastBeat = 0;

void setup() {
  Serial.begin(115200);
  if (!sensor.begin(Wire, I2C_SPEED_FAST)) {
    Serial.println("Not found");
    while (true) {}
  }
  sensor.setup();
}

void loop() {
  long ir = sensor.getIR();
  if (ir < 50000) return;          // no finger
  if (checkForBeat(ir)) {
    float bpm = 60000.0 / (millis() - lastBeat);
    lastBeat = millis();
    if (bpm > 30 && bpm < 220) Serial.println(bpm);
  }
}
