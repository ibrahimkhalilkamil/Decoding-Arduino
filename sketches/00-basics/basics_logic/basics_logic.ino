const int BTN = 2, FAN = 8;

void setup() {
  pinMode(BTN, INPUT_PULLUP);
  pinMode(FAN, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void blinkOnce() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(200);
  digitalWrite(LED_BUILTIN, LOW);
  delay(200);
}

int average(int a, int b) {    // your own function
  return (a + b) / 2;
}

void loop() {
  // two LM35 readings: 10 mV per degree
  float t1 = analogRead(A0) * 500.0 / 1023;
  float t2 = analogRead(A1) * 500.0 / 1023;
  int temp = average(t1, t2);

  if (temp > 38) {              // decision
    digitalWrite(FAN, HIGH);
  } else {
    digitalWrite(FAN, LOW);
  }

  for (int i = 0; i < 5; i++) {  // repeat 5 times
    blinkOnce();
  }

  while (digitalRead(BTN) == HIGH) {
    // wait here until the button is pressed
  }
}
