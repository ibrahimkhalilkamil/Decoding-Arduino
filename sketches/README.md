# الأكواد حسب فصول الكتاب

كل مجلد هو كود جاهز. نزّله وافتح ملف `.ino` في برنامج Arduino IDE.

## 1. البداية

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| أول برنامج Blink | [blink](01-start/blink/blink.ino) | لا تحتاج | 144 |
| الزر يشغل الليد | [button](01-start/button/button.ino) | لا تحتاج | 145 |
| المقاومة المتغيرة Potentiometer | [pot](01-start/pot/pot.ino) | لا تحتاج | 146 |
| تخفيت الضوء PWM | [fade](01-start/fade/fade.ino) | لا تحتاج | 147 |
| ليد الألوان RGB | [rgb](01-start/rgb/rgb.ino) | لا تحتاج | 148 |
| البزر Buzzer | [buzzer](01-start/buzzer/buzzer.ino) | لا تحتاج | 149 |
| شريط ملون WS2812B | [ws2812](01-start/ws2812/ws2812.ino) | Adafruit NeoPixel | 150 |
| عصا التحكم Joystick | [joystick](01-start/joystick/joystick.ino) | لا تحتاج | 151 |
| لوحة الأرقام Keypad 4x4 | [keypad](01-start/keypad/keypad.ino) | Keypad (Mark Stanley) | 152 |
| المفتاح الدوار KY-040 Encoder | [encoder](01-start/encoder/encoder.ino) | لا تحتاج | 153 |
| اللمس TTP223 | [touch](01-start/touch/touch.ino) | لا تحتاج | 154 |

## 2. ضوء، مسافة، حركة

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| حساس الضوء LDR | [ldr](02-light/ldr/ldr.ino) | لا تحتاج | 156 |
| شدة الإضاءة BH1750 | [bh1750](02-light/bh1750/bh1750.ino) | BH1750 (Christopher Laws) | 157 |
| كاشف العوائق IR Obstacle | [ir_obs](02-light/ir_obs/ir_obs.ino) | لا تحتاج | 158 |
| تتبع الخط TCRT5000 | [tcrt](02-light/tcrt/tcrt.ino) | لا تحتاج | 159 |
| كاشف اللهب Flame Sensor | [flame](02-light/flame/flame.ino) | لا تحتاج | 160 |
| كاشف الحركة PIR HC-SR501 | [pir](02-light/pir/pir.ino) | لا تحتاج | 161 |
| استقبال الريموت VS1838B | [irremote](02-light/irremote/irremote.ino) | IRremote (4 فأحدث) | 162 |
| حساس الألوان TCS34725 | [tcs](02-light/tcs/tcs.ino) | Adafruit TCS34725 | 163 |
| حساس المسافة HC-SR04 | [hcsr04](02-light/hcsr04/hcsr04.ino) | لا تحتاج | 164 |
| مسافة بالليزر VL53L0X | [vl53](02-light/vl53/vl53.ino) | VL53L0X (Pololu) | 165 |
| رادار الحركة RCWL-0516 | [rcwl](02-light/rcwl/rcwl.ino) | لا تحتاج | 166 |
| حساس الاهتزاز SW-420 | [sw420](02-light/sw420/sw420.ino) | لا تحتاج | 167 |
| حساس الميلان SW-520D | [tilt](02-light/tilt/tilt.ino) | لا تحتاج | 168 |
| حساس الباب Reed Switch | [reed](02-light/reed/reed.ino) | لا تحتاج | 169 |
| حساس المغناطيس Hall A3144 | [hall](02-light/hall/hall.ino) | لا تحتاج | 170 |
| التسارع والدوران MPU6050 | [mpu](02-light/mpu/mpu.ino) | Adafruit MPU6050 | 171 |
| حساس التسارع ADXL345 | [adxl](02-light/adxl/adxl.ino) | Adafruit ADXL345 | 172 |
| حساس الصوت KY-038 | [sound](02-light/sound/sound.ino) | لا تحتاج | 173 |

