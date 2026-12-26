int count = 0;            // variable, lives forever

void setup() {            // runs ONCE at power-on
  Serial.begin(9600);
}

void loop() {             // runs again and again
  count = count + 1;
  Serial.println(count);
  delay(1000);
}
