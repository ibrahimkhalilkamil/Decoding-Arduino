#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
const byte SOIL = A0, TANK = 4, PUMP = 7;
const int DRY = 620, WET = 300;             // (1)
const byte START = 35, ENOUGH = 60;         // percent
const unsigned long DOSE = 3000, SOAK = 60000;

enum State { WATCH, WATERING, SOAKING, FAULT };
State st = WATCH;
byte doses = 0;
unsigned long since = 0, lastDraw = 0;

int moisture() {                            // (2)
  long s = 0;
  for (byte i = 0; i < 16; i++) s += analogRead(SOIL);
  return constrain(map(s / 16, DRY, WET, 0, 100), 0, 100);
}

void go(State s) {
  st = s;
  since = millis();
  digitalWrite(PUMP, s == WATERING);
}

void setup() {
  pinMode(TANK, INPUT_PULLUP);
  pinMode(PUMP, OUTPUT);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
}
void loop() {
  int m = moisture();
  bool noWater = digitalRead(TANK) == HIGH;           // (3)
  unsigned long t = millis() - since;

  if (noWater && st != FAULT) go(FAULT);
  if (st == WATCH && m < START) { doses = 1; go(WATERING); }
  if (st == WATERING && t > DOSE) go(SOAKING);        // (4)
  if (st == SOAKING && t > SOAK) {
    if (m >= ENOUGH) go(WATCH);
    else if (++doses > 6) go(FAULT);                  // (5)
    else go(WATERING);
  }
  if (st == FAULT && !noWater && doses <= 6 && t > 5000) go(WATCH);

  if (millis() - lastDraw > 500) {
    lastDraw = millis();
    oled.clearDisplay();
    oled.setTextSize(3);
    oled.setCursor(0, 0);
    oled.print(m);
    oled.print(F(" %"));
    oled.setTextSize(2);
    oled.setCursor(0, 40);
    if (st == WATCH)    oled.print(F("OK"));
    if (st == WATERING) oled.print(F("WATERING"));
    if (st == SOAKING)  oled.print(F("SOAKING"));
    if (st == FAULT)    oled.print(noWater ? F("NO WATER") : F("CHECK PIPE"));
    oled.display();
  }
}
