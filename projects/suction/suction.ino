#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const byte FLOAT = 2, START = 3, STOP = 4, FLUSH = 5, BUZ = A1;
const byte EN1 = 11, IN1 = 10, IN2 = 9;     // suction pump
const byte EN2 = 6, IN3 = 8, IN4 = 7;       // water pump
const byte BUZ_ON = LOW;                    // low-trigger module
const byte INS[] = {FLOAT, START, STOP, FLUSH};
const byte OUTS[] = {BUZ, EN1, IN1, IN2, EN2, IN3, IN4};
const unsigned long MAX_RUN = 300000;       // 5 min

enum State { IDLE, SUCTION, RINSE, FULL };  // (1)
State st = IDLE;
unsigned long since = 0, okSince = 0, lastDraw = 0;
byte power = 0;

void pumps(byte a, byte b) {                // (2)
  digitalWrite(IN1, a > 0);
  digitalWrite(IN2, LOW);
  analogWrite(EN1, a);
  digitalWrite(IN3, b > 0);
  digitalWrite(IN4, LOW);
  analogWrite(EN2, b);
}

void go(State s) {
  st = s;
  since = millis();
  if (s == IDLE || s == FULL) pumps(0, 0);
}

bool jarFull() {                            // (3)
  if (digitalRead(FLOAT) == LOW) okSince = millis();
  return millis() - okSince > 200;          // 200 ms without contact
}

void line(byte y, String t) {
  while (t.length() < 16) t += ' ';
  lcd.setCursor(0, y);
  lcd.print(t);
}
void setup() {
  for (byte p : INS) pinMode(p, INPUT_PULLUP);
  digitalWrite(BUZ, !BUZ_ON);
  for (byte p : OUTS) pinMode(p, OUTPUT);
  lcd.init();
  lcd.backlight();
  go(IDLE);
}

void loop() {
  if (jarFull() && st != FULL) go(FULL);            // (4)
  else if (digitalRead(STOP) == LOW) {
    if (st != FULL || !jarFull()) go(IDLE);         // (5)
  }
  else if (st == IDLE && digitalRead(START) == LOW) go(SUCTION);
  else if (st == IDLE && digitalRead(FLUSH) == LOW) go(RINSE);

  power = map(analogRead(A0), 0, 1023, 80, 255);
  if (st == SUCTION) {
    pumps(power, 0);
    if (millis() - since > MAX_RUN) go(IDLE);       // (6)
  }
  if (st == RINSE) {
    pumps(power, 200);
    if (digitalRead(FLUSH) == HIGH) go(IDLE);       // hold to rinse
  }
  bool beep = st == FULL && (millis() / 300) % 2;
  digitalWrite(BUZ, beep ? BUZ_ON : !BUZ_ON);

  if (millis() - lastDraw > 300) {
    lastDraw = millis();
    const char* n[] = {"READY", "SUCTION", "RINSE", "JAR FULL"};
    line(0, n[st]);
    if (st == FULL) line(1, "Empty then STOP");
    else line(1, "Power " + String(power * 100L / 255) + " %");
  }
}
