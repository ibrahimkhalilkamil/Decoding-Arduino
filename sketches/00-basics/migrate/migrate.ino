const int RELAY = 8, BTN = 3;
unsigned long openAt = 0, readAt = 0;
bool isOpen = false;

void setup() {
  digitalWrite(RELAY, HIGH);
  pinMode(RELAY, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  Serial.begin(9600);
}

void loop() {
  unsigned long t = millis();
  if (!isOpen && digitalRead(BTN) == LOW) {   // start
    digitalWrite(RELAY, LOW);
    isOpen = true;
    openAt = t;
  }
  if (isOpen && t - openAt >= 3000) {         // end
    digitalWrite(RELAY, HIGH);
    isOpen = false;
  }
  if (t - readAt >= 1000) {                   // every second
    readAt = t;
    Serial.println(analogRead(A0));
  }
}
