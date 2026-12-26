RTC_DATA_ATTR int boots = 0;   // survives sleep

void setup() {
  Serial.begin(115200);
  boots++;
  Serial.print("Boot #");
  Serial.println(boots);
  Serial.println(analogRead(34));
  Serial.flush();

  esp_sleep_enable_timer_wakeup(60ULL * 1000000ULL);
  esp_deep_sleep_start();
}

void loop() {}                 // never runs