## 3. حرارة ورطوبة وضغط

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| حرارة تناظرية LM35 | [lm35](03-temp/lm35/lm35.ino) | لا تحتاج | 175 |
| الثرمستور NTC 10k | [ntc](03-temp/ntc/ntc.ino) | لا تحتاج | 176 |
| حرارة ورطوبة DHT11 | [dht11](03-temp/dht11/dht11.ino) | DHT sensor library (Adafruit) | 177 |
| الأخ الأدق DHT22 | [dht22](03-temp/dht22/dht22.ino) | DHT sensor library (Adafruit) | 178 |
| حرارة السوائل DS18B20 | [ds18b20](03-temp/ds18b20/ds18b20.ino) | OneWire + DallasTemperature | 179 |
| حرارة ورطوبة I2C AHT20 | [aht20](03-temp/aht20/aht20.ino) | Adafruit AHTX0 | 180 |
| الضغط الجوي BMP280 | [bmp280](03-temp/bmp280/bmp280.ino) | Adafruit BMP280 | 181 |
| الحرارة العالية MAX6675 + K | [max6675](03-temp/max6675/max6675.ino) | MAX6675 library (Adafruit) | 182 |

## 4. غازات وماء وتربة

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| دخان وغاز MQ-2 | [mq2](04-env/mq2/mq2.ino) | لا تحتاج | 184 |
| جودة الهواء MQ-135 | [mq135](04-env/mq135/mq135.ino) | لا تحتاج | 185 |
| رطوبة التربة Soil Moisture | [soil](04-env/soil/soil.ino) | لا تحتاج | 186 |
| مستوى الماء Water Level | [water](04-env/water/water.ino) | لا تحتاج | 187 |
| حساس المطر Rain Sensor | [rain](04-env/rain/rain.ino) | لا تحتاج | 188 |
| تدفق الماء YF-S201 | [flow](04-env/flow/flow.ino) | لا تحتاج | 189 |
| نقاوة الماء TDS Meter | [tds](04-env/tds/tds.ino) | لا تحتاج | 190 |
| عكارة الماء Turbidity | [turbidity](04-env/turbidity/turbidity.ino) | لا تحتاج | 191 |
| حموضة السوائل pH PH-4502C | [ph](04-env/ph/ph.ino) | لا تحتاج | 192 |

## 5. وزن وقوة وكهرباء

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| الميزان HX711 + Load Cell | [hx711](05-force/hx711/hx711.ino) | HX711 Arduino Library (Bogdan Necula) | 194 |
| حساس الضغط FSR402 | [fsr](05-force/fsr/fsr.ino) | لا تحتاج | 195 |
| حساس الانثناء Flex Sensor | [flex](05-force/flex/flex.ino) | لا تحتاج | 196 |
| قياس التيار ACS712 | [acs712](05-force/acs712/acs712.ino) | لا تحتاج | 197 |
| قياس الفولتية Voltage Sensor | [vdiv](05-force/vdiv/vdiv.ino) | لا تحتاج | 198 |
| تيار وفولتية وقدرة INA219 | [ina219](05-force/ina219/ina219.ino) | Adafruit INA219 | 199 |

## 6. حساسات طبية

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| الأوكسجين والنبض MAX30102 | [max30102](06-med/max30102/max30102.ino) | SparkFun MAX3010x | 201 |
| نبض القلب Pulse Sensor | [pulse](06-med/pulse/pulse.ino) | لا تحتاج | 202 |
| تخطيط القلب ECG AD8232 | [ad8232](06-med/ad8232/ad8232.ino) | لا تحتاج | 203 |
| حرارة بلا لمس MLX90614 | [mlx](06-med/mlx/mlx.ino) | Adafruit MLX90614 | 204 |
| نشاط العضلات EMG Sensor | [emg](06-med/emg/emg.ino) | لا تحتاج | 205 |
| ضغط الهواء MPS20N0040D | [airp](06-med/airp/airp.ino) | HX711 Arduino Library (Bogdan Necula) | 206 |
| موصلية الجلد GSR | [gsr](06-med/gsr/gsr.ino) | لا تحتاج | 207 |

## 7. هوية واتصال

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| قارئ البطاقة RFID RC522 | [rfid](07-comm/rfid/rfid.ino) | MFRC522 | 209 |
| بصمة الإصبع AS608 / R307 | [finger](07-comm/finger/finger.ino) | Adafruit Fingerprint | 210 |
| تحديد الموقع GPS NEO-6M | [gps](07-comm/gps/gps.ino) | TinyGPSPlus | 211 |
| بلوتوث HC-05 | [hc05](07-comm/hc05/hc05.ino) | لا تحتاج | 212 |
| لاسلكي بين لوحتين nRF24L01 | [nrf](07-comm/nrf/nrf.ino) | RF24 (TMRh20) | 213 |
| الساعة DS3231 | [rtc](07-comm/rtc/rtc.ino) | RTClib (Adafruit) | 214 |
| التخزين SD Card | [sd](07-comm/sd/sd.ino) | لا تحتاج | 215 |

