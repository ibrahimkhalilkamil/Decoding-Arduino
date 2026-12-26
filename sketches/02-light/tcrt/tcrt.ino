const int LINE = 7;

void setup() {
  Serial.begin(9600);
  pinMode(LINE, INPUT);
}

void loop() {
  int raw = analogRead(A0);
  bool black = digitalRead(LINE) == HIGH;

  Serial.print(raw);
  Serial.println(black ? "  BLACK" : "  WHITE");
  delay(100);
}
