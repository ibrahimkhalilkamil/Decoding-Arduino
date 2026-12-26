const int FLAT = 700;    // calibrate
const int BENT = 450;    // calibrate

void setup() {
  Serial.begin(9600);
}

void loop() {
  int raw = analogRead(A0);
  int angle = map(raw, FLAT, BENT, 0, 90);
  angle = constrain(angle, 0, 90);
  Serial.print(angle);
  Serial.println(" deg");
  delay(100);
}
