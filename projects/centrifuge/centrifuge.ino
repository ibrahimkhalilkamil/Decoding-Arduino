#include <Wire.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>

const char keys[4][4] = {{'1','2','3','A'}, {'4','5','6','B'},
                         {'7','8','9','C'}, {'*','0','#','D'}};
byte rows[4] = {9, 8, 7, 6}, cols[4] = {5, 4, 3, 2};
Keypad pad(makeKeymap(keys), rows, cols, 4, 4);
LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte RPWM = 11, EN = 10, LID = 12, ESTOP = A1, BUZ = A2;
const byte BUZ_ON = LOW;
const unsigned long COAST = 60000;          // time to stop spinning

enum State { SET, RUN, SLOW, COASTING };    // (1)
State st = SET;
int minutes = 5, target = 50, duty = 0;     // duty in %
unsigned long since = 0, endAt = 0, lastRamp = 0, lastDraw = 0;
bool fault = false;

void motor(int d) {
  duty = constrain(d, 0, 100);
  analogWrite(RPWM, duty * 255L / 100);
  digitalWrite(EN, duty > 0);
}

void coast(bool bad) {                      // (2)
  motor(0);
  fault = bad;
  st = COASTING;
  since = millis();
}

bool safe() {                               // (3)
  return digitalRead(LID) == LOW && digitalRead(ESTOP) == HIGH;
}

void line(byte y, String t) {
  while (t.length() < 16) t += ' ';
  lcd.setCursor(0, y);
  lcd.print(t);
}
void setup() {
  pinMode(LID, INPUT_PULLUP);
  pinMode(ESTOP, INPUT_PULLUP);
  digitalWrite(BUZ, !BUZ_ON);
  pinMode(BUZ, OUTPUT);
  pinMode(RPWM, OUTPUT);
  pinMode(EN, OUTPUT);
  motor(0);
  lcd.init();
  lcd.backlight();
}

void loop() {
  unsigned long now = millis();
  if ((st == RUN || st == SLOW) && !safe()) coast(true);   // (4)

  char k = pad.getKey();
  if (st == SET && k) {                     // (5)
    if (k >= '0' && k <= '9') minutes = k == '0' ? 10 : k - '0';
    if (k == 'C') target = max(target - 5, 20);
    if (k == 'D') target = min(target + 5, 100);
    if (k == 'A' && safe() && minutes > 0) {
      st = RUN;
      fault = false;
      endAt = now + minutes * 60000UL;
    }
  }
  if (st == RUN && (k == 'B' || (long)(now - endAt) >= 0)) st = SLOW;

  if (now - lastRamp > 150) {               // (6)
    lastRamp = now;
    if (st == RUN && duty < target) motor(duty + 1);
    if (st == SLOW) {
      if (duty > 0) motor(duty - 1);
      else coast(false);
    }
  }
  if (st == COASTING && now - since > COAST) st = SET;   // (7)
  digitalWrite(BUZ, st == COASTING && now - since < 1500 ? BUZ_ON : !BUZ_ON);

  if (now - lastDraw > 300) {
    lastDraw = now;
    if (st == SET) {
      line(0, safe() ? "READY  A=start" : "CLOSE LID/ESTOP");
      line(1, String(minutes) + " min  " + String(target) + " %");
    } else if (st == COASTING) {
      line(0, fault ? "SAFETY STOP" : "DONE");
      line(1, "DO NOT OPEN " + String((COAST - min(COAST, now - since)) / 1000));
    } else {
      long s = max(0L, (long)(endAt - now) / 1000);
      line(0, st == RUN ? "RUNNING" : "SLOWING");
      String z = s % 60 < 10 ? ":0" : ":";
      line(1, String(s / 60) + z + String(s % 60) + "  " + String(duty) + " %");
    }
  }
}
