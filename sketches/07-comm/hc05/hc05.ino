#include <SoftwareSerial.h>

SoftwareSerial bt(2, 3);     // RX, TX
const int LED = 13;

void setup() {
  pinMode(LED, OUTPUT);
  bt.begin(9600);
}

void loop() {
  if (bt.available()) {
    char c = bt.read();
    if (c == '1') {
      digitalWrite(LED, HIGH);
      bt.println("ON");
    }
    if (c == '0') {
      digitalWrite(LED, LOW);
      bt.println("OFF");
    }
  }
}
