#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Hello Iraq");
}

void loop() {
  lcd.setCursor(0, 1);        // col 0, row 1
  lcd.print("Time: ");
  lcd.print(millis() / 1000);
  lcd.print(" s ");
  delay(1000);
}
