#include <SPI.h>
#include <RF24.h>

const bool SENDER = true;     // false on 2nd board
RF24 radio(9, 10);            // CE, CSN
const byte ADDR[6] = "00001";

void setup() {
  Serial.begin(9600);
  radio.begin();
  radio.setPALevel(RF24_PA_LOW);
  radio.openWritingPipe(ADDR);
  radio.openReadingPipe(1, ADDR);
  if (SENDER) radio.stopListening();
  else        radio.startListening();
}

void loop() {
  int v;
  if (SENDER) {
    v = analogRead(A0);
    radio.write(&v, sizeof(v));
    delay(200);
  } else if (radio.available()) {
    radio.read(&v, sizeof(v));
    Serial.println(v);
  }
}
