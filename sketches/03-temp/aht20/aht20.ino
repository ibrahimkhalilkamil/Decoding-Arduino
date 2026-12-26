#include <Adafruit_AHTX0.h>

Adafruit_AHTX0 aht;

void setup() {
  Serial.begin(9600);
  if (!aht.begin()) {
    Serial.println("AHT20 not found");
    while (true) {}
  }
}

void loop() {
  sensors_event_t h, t;
  aht.getEvent(&h, &t);
  Serial.print(t.temperature);
  Serial.print(" C  ");
  Serial.print(h.relative_humidity);
  Serial.println(" %");
  delay(1000);
}
