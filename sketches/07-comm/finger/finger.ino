#include <SoftwareSerial.h>
#include <Adafruit_Fingerprint.h>

SoftwareSerial mySerial(2, 3);     // RX, TX
Adafruit_Fingerprint finger(&mySerial);

void setup() {
  Serial.begin(9600);
  finger.begin(57600);
  if (!finger.verifyPassword())
    Serial.println("Sensor not found");
}

void loop() {
  if (finger.getImage() != FINGERPRINT_OK) return;
  if (finger.image2Tz() != FINGERPRINT_OK) return;
  if (finger.fingerSearch() == FINGERPRINT_OK) {
    Serial.print("ID #");
    Serial.println(finger.fingerID);
  } else {
    Serial.println("Unknown");
  }
  delay(500);
}
