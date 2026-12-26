float avg = 0;

void setup() {
  Serial.begin(9600);
  avg = analogRead(A0);
}

void loop() {
  int raw = analogRead(A0);
  avg = avg * 0.95 + raw * 0.05;   // smooth
  Serial.print(raw);
  Serial.print(",");
  Serial.println(avg);
  delay(50);
}
