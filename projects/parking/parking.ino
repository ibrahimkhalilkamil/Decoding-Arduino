const byte TRIG = 11, ECHO = 12, BUZ = 5;
const byte GREEN = 8, YELLOW = 9, RED = 10, BUZ_ON = LOW;
const byte OUTS[] = {TRIG, BUZ, GREEN, YELLOW, RED};
const int FAR = 100, NEAR = 50, STOP = 15;  // cm
unsigned long lastPing = 0, lastBeep = 0;
int cm = 999;

int ping() {
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long t = pulseIn(ECHO, HIGH, 18000);
  return t ? t / 58 : 999;                  // no echo = far
}

int median3() {                             // (1)
  int a = ping(); delay(10);
  int b = ping(); delay(10);
  int c = ping();
  return max(min(a, b), min(max(a, b), c));
}

void setup() {
  digitalWrite(BUZ, !BUZ_ON);
  for (byte p : OUTS) pinMode(p, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {
  if (millis() - lastPing > 100) {
    lastPing = millis();
    cm = median3();
    digitalWrite(GREEN,  cm > NEAR);
    digitalWrite(YELLOW, cm <= NEAR && cm > STOP);
    digitalWrite(RED,    cm <= STOP);
  }
  bool sound = false;
  if (cm <= STOP) sound = true;             // (2)
  else if (cm < FAR) {
    unsigned long gap = map(cm, STOP, FAR, 120, 900);
    if (millis() - lastBeep > gap) lastBeep = millis();
    sound = millis() - lastBeep < 60;       // (3)
  }
  digitalWrite(BUZ, sound ? BUZ_ON : !BUZ_ON);
}
