const byte ENC_A = 2, ENC_B = 4, IN1 = 8, IN2 = 7, EN = 9, POT = A0;
const float CPR = 350, MAX_RPM = 200;       // (1)
const float DT = 0.05;                      // 50 ms loop
float Kp = 1.2, Ki = 4.0, Kd = 0.02;

volatile long pos = 0;
long lastPos = 0;
float rpm = 0, target = 0, integ = 0, lastRpm = 0;
unsigned long nextT = 0;

void tick() { if (digitalRead(ENC_B)) pos++; else pos--; }

void setup() {
  Serial.begin(115200);
  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(EN, OUTPUT);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  attachInterrupt(digitalPinToInterrupt(ENC_A), tick, RISING);
  nextT = millis();
}
void loop() {
  if (millis() - nextT < DT * 1000) return;
  nextT += DT * 1000;

  noInterrupts();                           // (2)
  long p = pos;
  interrupts();
  float raw = (p - lastPos) / CPR * 60 / DT;
  lastPos = p;
  rpm += (raw - rpm) * 0.4;                 // (3)

  target = analogRead(POT) / 1023.0 * MAX_RPM;
  if (target < 10) {                        // stop zone
    target = 0;
    integ = 0;
    analogWrite(EN, 0);
  } else {
    float e = target - rpm;
    float d = (rpm - lastRpm) / DT;         // (4)
    float u = Kp * e + integ - Kd * d;
    if (u > 0 && u < 255) integ += Ki * e * DT;   // (5)
    analogWrite(EN, constrain(u, 0, 255));
  }
  lastRpm = rpm;

  Serial.print(target);
  Serial.print(' ');
  Serial.println(rpm);
}
