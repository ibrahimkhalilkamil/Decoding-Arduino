# الأكواد حسب فصول الكتاب

كل مجلد هو كود جاهز. نزله وافتح ملف `.ino` ببرنامج Arduino IDE.

## 1. البداية

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| أول برنامج Blink | [blink](01-start/blink/blink.ino) | ما يحتاج | 137 |
| الزر يشغل الليد | [button](01-start/button/button.ino) | ما يحتاج | 138 |
| المقاومة المتغيرة Potentiometer | [pot](01-start/pot/pot.ino) | ما يحتاج | 139 |
| تخفيت الضوء PWM | [fade](01-start/fade/fade.ino) | ما يحتاج | 140 |
| ليد الألوان RGB | [rgb](01-start/rgb/rgb.ino) | ما يحتاج | 141 |
| البزر Buzzer | [buzzer](01-start/buzzer/buzzer.ino) | ما يحتاج | 142 |
| شريط ملون WS2812B | [ws2812](01-start/ws2812/ws2812.ino) | Adafruit NeoPixel | 143 |
| عصا التحكم Joystick | [joystick](01-start/joystick/joystick.ino) | ما يحتاج | 144 |
| لوحة الأرقام Keypad 4x4 | [keypad](01-start/keypad/keypad.ino) | Keypad (Mark Stanley) | 145 |
| المفتاح الدوار KY-040 Encoder | [encoder](01-start/encoder/encoder.ino) | ما يحتاج | 146 |
| اللمس TTP223 | [touch](01-start/touch/touch.ino) | ما يحتاج | 147 |

## 2. ضوء، مسافة، حركة

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| حساس الضوء LDR | [ldr](02-light/ldr/ldr.ino) | ما يحتاج | 149 |
| شدة الإضاءة BH1750 | [bh1750](02-light/bh1750/bh1750.ino) | BH1750 (Christopher Laws) | 150 |
| كاشف العوائق IR Obstacle | [ir_obs](02-light/ir_obs/ir_obs.ino) | ما يحتاج | 151 |
| تتبع الخط TCRT5000 | [tcrt](02-light/tcrt/tcrt.ino) | ما يحتاج | 152 |
| كاشف اللهب Flame Sensor | [flame](02-light/flame/flame.ino) | ما يحتاج | 153 |
| كاشف الحركة PIR HC-SR501 | [pir](02-light/pir/pir.ino) | ما يحتاج | 154 |
| استقبال الريموت VS1838B | [irremote](02-light/irremote/irremote.ino) | IRremote (4 وفوك) | 155 |
| حساس الألوان TCS34725 | [tcs](02-light/tcs/tcs.ino) | Adafruit TCS34725 | 156 |
| حساس المسافة HC-SR04 | [hcsr04](02-light/hcsr04/hcsr04.ino) | ما يحتاج | 157 |
| مسافة بالليزر VL53L0X | [vl53](02-light/vl53/vl53.ino) | VL53L0X (Pololu) | 158 |
| رادار الحركة RCWL-0516 | [rcwl](02-light/rcwl/rcwl.ino) | ما يحتاج | 159 |
| حساس الاهتزاز SW-420 | [sw420](02-light/sw420/sw420.ino) | ما يحتاج | 160 |
| حساس الميلان SW-520D | [tilt](02-light/tilt/tilt.ino) | ما يحتاج | 161 |
| حساس الباب Reed Switch | [reed](02-light/reed/reed.ino) | ما يحتاج | 162 |
| حساس المغناطيس Hall A3144 | [hall](02-light/hall/hall.ino) | ما يحتاج | 163 |
| التسارع والدوران MPU6050 | [mpu](02-light/mpu/mpu.ino) | Adafruit MPU6050 | 164 |
| حساس التسارع ADXL345 | [adxl](02-light/adxl/adxl.ino) | Adafruit ADXL345 | 165 |
| حساس الصوت KY-038 | [sound](02-light/sound/sound.ino) | ما يحتاج | 166 |

