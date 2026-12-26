#include <WiFiS3.h>
#include <FspTimer.h>
#include <SoftwareSerial.h>

const byte BUZ = 7, LOP = 10, LON = 11;
const float FS = 250;
char ssid[] = "ECG", pass[] = "12345678";  // (1)

FspTimer timer;
WiFiServer server(80);
SoftwareSerial prn(5, 4);                  // RX, TX

volatile int raw[512];
volatile unsigned int head = 0;
unsigned int tail = 0;
byte wave[1250];                           // last 10 s
unsigned long wn = 0;
int hr = 0, hrMin = 0, hrMax = 0;
bool leadOff = true;
unsigned long lastBeat = 0;

void tick(timer_callback_args_t*) {        // (2)
  bool off = digitalRead(LOP) || digitalRead(LON);
  raw[head & 511] = off ? -1 : analogRead(A0);
  head = head + 1;
}

struct Biquad {                            // (3)
  float b0, b1, b2, a1, a2, z1, z2;
  void make(char type, float f, float q) {
    float w = 2 * PI * f / FS, c = cos(w), al = sin(w) / (2 * q);
    if (type == 'H') { b0 = (1 + c) / 2; b1 = -(1 + c); b2 = b0; }
    if (type == 'L') { b0 = (1 - c) / 2; b1 = 1 - c; b2 = b0; }
    if (type == 'N') { b0 = 1; b1 = -2 * c; b2 = 1; }
    float a0 = 1 + al;
    b0 /= a0; b1 /= a0; b2 /= a0;
    a1 = -2 * c / a0;
    a2 = (1 - al) / a0;
    z1 = z2 = 0;
  }
  float run(float x) {
    float y = b0 * x + z1;
    z1 = b1 * x - a1 * y + z2;
    z2 = b2 * x - a2 * y;
    return y;
  }
} hp, notch, lp;
int rr[16], nrr = 0;

void beat(long gap) {                      // (4)
  lastBeat = millis();
  if (gap < 90 || gap > 500) return;
  rr[nrr++ % 16] = gap;
  int n = min(nrr, 16), s[16];
  for (int i = 0; i < n; i++) {
    int k = i;
    while (k && s[k - 1] > rr[i]) { s[k] = s[k - 1]; k--; }
    s[k] = rr[i];
  }
  if (n < 3) return;
  hr = 60 * FS / s[n / 2] + 0.5;
  if (!hrMin || hr < hrMin) hrMin = hr;
  if (hr > hrMax) hrMax = hr;
  if (hr >= 50 && hr <= 120) tone(BUZ, 2000, 40);
}

float d[5], win[38], sum = 0, spk = 0, npk = 0, pk = 0;
bool in = false;
long cnt = 0, lastR = 0;

void clearAll() {
  memset(d, 0, sizeof d);
  memset(win, 0, sizeof win);
  sum = spk = npk = 0;
  in = false;
  cnt = lastR = 0;
  nrr = hr = hrMin = hrMax = 0;
}

void detect(float x) {                     // (5)
  cnt++;
  memmove(d + 1, d, 4 * sizeof d[0]);
  d[0] = x;
  float s = (2 * d[0] + d[1] - d[3] - 2 * d[4]) / 8;
  s *= s;
  sum += s - win[cnt % 38];
  win[cnt % 38] = s;
  float y = sum / 38;
  if (cnt < 250) return;                   // filters settle
  if (cnt < 750) { spk = max(spk, y * 0.6f); return; }
  float th = npk + 0.3 * (spk - npk);
  if (!in && y > th && cnt - lastR >= 90) {
    if (lastR) beat(cnt - lastR);
    lastR = cnt;
    in = true;
    pk = 0;
  }
  if (in) {
    pk = max(pk, y);
    if (cnt - lastR > 60) { spk += (pk - spk) / 8; in = false; }
  } else npk += (y - npk) / 250;
  if (cnt - lastR > 750) spk *= 0.998;     // look for smaller beats
}
void out(const String& s) {
  Serial1.print(s);
  Serial1.write((const byte*)"\xFF\xFF\xFF", 3);
}

const char* status() {
  if (leadOff) return "LEADS OFF";
  if (cnt < 750) return "WAIT";
  if (millis() - lastBeat > 3000) return "NO BEAT - FLAT LINE";
  if (!hr) return "WAIT";
  return hr < 50 ? "SLOW" : hr > 120 ? "FAST" : "NORMAL";
}

void work() {                              // (6)
  while (tail != head) {
    int v = raw[tail++ & 511];
    if ((v < 0) != leadOff) { leadOff = v < 0; clearAll(); lastBeat = millis(); }
    float y = leadOff ? 0 : lp.run(notch.run(hp.run(v)));
    if (!leadOff) detect(y);
    if (tail & 1) continue;                // 125 points/s
    byte w = constrain(90 + (int)(y / 7), 0, 255);
    wave[wn++ % 1250] = w;
    Serial1.print("add s0.id,0,");
    Serial1.print(w);
    Serial1.write((const byte*)"\xFF\xFF\xFF", 3);
  }
}

