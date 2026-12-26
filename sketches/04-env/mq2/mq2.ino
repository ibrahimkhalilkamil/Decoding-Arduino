const int BUZ = 8;
const int LIMIT = 400;

void setup() {
  Serial.begin(9600);
  pinMode(BUZ, OUTPUT);
  Serial.println("Heating...");
  delay(20000);
}

void loop() {
  int gas = analogRead(A0);
  Serial.println(gas);
  if (gas > LIMIT) tone(BUZ, 2500);
  else noTone(BUZ);
  delay(300);
}
