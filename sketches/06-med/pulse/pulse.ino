const int LIMIT = 550;
bool above = false;
unsigned long last = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  int s = analogRead(A0);
  if (s > LIMIT && !above && millis() - last > 300) {
    int bpm = 60000 / (millis() - last);
    last = millis();
    above = true;
    Serial.print("BPM ");
    Serial.println(bpm);
  }
  if (s < LIMIT - 20) above = false;
  delay(10);
}
