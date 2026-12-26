const int CLK = 2, DT = 3, SW = 4;
int count = 0, last;

void setup() {
  Serial.begin(9600);
  pinMode(CLK, INPUT_PULLUP);
  pinMode(DT, INPUT_PULLUP);
  pinMode(SW, INPUT_PULLUP);
  last = digitalRead(CLK);
}

void loop() {
  int now = digitalRead(CLK);
  if (now != last && now == LOW) {
    if (digitalRead(DT) == HIGH) count++;
    else count--;
    Serial.println(count);
  }
  last = now;
  if (digitalRead(SW) == LOW) count = 0;
}