## 3. حرارة ورطوبة وضغط

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| حرارة تناظرية LM35 | [lm35](03-temp/lm35/lm35.ino) | ما يحتاج | 168 |
| الثرمستور NTC 10k | [ntc](03-temp/ntc/ntc.ino) | ما يحتاج | 169 |
| حرارة ورطوبة DHT11 | [dht11](03-temp/dht11/dht11.ino) | DHT sensor library (Adafruit) | 170 |
| الأخ الأدق DHT22 | [dht22](03-temp/dht22/dht22.ino) | DHT sensor library (Adafruit) | 171 |
| حرارة السوائل DS18B20 | [ds18b20](03-temp/ds18b20/ds18b20.ino) | OneWire + DallasTemperature | 172 |
| حرارة ورطوبة I2C AHT20 | [aht20](03-temp/aht20/aht20.ino) | Adafruit AHTX0 | 173 |
| الضغط الجوي BMP280 | [bmp280](03-temp/bmp280/bmp280.ino) | Adafruit BMP280 | 174 |
| الحرارة العالية MAX6675 + K | [max6675](03-temp/max6675/max6675.ino) | MAX6675 library (Adafruit) | 175 |

## 4. غازات وماء وتربة

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| دخان وغاز MQ-2 | [mq2](04-env/mq2/mq2.ino) | ما يحتاج | 177 |
| جودة الهواء MQ-135 | [mq135](04-env/mq135/mq135.ino) | ما يحتاج | 178 |
| رطوبة التربة Soil Moisture | [soil](04-env/soil/soil.ino) | ما يحتاج | 179 |
| مستوى الماء Water Level | [water](04-env/water/water.ino) | ما يحتاج | 180 |
| حساس المطر Rain Sensor | [rain](04-env/rain/rain.ino) | ما يحتاج | 181 |
| تدفق الماء YF-S201 | [flow](04-env/flow/flow.ino) | ما يحتاج | 182 |
| نقاوة الماء TDS Meter | [tds](04-env/tds/tds.ino) | ما يحتاج | 183 |
| عكارة الماء Turbidity | [turbidity](04-env/turbidity/turbidity.ino) | ما يحتاج | 184 |
| حموضة السوائل pH PH-4502C | [ph](04-env/ph/ph.ino) | ما يحتاج | 185 |

## 5. وزن وقوة وكهرباء

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| الميزان HX711 + Load Cell | [hx711](05-force/hx711/hx711.ino) | HX711 Arduino Library (Bogdan Necula) | 187 |
| حساس الضغط FSR402 | [fsr](05-force/fsr/fsr.ino) | ما يحتاج | 188 |
| حساس الانثناء Flex Sensor | [flex](05-force/flex/flex.ino) | ما يحتاج | 189 |
| قياس التيار ACS712 | [acs712](05-force/acs712/acs712.ino) | ما يحتاج | 190 |
| قياس الفولتية Voltage Sensor | [vdiv](05-force/vdiv/vdiv.ino) | ما يحتاج | 191 |
| تيار وفولتية وقدرة INA219 | [ina219](05-force/ina219/ina219.ino) | Adafruit INA219 | 192 |

## 6. حساسات طبية

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| الأوكسجين والنبض MAX30102 | [max30102](06-med/max30102/max30102.ino) | SparkFun MAX3010x | 194 |
| نبض القلب Pulse Sensor | [pulse](06-med/pulse/pulse.ino) | ما يحتاج | 195 |
| تخطيط القلب ECG AD8232 | [ad8232](06-med/ad8232/ad8232.ino) | ما يحتاج | 196 |
| حرارة بدون لمس MLX90614 | [mlx](06-med/mlx/mlx.ino) | Adafruit MLX90614 | 197 |
| نشاط العضلات EMG Sensor | [emg](06-med/emg/emg.ino) | ما يحتاج | 198 |
| ضغط الهواء MPS20N0040D | [airp](06-med/airp/airp.ino) | HX711 Arduino Library (Bogdan Necula) | 199 |
| موصلية الجلد GSR | [gsr](06-med/gsr/gsr.ino) | ما يحتاج | 200 |

## 7. هوية واتصال

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| قارئ الكارت RFID RC522 | [rfid](07-comm/rfid/rfid.ino) | MFRC522 | 202 |
| بصمة الإصبع AS608 / R307 | [finger](07-comm/finger/finger.ino) | Adafruit Fingerprint | 203 |
| تحديد الموقع GPS NEO-6M | [gps](07-comm/gps/gps.ino) | TinyGPSPlus | 204 |
| بلوتوث HC-05 | [hc05](07-comm/hc05/hc05.ino) | ما يحتاج | 205 |
| لاسلكي بين بوردين nRF24L01 | [nrf](07-comm/nrf/nrf.ino) | RF24 (TMRh20) | 206 |
| الساعة DS3231 | [rtc](07-comm/rtc/rtc.ino) | RTClib (Adafruit) | 207 |
| التخزين SD Card | [sd](07-comm/sd/sd.ino) | ما يحتاج | 208 |

