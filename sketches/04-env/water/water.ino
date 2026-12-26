const int PWR = 7;

void setup() {
  Serial.begin(9600);
  pinMode(PWR, OUTPUT);
}

void loop() {
  digitalWrite(PWR, HIGH);    // power only to read
  delay(10);
  int level = analogRead(A0);
  digitalWrite(PWR, LOW);

  Serial.println(level);
  if (level > 400) Serial.println("Tank full");
  delay(2000);
}
