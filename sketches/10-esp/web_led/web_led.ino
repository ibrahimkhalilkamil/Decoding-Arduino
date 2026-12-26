#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);
const int LED = 2;

void home() {
  server.send(200, "text/html",
    "<h1>ESP32</h1>"
    "<a href='/on'>ON</a> | <a href='/off'>OFF</a>");
}
void turnOn()  { digitalWrite(LED, HIGH); home(); }
void turnOff() { digitalWrite(LED, LOW);  home(); }

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  WiFi.begin("YourWiFi", "YourPassword");
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.println(WiFi.localIP());

  server.on("/", home);
  server.on("/on",  turnOn);
  server.on("/off", turnOff);
  server.begin();
}

void loop() {
  server.handleClient();
}