## 8. شاشات العرض

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| شاشة سطرين LCD 16x2 I2C | [lcd](08-out/lcd/lcd.ino) | LiquidCrystal I2C | 210 |
| شاشة الرسم OLED SSD1306 | [oled](08-out/oled/oled.ino) | Adafruit SSD1306 + GFX | 211 |
| أرقام كبيرة TM1637 | [tm1637](08-out/tm1637/tm1637.ino) | TM1637 (Avishay Orpaz) | 212 |
| شاشة اللمس Nextion HMI | [nextion](08-out/nextion/nextion.ino) | ما يحتاج | 213 |

## 9. المحركات والسيطرة

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| محرك الزاوية Servo SG90 | [servo](09-motor/servo/servo.ino) | ما يحتاج | 215 |
| سيرفو يدور 360 Continuous Servo | [contservo](09-motor/contservo/contservo.ino) | Servo | 216 |
| 16 سيرفو ببنين PCA9685 | [pca9685](09-motor/pca9685/pca9685.ino) | Adafruit PWM Servo Driver | 217 |
| محرك DC L298N | [l298n](09-motor/l298n/l298n.ino) | ما يحتاج | 218 |
| درايفر صغير لمحركين L9110S | [l9110](09-motor/l9110/l9110.ino) | ما يحتاج | 219 |
| شريحة درايفر عالبريدبورد L293D | [l293d](09-motor/l293d/l293d.ino) | ما يحتاج | 220 |
| درايفر أكفأ من L298N TB6612FNG | [tb6612](09-motor/tb6612/tb6612.ino) | ما يحتاج | 221 |
| درايفر المحركات الكبيرة BTS7960 / IBT-2 | [bts7960](09-motor/bts7960/bts7960.ino) | ما يحتاج | 222 |
| محرك يحسب سرعته DC Motor + Encoder | [encmotor](09-motor/encmotor/encmotor.ino) | ما يحتاج | 223 |
| تثبيت السرعة PID + Encoder | [pid](09-motor/pid/pid.ino) | ما يحتاج | 224 |
| محرك الخطوات 28BYJ-48 | [stepper](09-motor/stepper/stepper.ino) | ما يحتاج | 225 |
| محرك خطوات دقيق NEMA17 + A4988 | [nema17](09-motor/nema17/nema17.ino) | AccelStepper | 226 |
| محرك خطوات بلا صوت TMC2209 | [tmc2209](09-motor/tmc2209/tmc2209.ino) | AccelStepper | 227 |
| محرك بدون فرش BLDC + ESC | [esc](09-motor/esc/esc.ino) | Servo | 228 |
| الريلاي Relay Module | [relay](09-motor/relay/relay.ino) | ما يحتاج | 229 |
| مضخة ماء بموسفت Pump + IRF520 | [pump](09-motor/pump/pump.ino) | ما يحتاج | 230 |
| قفل كهربائي Solenoid Lock 12V | [lock](09-motor/lock/lock.ino) | ما يحتاج | 231 |

## 10. واي فاي ويه ESP32

| القطعة | الكود | المكتبة | صفحة |
|---|---|---|---|
| الاتصال بالشبكة WiFi | [wifi](10-esp/wifi/wifi.ino) | ما يحتاج | 241 |
| ليد من الموبايل Web Server | [web_led](10-esp/web_led/web_led.ino) | ما يحتاج | 242 |
| قراءة حساس عالويب Live Reading | [web_sensor](10-esp/web_sensor/web_sensor.ino) | ما يحتاج | 243 |
| اللمس الداخلي touchRead | [esp_touch](10-esp/esp_touch/esp_touch.ino) | ما يحتاج | 244 |
| توفير البطارية Deep Sleep | [sleep](10-esp/sleep/sleep.ino) | ما يحتاج | 245 |

## الأساسيات

- [basics_structure](00-basics/basics_structure/basics_structure.ino): هيكل البرنامج
- [basics_logic](00-basics/basics_logic/basics_logic.ino): الشروط والتكرار، ببرنامج كامل يشتغل
- [basics_i2c_scanner](00-basics/basics_i2c_scanner/basics_i2c_scanner.ino): يدور على عنوان أي حساس I2C
- [basics_millis](00-basics/basics_millis/basics_millis.ino): شغلتين سوه بدون delay
- [migrate](00-basics/migrate/migrate.ino): نفس كود القفل، بس بـ millis
