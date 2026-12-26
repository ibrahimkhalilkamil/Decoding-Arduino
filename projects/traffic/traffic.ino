#include <TM1637Display.h>

TM1637Display disp(3, 4);                   // CLK, DIO
const byte BTN = 2, LED[3] = {8, 9, 10};    // red, yellow, green

struct Step { byte led; byte sec; };        // (1)
const Step plan[3] = {{2, 20}, {1, 3}, {0, 15}};
byte now = 0;
unsigned long endAt;
bool walk = false;

void enter(byte s) {                        // (2)
  now = s;
  for (byte i = 0; i < 3; i++) digitalWrite(LED[i], plan[s].led == i);
  endAt = millis() + plan[s].sec * 1000UL;
}

void setup() {
  for (byte p : LED) pinMode(p, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  disp.setBrightness(4);
  enter(0);
}

void loop() {
  long left = (long)(endAt - millis());     // (3)
  if (left <= 0) {
    enter((now + 1) % 3);
    if (now == 0) walk = false;
    return;
  }
  if (digitalRead(BTN) == LOW) walk = true; // (4)
  if (walk && now == 0 && left > 5000) endAt = millis() + 5000;

  disp.showNumberDec((left + 999) / 1000);
  if (now == 0 && left < 3000)              // (5)
    digitalWrite(LED[2], (left / 250) % 2);
}
