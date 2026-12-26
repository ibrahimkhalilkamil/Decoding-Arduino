void setup() {
  Serial.begin(115200);
  pinMode(10, INPUT);     // LO+
  pinMode(11, INPUT);     // LO-
}

void loop() {
  if (digitalRead(10) || digitalRead(11)) {
    Serial.println(0);    // electrode is off
  } else {
    Serial.println(analogRead(A0));
  }
  delay(4);               // about 250 samples/s
}
