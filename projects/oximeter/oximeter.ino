#include <Wire.h>
#include <MAX30100_PulseOximeter.h>
#include <LiquidCrystal_I2C.h>

PulseOximeter pox;                          // (1)
LiquidCrystal_I2C lcd(0x27, 16, 2);

float hist[5];                              // last 5 beats
byte count = 0, slot = 0;
bool finger = false;
unsigned long lastBeat = 0, fingerAt = 0, lastDraw = 0;
byte row = 0;

void onBeat() {                             // (2)
  lastBeat = millis();
  if (!finger) {
    finger = true;
    fingerAt = lastBeat;
    count = slot = 0;
  }
  float b = pox.getHeartRate();
  if (b > 40 && b < 200) {                  // drop noise
    hist[slot] = b;
    slot = (slot + 1) % 5;
    if (count < 5) count++;
  }
}

float average() {                           // (3)
  float s = 0;
  for (byte i = 0; i < count; i++) s += hist[i];
  return count ? s / count : 0;
}

void show(byte y, String t) {               // (4)
  while (t.length() < 16) t += ' ';
  lcd.setCursor(0, y);
  lcd.print(t);
}

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  show(0, "Pulse Oximeter");
  if (!pox.begin()) {                       // (5)
    show(1, "Sensor not found");
    while (true) {}
  }
  Wire.setClock(100000);                    // (6)
  pox.setOnBeatDetectedCallback(onBeat);
}

void loop() {
  pox.update();                             // (7)
  if (finger && millis() - lastBeat > 3000) finger = false;

  if (millis() - lastDraw < 500) return;    // (8)
  lastDraw = millis();
  row = 1 - row;                            // one line each time

  bool ready = finger && millis() - fingerAt > 10000 && count == 5;
  int hr = average() + 0.5, ox = pox.getSpO2();

  if (!finger)     show(row, row ? "" : "Put your finger");
  else if (!ready) show(row, row ? "Hold still" : "Measuring...");
  else if (row == 0) {
    show(0, "HR:   " + String(hr) + " bpm");
    Serial.print(hr); Serial.print(','); Serial.println(ox);
  }
  else show(1, ox ? "SpO2: " + String(ox) + " %" : "SpO2: --");
}
