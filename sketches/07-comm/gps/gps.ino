#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>

SoftwareSerial ss(4, 3);     // RX, TX
TinyGPSPlus gps;

void setup() {
  Serial.begin(115200);
  ss.begin(9600);
}

void loop() {
  while (ss.available()) gps.encode(ss.read());

  if (gps.location.isUpdated()) {
    Serial.print(gps.location.lat(), 6);
    Serial.print(", ");
    Serial.print(gps.location.lng(), 6);
    Serial.print("  sats ");
    Serial.println(gps.satellites.value());
  }
}
