const float CPR = 350.0, TARGET = 100.0;   // rpm
const float DT = 0.05;                     // loop time, s
float Kp = 1.2, Ki = 4.0, Kd = 0.02;
volatile long pos = 0;
float sum = 0, lastErr = 0;
long lastPos = 0;

void tick() { if (digitalRead(4)) pos++; else pos--; }

void setup() {
  Serial.begin(115200);
  pinMode(2, INPUT_PULLUP); pinMode(4, INPUT_PULLUP);
  pinMode(9, OUTPUT); pinMode(7, OUTPUT); pinMode(8, OUTPUT);
  digitalWrite(7, HIGH); digitalWrite(8, LOW);
  attachInterrupt(digitalPinToInterrupt(2), tick, RISING);
}

void loop() {
  static unsigned long t = 0;
  if (millis() - t < DT * 1000) return;
  t += DT * 1000;
  noInterrupts(); long p = pos; interrupts();
  float rpm = (p - lastPos) / CPR * 60.0 / DT;
  lastPos = p;
  float e = TARGET - rpm;
  sum = constrain(sum + e * DT, -60, 60);
  float u = Kp * e + Ki * sum + Kd * (e - lastErr) / DT;
  lastErr = e;
  analogWrite(9, constrain(u, 0, 255));
  Serial.print(TARGET); Serial.print(' ');
  Serial.println(rpm);
}