void alarmBeep() {                         // (7)
  static unsigned long t0 = 0;
  static byte k = 3;
  String s = status();
  bool bad = s != "NORMAL" && s != "WAIT";
  if (bad && millis() - t0 > 2000) { t0 = millis(); k = 0; }
  if (bad && k < 3 && millis() - t0 > k * 160UL) {
    tone(BUZ, s[0] == 'N' ? 3000 : 1500, 90);
    k++;
  }
}

void screen() {
  static unsigned long t = 0;
  if (millis() - t < 1000) return;
  t = millis();
  out("t_hr.txt=\"" + (hr ? String(hr) : String("--")) + "\"");
  out("t_min.txt=\"" + String(hrMin) + "\"");
  out("t_max.txt=\"" + String(hrMax) + "\"");
  out("t_stat.txt=\"" + String(status()) + "\"");
}
const char PAGE[] = R"HTML(<!doctype html><meta charset=utf-8>
<meta name=viewport content="width=device-width"><title>ECG</title>
<style>body{font:18px sans-serif;text-align:center;margin:16px}
b{font-size:64px;color:#0a7d5a}canvas{width:100%;border:1px solid #ccc}</style>
<h2>مراقبة القلب</h2><b id=h>--</b> BPM<p id=s></p>
<canvas id=c width=750 height=256></canvas>
<p><button onclick="z=!z">تجميد</button></p><script>
let n=0,x=0,z=false,g=c.getContext('2d'),y=128;
async function go(){try{let r=await(await fetch('/d?'+n)).json();n=r.n;
h.textContent=r.hr||'--';s.textContent=r.st;if(!z)for(let v of r.w){
g.clearRect(x,0,8,256);g.beginPath();g.moveTo(x,256-y);x++;y=v;
g.lineTo(x,256-y);g.stroke();if(x>749)x=0}}catch(e){}setTimeout(go,200)}
go()</script>)HTML";

void web() {                               // (8)
  WiFiClient c = server.available();
  if (!c) return;
  c.setTimeout(100);
  String q = c.readStringUntil('\n');
  while (c.available()) c.read();
  if (q.startsWith("GET /d?")) {
    unsigned long from = strtoul(q.c_str() + 7, NULL, 10);
    if (from > wn || wn - from > 250) from = wn > 125 ? wn - 125 : 0;
    String j = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nConnection: close\r\n\r\n";
    j += "{\"hr\":" + String(hr) + ",\"st\":\"" + status() + "\",\"n\":" + String(wn) + ",\"w\":[";
    for (unsigned long i = from; i < wn; i++) j += (i > from ? "," : "") + String(wave[i % 1250]);
    c.print(j + "]}");
  } else {
    c.print("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n");
    c.print(PAGE);
  }
  c.stop();
}
void printStrip() {                        // (9)
  noTone(BUZ);
  prn.print("\n   ECG REPORT\nHR   ");
  prn.print(hr);
  prn.print(" BPM\nMIN  ");
  prn.print(hrMin);
  prn.print("  MAX ");
  prn.print(hrMax);
  prn.print(String("\n") + status() + "\n25 mm/s   6 s\nNot for diagnosis\n\n");
  unsigned long from = wn > 750 ? wn - 750 : 0;
  int old = wave[from % 1250] / 2;
  for (int y = 0; y < 1200; y++) {         // 200 rows = 1 s
    if (y % 24 == 0) {
      byte cmd[] = {0x12, '*', 24, 16};    // 24 rows, 16 bytes wide
      prn.write(cmd, 4);
    }
    byte row[16] = {0};
    if (y % 40 == 0) memset(row, 0x11, 16);
    for (int i = 0; i < 128; i += 40) row[i / 8] |= 0x80 >> (i % 8);
    int now = wave[(from + y * 5L / 8) % 1250] / 2;
    for (int i = min(old, now); i <= max(old, now); i++) row[i / 8] |= 0x80 >> (i % 8);
    old = now;
    prn.write(row, 16);
    if (y % 24 == 23) prn.flush();
  }
  prn.print("\n\n\n\n");
  tail = head;
  clearAll();
  lastBeat = millis();
}

void setup() {
  pinMode(LOP, INPUT);
  pinMode(LON, INPUT);
  analogReadResolution(12);
  hp.make('H', 0.5, 0.707);
  notch.make('N', 50, 4);
  lp.make('L', 25, 0.707);
  prn.begin(9600);
  Serial1.begin(9600);                     // Nextion
  out("");
  out("baud=57600");
  delay(100);
  Serial1.begin(57600);
  out("bkcmd=0");
  WiFi.config(IPAddress(192, 168, 4, 1));
  WiFi.beginAP(ssid, pass);
  server.begin();
  uint8_t type;
  int8_t ch = FspTimer::get_available_timer(type);
  timer.begin(TIMER_MODE_PERIODIC, type, ch, FS, 50, tick);
  timer.setup_overflow_irq();
  timer.open();
  timer.start();
}

void loop() {
  work();
  screen();
  alarmBeep();
  web();
  if (Serial1.available() && Serial1.read() == 'P') printStrip();
}
