#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

DHT dht(2, DHT22);
LiquidCrystal_I2C lcd(0x27, 16, 2);
const byte UP = 3, DOWN = 4, BUZ = 5, HEAT = 9, FAN = 10;
const byte BUZ_ON = LOW;
const float KP = 60, KI = 0.4, MAX_T = 40;  // (1)

float setT = 37.0, temp = NAN, hum = NAN, integ = 0;
byte bad = 0, heat = 0;
unsigned long lastRead = 0, lastKey = 0;

void line(byte y, String t) {
  while (t.length() < 16) t += ' ';
  lcd.setCursor(0, y);
  lcd.print(t);
}

void control() {                            // (2)
  float e = setT - temp;
  float u = KP * e + integ;
  if (u > 0 && u < 255) integ += KI * e * 2;   // 2 s step
  integ = constrain(integ, 0, 200);
  heat = constrain(KP * e + integ, 0, 255);
}

void setup() {
  digitalWrite(BUZ, !BUZ_ON);
  pinMode(BUZ, OUTPUT);
  pinMode(HEAT, OUTPUT);
  pinMode(FAN, OUTPUT);
  pinMode(UP, INPUT_PULLUP);
  pinMode(DOWN, INPUT_PULLUP);
  dht.begin();
  lcd.init();
  lcd.backlight();
  analogWrite(FAN, 160);                    // always moving air
}
void loop() {
  if (millis() - lastKey > 250) {
    if (digitalRead(UP) == LOW)   { setT += 0.5; lastKey = millis(); }
    if (digitalRead(DOWN) == LOW) { setT -= 0.5; lastKey = millis(); }
    setT = constrain(setT, 25, 38);
  }
  if (millis() - lastRead < 2000) return;   // (3)
  lastRead = millis();

  float t = dht.readTemperature(), h = dht.readHumidity();
  if (isnan(t) || isnan(h)) bad = min(bad + 1, 10);   // (4)
  else {
    bad = 0;
    temp = t;
    hum = h;
  }
  bool sensorLost = bad >= 3 || isnan(temp);
  bool tooHot = !sensorLost && temp > MAX_T;

  if (sensorLost || tooHot) {               // (5)
    heat = 0;
    integ = 0;
  } else control();
  analogWrite(HEAT, heat);
  analogWrite(FAN, tooHot ? 255 : 160);
  digitalWrite(BUZ, sensorLost || tooHot ? BUZ_ON : !BUZ_ON);

  if (sensorLost) line(0, "SENSOR ERROR");
  else line(0, "T" + String(temp, 1) + " Set" + String(setT, 1));
  line(1, "H" + String(hum, 0) + "%  Heat " + String(heat * 100L / 255) + "%");
}
