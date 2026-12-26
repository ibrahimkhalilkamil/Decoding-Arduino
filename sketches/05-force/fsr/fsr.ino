void setup() {
  Serial.begin(9600);
}

void loop() {
  int f = analogRead(A0);
  Serial.print(f);
  if (f < 20)       Serial.println("  none");
  else if (f < 300) Serial.println("  light");
  else if (f < 700) Serial.println("  medium");
  else              Serial.println("  strong");
  delay(200);
}
