# Decoding Arduino

أكواد كتاب **رحلة إلى عالم الأنظمة الذكية**، المهندس إبراهيم خليل كامل.

هنا كل كود ورد في الكتاب، كي لا تكتبه بيدك من الورقة: 92 كودًا للحساسات والمحركات والشاشات، و17 مشروعًا كاملًا.

**تصفح الأكواد من الهاتف:** https://ibrahimkhalilkamil.github.io/Decoding-Arduino/

في كل صفحة كود من الكتاب رمز QR يفتح كودها مباشرة.

## كيف تستخدمه

1. اضغط الزر الأخضر **Code** ثم **Download ZIP**، وفك ضغط الملف.
2. افتح المجلد الذي تريده، وافتح ملف `.ino` في برنامج Arduino IDE. لا تغيّر اسم المجلد، لأن البرنامج يشترط أن يطابق اسم الملف.
3. إذا احتاج الكود إلى مكتبة، فثبّتها من Library Manager.
4. اربط القطعة حسب المخطط في الكتاب، واختر اللوحة والمنفذ، ثم ارفع.

## المحتوى

- [sketches](sketches): أكواد القطع، مرتبة مثل فصول الكتاب ومعها رقم الصفحة.
- [projects](projects): المشاريع، وفي كل مجلد جدول الربط وخطوات التشغيل.

## المشاريع

### طبية

| المشروع | اللوحة | صفحة |
|---|---|---|
| [مقياس النبض والأوكسجين](projects/oximeter) | Arduino UNO R3 | 254 |
| [جهاز تخطيط القلب](projects/ecg) | Arduino UNO R4 WiFi | 259 |
| [محفز عضلات مع مراقبة](projects/ems) | Arduino Mega 2560 | 271 |
| [جهاز كفاءة الرئة](projects/spiro) | Arduino Nano | 281 |
| [جهاز شفط سوائل](projects/suction) | Arduino UNO R3 | 287 |
| [جهاز طرد مركزي](projects/centrifuge) | Arduino UNO R3 | 293 |
| [حاضنة تعليمية](projects/incubator) | Arduino UNO R3 | 301 |

### محركات وسيطرة

| المشروع | اللوحة | صفحة |
|---|---|---|
| [ري تلقائي](projects/irrigation) | Arduino UNO R3 | 308 |
| [قفل باب برقم سري](projects/doorlock) | Arduino UNO R3 | 313 |
| [رادار مصغر](projects/radar) | Arduino UNO R3 | 318 |
| [محرك يثبت سرعته](projects/pidpot) | Arduino UNO R3 | 323 |
| [روبوت يتوازن ذاتيًا](projects/balance) | Arduino UNO R3 | 328 |

### قياس وأنظمة

| المشروع | اللوحة | صفحة |
|---|---|---|
| [إشارة مرور بعداد](projects/traffic) | Arduino UNO R3 | 334 |
| [مساعد ركن السيارة](projects/parking) | Arduino UNO R3 | 338 |
| [ميزان مع معايرة](projects/scale) | Arduino UNO R3 | 342 |
| [مسجل بيانات بالوقت](projects/logger) | Arduino UNO R3 | 347 |
| [لوحة مراقبة بالهاتف](projects/dashboard) | ESP32 | 352 |

## قبل أن تبدأ

فُحصت الأكواد بالمترجم ولم تظهر فيها أخطاء. لكن القطعة نفسها تختلف من شركة إلى أخرى، فقد تحتاج إلى معايرة أو تغيير العنوان.

المشاريع الطبية للتعلم، وليست للتشخيص أو العلاج. وأي جهاز له أقطاب على الجسم شغّله من بطارية. أما كهرباء 220V فاتركها لشخص مختص.

وجدت خطأ؟ افتح Issue واكتب رقم الصفحة واسم الكود، أو راسلني: ibrahimkhlil975@gmail.com

## المكتبات

بهذه النسخ فُحصت الأكواد. النسخ الأحدث تعمل في الغالب.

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

اللوحات: Arduino AVR، و ESP32 نسخة 2.0.17، و UNO R4 نسخة Renesas.

## الرخصة

الأكواد برخصة MIT، يمكنك استخدامها وتعديلها مع ذكر المصدر. نص الكتاب ورسومه خارج هذه الرخصة.
