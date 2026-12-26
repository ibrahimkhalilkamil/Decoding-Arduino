#include <IRremote.hpp>

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(2);
}

void loop() {
  if (IrReceiver.decode()) {
    Serial.print("Key: 0x");
    int cmd = IrReceiver.decodedIRData.command;
    Serial.println(cmd, HEX);
    IrReceiver.resume();
  }
}
