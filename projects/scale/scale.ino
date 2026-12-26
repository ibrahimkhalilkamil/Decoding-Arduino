#include <Wire.h>
#include <EEPROM.h>
#include <HX711.h>
#include <LiquidCrystal_I2C.h>

HX711 cell;
LiquidCrystal_I2C lcd(0x27, 16, 2);
const byte DAT = 3, CLK = 2, TARE = 4, CAL = 5;
const float KNOWN = 500.0;                  // (1)
float factor = 420.0, grams = 0;
unsigned long lastDraw = 0;

void line(byte y, String t) {
  while (t.length() < 16) t += ' ';
  lcd.setCursor(0, y);
  lcd.print(t);
}

void calibrate() {                          // (2)
  line(0, "Empty the plate");
  line(1, "then press CAL");
  while (digitalRead(CAL) == LOW) {}        // release first
  delay(50);
  while (digitalRead(CAL) == HIGH) {}
  cell.tare(20);
  line(0, "Put " + String(KNOWN, 0) + " g");
  while (digitalRead(CAL) == LOW) {}
  delay(50);
  while (digitalRead(CAL) == HIGH) {}
  delay(1000);                              // let it settle
  float f = cell.get_value(20) / KNOWN;
  if (abs(f) < 1) line(0, "FAILED");        // nothing on it
  else {
    factor = f;
    EEPROM.put(0, factor);
    cell.set_scale(factor);
    line(0, "SAVED");
  }
  line(1, "");
  delay(1200);
}
void setup() {
  pinMode(TARE, INPUT_PULLUP);
  pinMode(CAL, INPUT_PULLUP);
  lcd.init();
  lcd.backlight();
  cell.begin(DAT, CLK);
  float f;
  EEPROM.get(0, f);                         // (3)
  if (!isnan(f) && abs(f) > 1 && abs(f) < 100000) factor = f;
  cell.set_scale(factor);
  line(0, "Keep it empty");
  cell.tare(20);
}

void loop() {
  if (!cell.wait_ready_timeout(500)) {      // (4)
    line(0, "HX711 ERROR");
    return;
  }
  float g = cell.get_units(1);
  if (abs(g - grams) > 20) grams = g;       // (5)
  else grams += (g - grams) * 0.2;

  if (digitalRead(TARE) == LOW) {
    cell.tare(20);
    grams = 0;
  }
  if (digitalRead(CAL) == LOW) calibrate();

  if (millis() - lastDraw > 250) {
    lastDraw = millis();
    float s = abs(grams) < 0.5 ? 0 : grams;
    line(0, "Weight");
    line(1, String(s, 1) + " g");
  }
}
