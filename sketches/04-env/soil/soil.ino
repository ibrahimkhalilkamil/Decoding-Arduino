const int PUMP = 7;
const int DRY = 600;     // calibrate
const int WET = 300;     // calibrate

void setup() {
  Serial.begin(9600);
  pinMode(PUMP, OUTPUT);
}

void loop() {
  int raw = analogRead(A0);
  int pct = map(raw, DRY, WET, 0, 100);
  pct = constrain(pct, 0, 100);
  Serial.print(pct);
  Serial.println(" %");
  digitalWrite(PUMP, pct < 30);
  delay(1000);
}
