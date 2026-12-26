const int RADAR = 2;
const int LED = 13;

void setup() {
  Serial.begin(9600);
  pinMode(RADAR, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  bool motion = digitalRead(RADAR);
  digitalWrite(LED, motion);
  if (motion) Serial.println("Motion");
  delay(100);
}
