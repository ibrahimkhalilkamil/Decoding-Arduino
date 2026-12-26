#include <SoftwareSerial.h>

SoftwareSerial hmi(2, 3);     // RX, TX

void send(String cmd) {
  hmi.print(cmd);
  hmi.write(0xFF);
  hmi.write(0xFF);
  hmi.write(0xFF);
}

void setup() {
  hmi.begin(9600);
  send("page 0");
}

void loop() {
  int v = analogRead(A0);
  send("t0.txt=\"" + String(v) + "\"");
  send("j0.val=" + String(map(v, 0, 1023, 0, 100)));
  delay(200);
}
