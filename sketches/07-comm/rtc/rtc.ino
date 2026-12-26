#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

void setup() {
  Serial.begin(9600);
  rtc.begin();
  if (rtc.lostPower())
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  DateTime t = rtc.now();
  char buf[20];
  snprintf(buf, sizeof(buf),
           "%04d-%02d-%02d %02d:%02d:%02d",
           t.year(), t.month(), t.day(),
           t.hour(), t.minute(), t.second());
  Serial.println(buf);
  delay(1000);
}
