# Decoding Arduino

أكواد كتاب **رحلة إلى عالم الأنظمة الذكية**، المهندس ابراهيم خليل كامل.

هنا كل كود موجود بالكتاب، حتى ما تكتبه بإيدك من الورقة. 92 كود للحساسات والمحركات والشاشات، و 17 مشروع كامل.

**تصفح الأكواد من الموبايل:** https://ibrahimkhalilkamil.github.io/Decoding-Arduino/

كل صفحة كود بالكتاب بيها باركود، يفتح كودها مباشرة.

## شلون تستخدمه

1. اضغط الزر الأخضر **Code** وبعده **Download ZIP**، وفك الملف.
2. افتح المجلد اللي تريده، وشغل ملف `.ino` ببرنامج Arduino IDE. خلي اسم المجلد مثل ما هو، لأن البرنامج يحتاجه نفس اسم الملف.
3. إذا الكود يحتاج مكتبة، نصبها من Library Manager.
4. اربط القطعة حسب المخطط بالكتاب، واختار البورد والمنفذ، وارفع.

## شنو موجود

- [sketches](sketches): أكواد القطع، مرتبة مثل فصول الكتاب ووياها رقم الصفحة.
- [projects](projects): المشاريع، وبكل مجلد جدول الربط وخطوات التشغيل.

## المشاريع

### طبية

| المشروع | البورد | صفحة |
|---|---|---|
| [مقياس النبض والأوكسجين](projects/oximeter) | Arduino UNO R3 | 247 |
| [جهاز تخطيط القلب](projects/ecg) | Arduino UNO R4 WiFi | 252 |
| [محفز عضلات ويه مراقبة](projects/ems) | Arduino Mega 2560 | 264 |
| [جهاز كفاءة الرئة](projects/spiro) | Arduino Nano | 274 |
| [جهاز شفط سوائل](projects/suction) | Arduino UNO R3 | 280 |
| [جهاز طرد مركزي](projects/centrifuge) | Arduino UNO R3 | 286 |
| [حاضنة تعليمية](projects/incubator) | Arduino UNO R3 | 294 |

### محركات وسيطرة

| المشروع | البورد | صفحة |
|---|---|---|
| [سقي تلقائي](projects/irrigation) | Arduino UNO R3 | 301 |
| [قفل باب برقم سري](projects/doorlock) | Arduino UNO R3 | 306 |
| [رادار مصغر](projects/radar) | Arduino UNO R3 | 311 |
| [محرك يثبت سرعته](projects/pidpot) | Arduino UNO R3 | 316 |
| [روبوت يتوازن وحده](projects/balance) | Arduino UNO R3 | 321 |

### قياس وأنظمة

| المشروع | البورد | صفحة |
|---|---|---|
| [إشارة مرور بعداد](projects/traffic) | Arduino UNO R3 | 327 |
| [مساعد ركن السيارة](projects/parking) | Arduino UNO R3 | 331 |
| [ميزان ويه معايرة](projects/scale) | Arduino UNO R3 | 335 |
| [مسجل بيانات بالوقت](projects/logger) | Arduino UNO R3 | 340 |
| [لوحة مراقبة بالموبايل](projects/dashboard) | ESP32 | 345 |

## قبل ما تبدي

الأكواد انفحصت بالمترجم وطلعت بدون أخطاء. بس القطعة نفسها تختلف من شركة لشركة، فممكن تحتاج معايرة أو تغير عنوان.

المشاريع الطبية للتعلم، مو للتشخيص ولا للعلاج. وأي جهاز بيه أقطاب على الجسم شغله من بطارية. أما كهرباء 220V فخليها لشخص مختص.

لكيت غلط؟ افتح Issue واكتب رقم الصفحة واسم الكود، أو راسلني: ibrahimkhlil975@gmail.com

## المكتبات

هاي النسخ اللي انفحصت عليها الأكواد. نسخ أحدث أغلب الوقت تمشي.

| المكتبة | النسخة |
|---|---|
| AccelStepper | 1.64 |
| Adafruit Fingerprint Sensor Library | 2.1.4 |
| Adafruit GFX Library | 2.0.1 |
| Adafruit MLX90614 Library | 2.1.7 |
| Adafruit PWM Servo Driver Library | 3.0.3 |
| Adafruit ADXL345 | 1.3.4 |
| Adafruit AHTX0 | 2.0.6 |
| Adafruit BMP280 Library | 3.0.0 |
| Adafruit BusIO | 1.17.4 |
| Adafruit INA219 | 1.2.3 |
| Adafruit MPU6050 | 2.2.9 |
| Adafruit NeoPixel | 1.16.0 |
| Adafruit Unified Sensor | 1.2.0 |
| Adafruit SSD1306 | 2.5.18 |
| Adafruit TCS34725 | 1.4.4 |
| IRremote | 5.0.0 |
| MAX30100lib | 1.2.1 |
| DallasTemperature | 4.1.0 |
| BH1750 | 1.3.0 |
| DHT sensor library | 1.4.7 |
| HX711 Arduino Library | 0.7.5 |
| Keypad | 3.1.1 |
| LiquidCrystal | 1.0.7 |
| LiquidCrystal_I2C | 1.1.4 |
| MAX6675 library | 1.1.2 |
| OneWire | 2.3.8 |
| RF24 | 1.6.2 |
| MFRC522 | 1.4.12 |
| RTClib | 2.1.4 |
| SD | 1.3.0 |
| Servo | 1.3.0 |
| SparkFun MAX3010x Pulse and Proximity Sensor Library | 1.1.2 |
| Stepper | 1.1.3 |
| TinyGPSPlus | 1.1.0 |
| TM1637 | 1.2.0 |
| VL53L0X | 1.3.1 |

البوردات: Arduino AVR، و ESP32 نسخة 2.0.17، و UNO R4 نسخة Renesas.

## الرخصة

الأكواد برخصة MIT، تكدر تستخدمها وتعدلها وتذكر المصدر. نص الكتاب ورسومه مو ضمن الرخصة.
