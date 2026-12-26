const int LED = 13;
const int MARGIN = 120;         // tune for your arm
int limit = 0;

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  long sum = 0;                 // relax the muscle
  for (int i = 0; i < 200; i++) {
    sum += analogRead(A0);
    delay(10);
  }
  limit = sum / 200 + MARGIN;
}

void loop() {
  int emg = analogRead(A0);
  Serial.println(emg);
  digitalWrite(LED, emg > limit);
  delay(10);
}
