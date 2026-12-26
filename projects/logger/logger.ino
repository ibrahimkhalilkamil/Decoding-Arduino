#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <RTClib.h>
#include <DHT.h>

RTC_DS3231 rtc;
DHT dht(2, DHT22);
const byte CS = 10, LED = 7, STOP = 4;
const unsigned long EVERY = 10;             // seconds
uint32_t nextLog = 0;
bool sdOk = false, running = true;

void stamp(File &f) {                       // (1)
  char t[] = "YYYY-MM-DD hh:mm:ss";
  f.print(rtc.now().toString(t));
  f.print(',');
}

bool event(const __FlashStringHelper* msg) {   // (2)
  File f = SD.open(F("EVENTS.CSV"), FILE_WRITE);
  if (!f) return false;
  stamp(f);
  f.println(msg);
  f.close();
  return true;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(STOP, INPUT_PULLUP);
  dht.begin();
  if (!rtc.begin()) {
    Serial.println(F("RTC not found"));
    while (true) { digitalWrite(LED, !digitalRead(LED)); delay(100); }
  }
  bool lost = rtc.lostPower();              // (3)
  if (lost) rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  sdOk = SD.begin(CS);
  if (sdOk) sdOk = event(lost ? F("clock was lost") : F("power on"));
}
void loop() {
  if (running && digitalRead(STOP) == LOW) {          // (4)
    running = false;
    event(F("stopped by user"));
    digitalWrite(LED, LOW);
    Serial.println(F("Safe to remove the card"));
  }
  if (!running) return;

  uint32_t now = rtc.now().unixtime();
  if (now < nextLog) return;
  nextLog = now - now % EVERY + EVERY;                // (5)

  if (!sdOk) sdOk = SD.begin(CS) && event(F("card is back"));
  float t = dht.readTemperature(), h = dht.readHumidity();
  bool sensorOk = !isnan(t) && !isnan(h);

  if (sdOk && !sensorOk) sdOk = event(F("sensor error"));
  if (sdOk && sensorOk) {
    File f = SD.open(F("LOG.CSV"), FILE_WRITE);       // (6)
    if (f) {
      if (f.size() == 0) f.println(F("time,temp,hum"));
      stamp(f);
      f.print(t, 1);
      f.print(',');
      f.println(h, 0);
      f.close();
    } else sdOk = false;
  }
  digitalWrite(LED, !sdOk || !sensorOk);              // (7)
  Serial.println(sdOk ? F("saved") : F("CARD ERROR"));
}
