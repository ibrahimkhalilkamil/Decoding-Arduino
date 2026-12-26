#include <Wire.h>
#include <EEPROM.h>
#include <Keypad.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>

const char keys[4][4] = {{'1','2','3','A'}, {'4','5','6','B'},
                         {'7','8','9','C'}, {'*','0','#','D'}};
byte rows[4] = {9, 8, 7, 6}, cols[4] = {5, 4, 3, 2};
Keypad pad(makeKeymap(keys), rows, cols, 4, 4);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo bolt;
const byte BUZ = 11, EXIT = 12, BUZ_ON = LOW;

char code[5] = "1234", typed[5] = "";
byte n = 0, wrong = 0;
bool open = false, newCode = false;
unsigned long openAt = 0;

void show(const char* a, const char* b = "") {
  lcd.clear();
  lcd.print(a);
  lcd.setCursor(0, 1);
  lcd.print(b);
}

void beep(int ms) {
  digitalWrite(BUZ, BUZ_ON);
  delay(ms);
  digitalWrite(BUZ, !BUZ_ON);
}

void door(bool o) {                         // (1)
  open = o;
  openAt = millis();
  bolt.write(o ? 90 : 0);
  show(o ? "OPEN" : "LOCKED", o ? "A = new code" : "Enter code");
}
void setup() {
  digitalWrite(BUZ, !BUZ_ON);
  pinMode(BUZ, OUTPUT);
  pinMode(EXIT, INPUT_PULLUP);
  if (EEPROM.read(0) == 0xA5)               // (2)
    for (byte i = 0; i < 4; i++) code[i] = EEPROM.read(i + 1);
  bolt.attach(10);
  lcd.init();
  lcd.backlight();
  door(false);
}

void loop() {
  if (!open && digitalRead(EXIT) == LOW) door(true);          // (3)
  if (open && !newCode && millis() - openAt > 5000) door(false);

  char k = pad.getKey();
  if (!k) return;
  beep(30);
  if (open && k == 'A') { newCode = true; n = 0; show("New code:"); return; }
  if (k == '*') { n = 0; newCode = false; door(open); return; }
  if (k < '0' || k > '9' || (open && !newCode)) return;

  if (n == 0 && !newCode) show("Code:");
  typed[n++] = k;
  lcd.setCursor(n, 1);
  lcd.print('*');
  if (n < 4) return;
  n = 0;

  if (newCode) {                                              // (4)
    for (byte i = 0; i < 4; i++) EEPROM.update(i + 1, code[i] = typed[i]);
    EEPROM.update(0, 0xA5);
    newCode = false;
    door(false);
  } else if (strncmp(typed, code, 4) == 0) {
    wrong = 0;
    door(true);
  } else if (++wrong >= 3) {                                  // (5)
    show("BLOCKED", "Wait 30 s");
    beep(1000);
    for (byte i = 0; i < 29 && digitalRead(EXIT); i++) delay(1000);
    wrong = 0;
    door(false);
  } else {
    show("WRONG CODE", "Try again");
    beep(300);
  }
}
