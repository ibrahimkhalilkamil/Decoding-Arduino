#include <Wire.h>
#include <Adafruit_MLX90614.h>

Adafruit_MLX90614 mlx;

void setup() {
  Serial.begin(9600);
  if (!mlx.begin()) Serial.println("Not found");
}

void loop() {
  Serial.print("Object ");
  Serial.print(mlx.readObjectTempC());
  Serial.print("  Room ");
  Serial.println(mlx.readAmbientTempC());
  delay(500);
}
