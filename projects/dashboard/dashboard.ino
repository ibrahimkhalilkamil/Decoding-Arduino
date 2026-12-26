#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

const char* SSID = "Lab-Monitor";           // (1)
const char* PASS = "change-me-123";
const byte RELAY = 26;
const byte RELAY_ON = HIGH;
const unsigned long EVERY = 2000;
WebServer server(80);
DHT dht(4, DHT22);
float temp = NAN, hum = NAN;
bool on = false;
unsigned long lastRead = 0;

const char PAGE[] = R"HTML(<!doctype html><meta name=viewport content="width=device-width">
<style>body{font-family:sans-serif;text-align:center;background:#111;color:#eee}
b{font-size:56px;color:#D9AE57}button{font-size:22px;padding:14px 40px}</style>
<h2>Lab Monitor</h2><p>Temperature<br><b id=t>--</b></p><p>Humidity<br><b id=h>--</b></p>
<button onclick="fetch('/toggle',{method:'POST'}).then(load)" id=r>...</button>
<script>
function load(){fetch('/data').then(r=>r.json()).then(d=>{
 t.textContent=d.ok?d.t+' C':'ERROR';h.textContent=d.ok?d.h+' %':'ERROR';
 r.textContent=d.on?'TURN OFF':'TURN ON'}).catch(()=>{t.textContent='OFFLINE'})}
setInterval(load,2000);load()</script>)HTML";   // (2)
void sendData() {                           // (3)
  bool ok = !isnan(temp) && !isnan(hum);
  String j = "{\"ok\":" + String(ok ? "true" : "false");
  if (ok) j += ",\"t\":" + String(temp, 1) + ",\"h\":" + String(hum, 0);
  j += ",\"on\":" + String(on ? "true" : "false") + "}";
  server.send(200, "application/json", j);
}

void toggle() {                             // (4)
  on = !on;
  digitalWrite(RELAY, on ? RELAY_ON : !RELAY_ON);
  server.send(204);
}

void setup() {
  digitalWrite(RELAY, !RELAY_ON);
  pinMode(RELAY, OUTPUT);
  Serial.begin(115200);
  dht.begin();
  WiFi.softAP(SSID, PASS);
  Serial.println(WiFi.softAPIP());          // 192.168.4.1
  server.on("/", []() { server.send(200, "text/html", PAGE); });
  server.on("/data", sendData);
  server.on("/toggle", HTTP_POST, toggle);
  server.begin();
}

void loop() {
  server.handleClient();                    // (5)
  if (millis() - lastRead > EVERY) {
    lastRead = millis();
    temp = dht.readTemperature();
    hum = dht.readHumidity();
  }
}
