const int PIR = 2;
const int LED = 13;

void setup() {
  Serial.begin(9600);
  pinMode(PIR, INPUT);
  pinMode(LED, OUTPUT);
  Serial.println("Warming up...");
  delay(30000);
}

void loop() {
  bool motion = digitalRead(PIR);
  digitalWrite(LED, motion);
  if (motion) Serial.println("Motion!");
  delay(200);
}
