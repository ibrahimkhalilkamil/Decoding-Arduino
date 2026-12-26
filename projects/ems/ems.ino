#include <Wire.h>
#include "MAX30105.h"
#include "spo2_algorithm.h"

const byte STIM = 3, EMG = A0;
const byte MAX_LEVEL = 40;                 // (1)
const unsigned int MAX_TIME = 3600;
const unsigned int ON_MS = 1500, OFF_MS = 100;

MAX30105 ppg;
uint32_t ir[100], red[100];
byte n = 0;
bool sensorOk = false, finger = false, running = false, pulseOn = false;
int level = 5, now = 5, hr = 0, spo2 = 0, base = 0;
unsigned long endAt = 0, phaseAt = 0, slowAt = 0, fastAt = 0;
float env = 0;
volatile byte quiet = 0;

void cutPulse() {
  TCCR3A = _BV(WGM31);                     // disconnect D3
  PORTE &= ~_BV(PE5);                      // D3 LOW
}

void setPulse(int lvl) {                   // (2)
  unsigned int us = 150 + (lvl - 5) * 30;
  OCR3C = us * 2 - 1;                      // 0.5 us per tick
  TCCR3A = _BV(COM3C1) | _BV(WGM31);
}

ISR(TIMER3_OVF_vect) {                     // (3)
  if (quiet < 60) quiet++;
  else cutPulse();
}

void hmi(const char* obj, long v) {
  Serial1.print(obj);
  Serial1.print(F(".val="));
  Serial1.print(v);
  Serial1.write("\xFF\xFF\xFF", 3);
}

void state(const __FlashStringHelper* s) {
  Serial1.print(F("monitor.tState.txt=\""));
  Serial1.print(s);
  Serial1.write("\"\xFF\xFF\xFF", 4);
}

void stopNow() {
  cutPulse();
  running = pulseOn = false;
  state(F("STOPPED"));
}
void startNow(int lvl, unsigned int sec) {  // (4)
  if (sec < 1 || sec > MAX_TIME || lvl < 5) return;
  level = min(lvl, (int)MAX_LEVEL);
  now = 5;
  base = hr;
  endAt = millis() + sec * 1000UL;
  phaseAt = millis();
  running = pulseOn = true;
  setPulse(now);
  state(F("RUNNING"));
}

void readScreen() {                         // (5)
  static byte buf[6], k = 0;
  static unsigned long last = 0;
  if (k && millis() - last > 100) k = 0;
  while (Serial1.available()) {
    byte c = Serial1.read();
    last = millis();
    if (k == 0 && c != 0x7E) continue;
    buf[k++] = c;
    if (k == 2 && c != 1) {                 // anything but START
      stopNow();
      k = 0;
    }
    if (k == 6) {
      if (c == 0x7F) startNow(buf[2], buf[3] | (unsigned int)buf[4] << 8);
      else stopNow();
      k = 0;
    }
  }
}

void stimulate() {                          // (6)
  if (!running) return;
  unsigned long t = millis();
  if ((long)(t - endAt) >= 0) { stopNow(); return; }
  if (pulseOn && t - phaseAt >= ON_MS) {
    cutPulse();
    pulseOn = false;
    phaseAt = t;
  } else if (!pulseOn && t - phaseAt >= OFF_MS) {
    now = min(now + 5, level);
    setPulse(now);
    pulseOn = true;
    phaseAt = t;
  }
}
void readFinger() {                         // (7)
  if (!sensorOk) return;
  ppg.check();
  while (ppg.available()) {
    uint32_t r = ppg.getFIFORed(), i = ppg.getFIFOIR();
    ppg.nextSample();
    finger = i > 50000;
    if (!finger) { n = 0; hr = spo2 = 0; continue; }
    red[n] = r;
    ir[n] = i;
    if (++n < 100) continue;
    int32_t s, h;
    int8_t okS, okH;
    maxim_heart_rate_and_oxygen_saturation(ir, 100, red, &s, &okS, &h, &okH);
    if (okH && h > 40 && h < 180) hr = hr ? (hr * 3 + h) / 4 : h;
    if (okS && s > 80 && s <= 100) spo2 = s;
    memmove(red, red + 25, 75 * sizeof(red[0]));
    memmove(ir, ir + 25, 75 * sizeof(ir[0]));
    n = 75;
  }
}

void setup() {
  cutPulse();
  DDRE |= _BV(PE5);
  TCCR3B = _BV(WGM33) | _BV(WGM32) | _BV(CS31);
  ICR3 = 24999;                             // 80 Hz
  TIMSK3 = _BV(TOIE3);
  Serial1.begin(9600);
  Serial1.write("\xFF\xFF\xFF" "bkcmd=0\xFF\xFF\xFF", 13);
  Wire.setWireTimeout(5000, true);
  sensorOk = ppg.begin(Wire, I2C_SPEED_STANDARD);
  if (sensorOk) ppg.setup(60, 4, 2, 100, 411, 4096);
}
void loop() {
  if (quiet >= 60 && running) stopNow();
  quiet = 0;
  readScreen();
  stimulate();
  readFinger();
  unsigned long t = millis();
  if (t - fastAt >= 100) {                  // (8)
    fastAt = t;
    if (!running) env += 0.3 * (analogRead(EMG) - env);
    Serial1.print(F("add s0.id,0,"));
    Serial1.print((int)(env / 4));
    Serial1.write("\xFF\xFF\xFF", 3);
  }
  if (t - slowAt >= 1000) {
    slowAt = t;
    hmi("monitor.nHr", hr);
    hmi("monitor.nSpo2", spo2);
    hmi("monitor.nBase", base);
    hmi("monitor.nChg", hr && base ? hr - base : 0);
    hmi("monitor.nLeft", running ? (endAt - t) / 1000 : 0);
  }
}
