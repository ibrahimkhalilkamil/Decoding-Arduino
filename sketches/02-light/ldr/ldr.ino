const int LED = 13;

void setup() {
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
}

void loop() {
  int light = analogRead(A0);
  Serial.println(light);
  digitalWrite(LED, light < 300);   // dark -> ON
  delay(200);
}
