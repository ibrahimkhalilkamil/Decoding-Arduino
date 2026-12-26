volatile int pulses = 0;

void onMagnet() { pulses++; }

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2),
                  onMagnet, FALLING);
}

void loop() {
  delay(1000);
  noInterrupts();
  int n = pulses;
  pulses = 0;
  interrupts();
  Serial.print(n * 60);
  Serial.println(" RPM");
}
