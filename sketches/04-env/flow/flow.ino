volatile unsigned int pulses = 0;
float liters = 0;

void onPulse() { pulses++; }

void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2),
                  onPulse, RISING);
}

void loop() {
  delay(1000);
  noInterrupts();
  unsigned int n = pulses;
  pulses = 0;
  interrupts();

  float rate = n / 7.5;        // L/min
  liters += rate / 60;
  Serial.print(rate);   Serial.print(" L/min  ");
  Serial.print(liters); Serial.println(" L");
}
