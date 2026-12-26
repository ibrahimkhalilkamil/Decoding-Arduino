#include <Wire.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  int v = analogRead(A0);
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.print("A0: ");
  oled.print(v);
  oled.drawRect(0, 40, 128, 14, SSD1306_WHITE);
  oled.fillRect(0, 40, map(v, 0, 1023, 0, 128), 14,
                SSD1306_WHITE);
  oled.display();
  delay(100);
}
