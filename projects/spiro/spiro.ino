#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <EEPROM.h>

const byte DOUT = 2, SCK_ = 3;
const float PA = 1 / 800.0;                // counts to Pa, typical
const float K = 0.19;                      // (1)
const float START_PA = 25;
const unsigned int TEST_MS = 3000;

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
long zero = 0;
int8_t dir = 0;

long readRaw() {                           // (2)
  unsigned long t = millis();
  while (digitalRead(DOUT)) if (millis() - t > 300) return 0x7FFFFFFF;
  unsigned long v = 0;
  noInterrupts();
  for (byte i = 0; i < 27; i++) {          // 27 pulses = 40 readings/s
    digitalWrite(SCK_, HIGH);
    if (i < 24) v = v << 1 | digitalRead(DOUT);
    digitalWrite(SCK_, LOW);
  }
  interrupts();
  if (v & 0x800000) v |= 0xFF000000;
  return (long)v;
}

void show(const __FlashStringHelper* a, const String& b) {
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0, 8);
  oled.print(a);
  oled.setCursor(0, 38);
  oled.print(b);
  oled.display();
}

void findZero() {                          // (3)
  show(F("ZERO"), F("wait"));
  long lo, hi;
  do {
    float s = 0;
    lo = 0x7FFFFFFF;
    hi = -lo;
    for (byte i = 0; i < 40; i++) {
      long r = readRaw();
      s += r / 40.0;
      lo = min(lo, r);
      hi = max(hi, r);
    }
    zero = s;
  } while (hi - lo > 12000);               // someone is blowing
}

float pressure() {
  long r = readRaw();
  if (r == 0x7FFFFFFF) {
    show(F("SENSOR"), F("ERROR"));
    while (readRaw() == 0x7FFFFFFF) {}
    asm volatile("jmp 0");                 // start again
  }
  return (r - zero) * PA * dir;
}

void learnSide() {                         // (4)
  byte saved = EEPROM.read(0);             // 1 or 2, new board = 255
  if (saved == 1 || saved == 2) {
    dir = saved == 1 ? 1 : -1;
    return;
  }
  dir = 1;
  show(F("Blow"), F("gently"));
  float p;
  do p = pressure(); while (fabs(p) < 60);
  dir = p > 0 ? 1 : -1;
  EEPROM.update(0, dir == 1 ? 1 : 2);
  delay(1500);
}
void setup() {
  pinMode(DOUT, INPUT);
  pinMode(SCK_, OUTPUT);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.setTextColor(SSD1306_WHITE);
  show(F("SPIROMETER"), "");
  delay(1200);
  findZero();
  learnSide();
}

void loop() {
  findZero();
  show(F("READY"), F("blow hard"));
  float p = 0;
  for (byte n = 0; n < 2;) {               // (5)
    p = pressure();
    if (p > START_PA) n++;
    else n = 0;
  }

  float vol = 0, fev1 = 0, pef = 0, last = K * sqrt(p);
  unsigned long t0 = millis(), tp = t0, td = t0;
  while (millis() - t0 < TEST_MS) {        // (6)
    p = pressure();
    unsigned long t = millis();
    float q = p > 4 ? K * sqrt(p) : 0;     // L/s
    vol += (q + last) / 2 * (t - tp) / 1000.0;
    last = q;
    tp = t;
    if (q > pef) pef = q;
    if (t - t0 <= 1000) fev1 = vol;
    if (t - td > 400) {                    // screen is slow
      td = t;
      show(F("BLOW"), String(vol, 2) + " L");
    }
  }

  oled.clearDisplay();                     // (7)
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print(F("VOL   "));
  oled.print(vol, 2);
  oled.print(F(" L\n\nFEV1  "));
  oled.print(fev1, 2);
  oled.print(F(" L\n\nPEF   "));
  oled.print(pef, 1);
  oled.print(F(" L/s\n\nFEV1/VOL "));
  if (vol > 0.3) oled.print(100 * fev1 / vol, 0);
  else oled.print(F("--"));
  oled.print(F(" %"));
  oled.display();
  delay(20000);
}
