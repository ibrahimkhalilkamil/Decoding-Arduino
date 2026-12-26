#include <Wire.h>

const byte MPU = 0x68;
const byte ENA = 11, IN1 = 10, IN2 = 9, ENB = 6, IN3 = 8, IN4 = 7;
const byte OUTS[] = {ENA, IN1, IN2, ENB, IN3, IN4};
const float DT = 0.005;                     // 200 Hz
float Kp = 18, Ki = 90, Kd = 0.7;           // (1)
float ZERO = 0.0;                           // balance angle

float angle = 0, gyroBias = 0, integ = 0;
unsigned long nextT;
bool on = false;

void reg(byte r, byte v) {
  Wire.beginTransmission(MPU);
  Wire.write(r);
  Wire.write(v);
  Wire.endTransmission();
}

void readMpu(float &acc, float &gyro) {     // (2)
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, (byte)14);
  int16_t v[7];
  for (byte i = 0; i < 7; i++) {
    int hi = Wire.read();
    v[i] = (hi << 8) | Wire.read();
  }
  acc = atan2(v[1], v[2]) * 57.3;           // Y and Z axes
  gyro = v[4] / 131.0;                      // X axis, deg/s
}

void drive(float u) {                       // (3)
  int p = constrain(abs(u) + 25, 0, 255);   // 25 = dead zone
  digitalWrite(IN1, u > 0);
  digitalWrite(IN2, u <= 0);
  digitalWrite(IN3, u > 0);
  digitalWrite(IN4, u <= 0);
  analogWrite(ENA, on ? p : 0);
  analogWrite(ENB, on ? p : 0);
}
void setup() {
  for (byte p : OUTS) pinMode(p, OUTPUT);
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(400000);
  Wire.setWireTimeout(3000, true);
  reg(0x6B, 0);                             // wake up
  reg(0x1A, 3);                             // 44 Hz filter
  delay(100);
  float a, g;
  for (int i = 0; i < 500; i++) {           // (4)
    readMpu(a, g);
    gyroBias += g / 500;
    delay(2);
  }
  angle = a;
  nextT = micros();
}

void loop() {
  if (micros() - nextT < 5000) return;
  nextT += 5000;

  float acc, gyro;
  readMpu(acc, gyro);
  gyro -= gyroBias;
  angle = 0.98 * (angle + gyro * DT) + 0.02 * acc;   // (5)

  float e = angle - ZERO;
  if (abs(e) > 35) on = false;              // (6)
  if (!on && abs(e) < 3) {
    on = true;
    integ = 0;
  }
  if (on) integ = constrain(integ + Ki * e * DT, -150, 150);
  drive(Kp * e + integ + Kd * gyro);

  static byte k = 0;
  if (++k == 20) { k = 0; Serial.println(angle); }
}
