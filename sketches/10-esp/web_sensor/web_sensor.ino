#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);

void page() {
  int raw = analogRead(34);
  int pct = map(raw, 0, 4095, 0, 100);
  String h = "<meta http-equiv='refresh' content='2'>";
  h += "<h1>Sensor: " + String(pct) + "%</h1>";
  server.send(200, "text/html", h);
}

void setup() {
  Serial.begin(115200);
  WiFi.softAP("ESP32-Sensor", "12345678");
  Serial.println(WiFi.softAPIP());
  server.on("/", page);
  server.begin();
}

void loop() {
  server.handleClient();
}
