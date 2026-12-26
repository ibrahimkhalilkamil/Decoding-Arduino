#include <SPI.h>
#include <SD.h>

void setup() {
  Serial.begin(9600);
  if (!SD.begin(10)) {
    Serial.println("Card error");
    while (true) {}
  }
}

void loop() {
  File f = SD.open("log.csv", FILE_WRITE);
  if (f) {
    f.print(millis() / 1000);
    f.print(",");
    f.println(analogRead(A0));
    f.close();
    Serial.println("Saved");
  }
  delay(5000);
}
