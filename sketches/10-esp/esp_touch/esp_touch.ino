const int PAD = 4;      // T0
const int LED = 2;
int limit;

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  limit = touchRead(PAD) * 0.6;   // do not touch now
}

void loop() {
  int v = touchRead(PAD);
  Serial.println(v);
  digitalWrite(LED, v < limit);
  delay(50);
}
