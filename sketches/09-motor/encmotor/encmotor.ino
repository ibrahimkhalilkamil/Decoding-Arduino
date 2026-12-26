const int A = 2, B = 4;
const float CPR = 350.0;     // counts per output turn
volatile long pos = 0;

void tick() {
  if (digitalRead(B)) pos++;
  else pos--;
}

void setup() {
  Serial.begin(9600);
  pinMode(A, INPUT_PULLUP);
  pinMode(B, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(A), tick, RISING);
}

void loop() {
  static long last = 0;
  noInterrupts();
  long p = pos;
  interrupts();
  float rpm = (p - last) / CPR * 60.0 / 0.5;
  last = p;
  Serial.print("pos: ");  Serial.print(p);
  Serial.print("  rpm: "); Serial.println(rpm, 1);
  delay(500);
}
