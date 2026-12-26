#include <TM1637Display.h>

TM1637Display disp(2, 3);    // CLK, DIO

void setup() {
  disp.setBrightness(5);     // 0..7
}

void loop() {
  int s = millis() / 1000;
  int clock = (s / 60) * 100 + s % 60;
  disp.showNumberDecEx(clock, 0b01000000, true);
  delay(200);
}
