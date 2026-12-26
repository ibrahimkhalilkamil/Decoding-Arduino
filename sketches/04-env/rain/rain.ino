void setup() {
  Serial.begin(9600);
  pinMode(7, INPUT);
}

void loop() {
  int wet = 1023 - analogRead(A0);
  bool rain = digitalRead(7) == LOW;

  Serial.print("Wetness: ");
  Serial.print(wet);
  Serial.println(rain ? "  RAIN" : "  dry");
  delay(500);
}
