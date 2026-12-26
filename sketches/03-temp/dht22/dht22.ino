#include <DHT.h>

DHT dht(2, DHT22);

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) {
    float feels = dht.computeHeatIndex(t, h, false);
    Serial.print(t);     Serial.print(" C  ");
    Serial.print(h);     Serial.print(" %  feels ");
    Serial.println(feels);
  }
  delay(2000);
}
