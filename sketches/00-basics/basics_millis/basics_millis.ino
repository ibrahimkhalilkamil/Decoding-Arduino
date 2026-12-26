const int LED = 13, BTN = 2;
unsigned long lastBlink = 0;
bool on = false;

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastBlink >= 500) {   // time is up?
    lastBlink = millis();
    on = !on;
    digitalWrite(LED, on);
  }
  if (digitalRead(BTN) == LOW) {       // always responsive
    Serial.println("Button!");
  }
}
