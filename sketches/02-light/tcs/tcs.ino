#include <Wire.h>
#include <Adafruit_TCS34725.h>

Adafruit_TCS34725 tcs(TCS34725_INTEGRATIONTIME_50MS,
                      TCS34725_GAIN_4X);

void setup() {
  Serial.begin(9600);
  if (!tcs.begin()) Serial.println("Not found");
}

void loop() {
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);

  if (r > g && r > b)      Serial.println("RED");
  else if (g > r && g > b) Serial.println("GREEN");
  else                     Serial.println("BLUE");
  delay(500);
}