## 8. شاشات العرض

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| شاشة سطرين LCD 16x2 I2C | [lcd](08-out/lcd/lcd.ino) | LiquidCrystal I2C | 217 |
| شاشة الرسم OLED SSD1306 | [oled](08-out/oled/oled.ino) | Adafruit SSD1306 + GFX | 218 |
| أرقام كبيرة TM1637 | [tm1637](08-out/tm1637/tm1637.ino) | TM1637 (Avishay Orpaz) | 219 |
| شاشة اللمس Nextion HMI | [nextion](08-out/nextion/nextion.ino) | لا تحتاج | 220 |

## 9. المحركات والسيطرة

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| محرك الزاوية Servo SG90 | [servo](09-motor/servo/servo.ino) | لا تحتاج | 222 |
| سيرفو يدور 360 Continuous Servo | [contservo](09-motor/contservo/contservo.ino) | Servo | 223 |
| 16 سيرفو بطرفين PCA9685 | [pca9685](09-motor/pca9685/pca9685.ino) | Adafruit PWM Servo Driver | 224 |
| محرك DC L298N | [l298n](09-motor/l298n/l298n.ino) | لا تحتاج | 225 |
| درايفر صغير لمحركين L9110S | [l9110](09-motor/l9110/l9110.ino) | لا تحتاج | 226 |
| شريحة درايفر على لوحة التجارب L293D | [l293d](09-motor/l293d/l293d.ino) | لا تحتاج | 227 |
| درايفر أكفأ من L298N TB6612FNG | [tb6612](09-motor/tb6612/tb6612.ino) | لا تحتاج | 228 |
| درايفر المحركات الكبيرة BTS7960 / IBT-2 | [bts7960](09-motor/bts7960/bts7960.ino) | لا تحتاج | 229 |
| محرك يحسب سرعته DC Motor + Encoder | [encmotor](09-motor/encmotor/encmotor.ino) | لا تحتاج | 230 |
| تثبيت السرعة PID + Encoder | [pid](09-motor/pid/pid.ino) | لا تحتاج | 231 |
| محرك الخطوات 28BYJ-48 | [stepper](09-motor/stepper/stepper.ino) | لا تحتاج | 232 |
| محرك خطوات دقيق NEMA17 + A4988 | [nema17](09-motor/nema17/nema17.ino) | AccelStepper | 233 |
| محرك خطوات بلا صوت TMC2209 | [tmc2209](09-motor/tmc2209/tmc2209.ino) | AccelStepper | 234 |
| محرك بلا فرش BLDC + ESC | [esc](09-motor/esc/esc.ino) | Servo | 235 |
| الريليه Relay Module | [relay](09-motor/relay/relay.ino) | لا تحتاج | 236 |
| مضخة ماء بموسفت Pump + IRF520 | [pump](09-motor/pump/pump.ino) | لا تحتاج | 237 |
| قفل كهربائي Solenoid Lock 12V | [lock](09-motor/lock/lock.ino) | لا تحتاج | 238 |

## 10. واي فاي مع ESP32

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| الاتصال بالشبكة WiFi | [wifi](10-esp/wifi/wifi.ino) | لا تحتاج | 248 |
| ليد من الهاتف Web Server | [web_led](10-esp/web_led/web_led.ino) | لا تحتاج | 249 |
| قراءة حساس على الويب Live Reading | [web_sensor](10-esp/web_sensor/web_sensor.ino) | لا تحتاج | 250 |
| اللمس الداخلي touchRead | [esp_touch](10-esp/esp_touch/esp_touch.ino) | لا تحتاج | 251 |
| توفير البطارية Deep Sleep | [sleep](10-esp/sleep/sleep.ino) | لا تحتاج | 252 |

## الأساسيات

- [basics_structure](00-basics/basics_structure/basics_structure.ino): هيكل البرنامج
- [basics_logic](00-basics/basics_logic/basics_logic.ino): الشروط والتكرار في برنامج كامل
- [basics_i2c_scanner](00-basics/basics_i2c_scanner/basics_i2c_scanner.ino): يبحث عن عنوان أي حساس I2C
- [basics_millis](00-basics/basics_millis/basics_millis.ino): مهمتان معًا بلا delay
- [migrate](00-basics/migrate/migrate.ino): كود القفل نفسه، لكن بـ millis
