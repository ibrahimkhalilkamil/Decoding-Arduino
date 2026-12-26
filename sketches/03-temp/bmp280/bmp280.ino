#include <Wire.h>
#include <Adafruit_BMP280.h>

Adafruit_BMP280 bmp;

void setup() {
  Serial.begin(9600);
  if (!bmp.begin(0x76)) Serial.println("Not found");
}

void loop() {
  Serial.print(bmp.readTemperature());
  Serial.print(" C  ");
  Serial.print(bmp.readPressure() / 100);
  Serial.print(" hPa  ");
  Serial.print(bmp.readAltitude(1013.25));
  Serial.println(" m");
  delay(1000);
}
