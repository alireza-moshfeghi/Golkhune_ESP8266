#include <ESP8266WiFi.h>
#include <ESPAsyncWebServer.h>
#include <DateTime.h>
#include <EEPROM.h>
#include <DHT.h>
#include <FS.h>

#define HEATER 5
#define COOLER 4
#define FOG_MAKER 0
#define FAN 2
#define BULB 14
#define WATER_PUMP 12
#define SENSOR 13
#define PHOTOCELL A0
#define BUZZER 15

AsyncWebServer server(80);
DHT dht(SENSOR, DHT22);

String AP_name = "";
String AP_pass = "";
bool heater = false;
bool cooler = false;
bool fog_maker = false;
bool fan = false;
bool bulb = false;
bool water_pump = false;
bool period = false;
bool ap_change = false;
bool dark_mode = false;
int temperature = 0;
int humidity = 0;
short brightness = 0;
short uptime = 0;
short min_temperature = 300;
short max_temperature = -50;
short min_humidity = 100;
short max_humidity = 0;
short old_min_temperature = 300;
short old_max_temperature = -50;
short old_min_humidity = 100;
short old_max_humidity = 0;
short old_hour = 0;
String set_min_temperature = "0";
String set_max_temperature = "0";
String set_min_humidity = "0";
String set_max_humidity = "0";
String delay_time = "";
String error_time = "3600";
String scale = "";
short heater_timer = -1;
short cooler_timer = -1;
short fog_maker_timer = -1;
short fan_timer = -1;
short heater_error = 0;
short cooler_error = 0;
short fog_maker_error = 0;
short fan_error = 0;
String language = "";
bool buzzer = true;

String processor(const String& var) {
  if (var == "THEME")
    if (dark_mode)
      return "dark";
    else
      return "light";
  else if (var == "THEME-COLOR")
    if (dark_mode)
      return "#1a344d";
    else
      return "#66cdaa";
  return String();
}

void setup() {
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, HIGH);
  delay(150);
  digitalWrite(BUZZER, LOW);
  delay(200);
  digitalWrite(BUZZER, HIGH);
  delay(150);
  digitalWrite(BUZZER, LOW);
  delay(200);
  Serial.begin(9600);
  EEPROM.begin(512);
  Eeprom_read();
  WiFi.softAP(AP_name, AP_pass);
  DateTime.begin();
  SPIFFS.begin();
  dht.begin();
  pinMode(HEATER, OUTPUT);
  pinMode(COOLER, OUTPUT);
  pinMode(FOG_MAKER, OUTPUT);
  pinMode(FAN, OUTPUT);
  pinMode(BULB, OUTPUT);
  pinMode(WATER_PUMP, OUTPUT);
  pinMode(PHOTOCELL, INPUT);
  digitalWrite(HEATER, HIGH);
  digitalWrite(COOLER, HIGH);
  digitalWrite(FOG_MAKER, HIGH);
  digitalWrite(FAN, HIGH);
  digitalWrite(BULB, HIGH);
  digitalWrite(WATER_PUMP, HIGH);

  server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (request->hasParam("lang")) {
      language = request->getParam("lang")->value();
      Eeprom_write();
    }
    if (language == "pr")
      request->send(SPIFFS, "/pr/status.html", String(), false, processor);
    else if (language == "en")
      request->send(SPIFFS, "/en/status.html", String(), false, processor);
    else if (language == "ar")
      request->send(SPIFFS, "/ar/status.html", String(), false, processor);
    else if (language == "fr")
      request->send(SPIFFS, "/fr/status.html", String(), false, processor);
    else if (language == "ge")
      request->send(SPIFFS, "/ge/status.html", String(), false, processor);
    else if (language == "jp")
      request->send(SPIFFS, "/jp/status.html", String(), false, processor);
    else if (language == "ru")
      request->send(SPIFFS, "/ru/status.html", String(), false, processor);
    else if (language == "tr")
      request->send(SPIFFS, "/tr/status.html", String(), false, processor);
    else if (language == "sp")
      request->send(SPIFFS, "/sp/status.html", String(), false, processor);
    else if (language == "ch")
      request->send(SPIFFS, "/ch/status.html", String(), false, processor);
    else
      request->send(SPIFFS, "/language.html", String(), false, processor);
  });

  server.on("/output", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (language == "pr")
      request->send(SPIFFS, "/pr/output.html", String(), false, processor);
    else if (language == "en")
      request->send(SPIFFS, "/en/output.html", String(), false, processor);
    else if (language == "ar")
      request->send(SPIFFS, "/ar/output.html", String(), false, processor);
    else if (language == "fr")
      request->send(SPIFFS, "/fr/output.html", String(), false, processor);
    else if (language == "ge")
      request->send(SPIFFS, "/ge/output.html", String(), false, processor);
    else if (language == "jp")
      request->send(SPIFFS, "/jp/output.html", String(), false, processor);
    else if (language == "ru")
      request->send(SPIFFS, "/ru/output.html", String(), false, processor);
    else if (language == "tr")
      request->send(SPIFFS, "/tr/output.html", String(), false, processor);
    else if (language == "sp")
      request->send(SPIFFS, "/sp/output.html", String(), false, processor);
    else if (language == "ch")
      request->send(SPIFFS, "/ch/output.html", String(), false, processor);
    else
      request->send(SPIFFS, "/language.html", String(), false, processor);
  });

  server.on("/control", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (language == "pr")
      request->send(SPIFFS, "/pr/control.html", String(), false, processor);
    else if (language == "en")
      request->send(SPIFFS, "/en/control.html", String(), false, processor);
    else if (language == "ar")
      request->send(SPIFFS, "/ar/control.html", String(), false, processor);
    else if (language == "fr")
      request->send(SPIFFS, "/fr/control.html", String(), false, processor);
    else if (language == "ge")
      request->send(SPIFFS, "/ge/control.html", String(), false, processor);
    else if (language == "jp")
      request->send(SPIFFS, "/jp/control.html", String(), false, processor);
    else if (language == "ru")
      request->send(SPIFFS, "/ru/control.html", String(), false, processor);
    else if (language == "tr")
      request->send(SPIFFS, "/tr/control.html", String(), false, processor);
    else if (language == "sp")
      request->send(SPIFFS, "/sp/control.html", String(), false, processor);
    else if (language == "ch")
      request->send(SPIFFS, "/ch/control.html", String(), false, processor);
    else
      request->send(SPIFFS, "/language.html", String(), false, processor);
  });

  server.on("/settings", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (request->hasParam("ap_name") && request->hasParam("ap_pass") && request->hasParam("min_temperature") && request->hasParam("max_temperature") && request->hasParam("min_humidity") && request->hasParam("max_humidity") && request->hasParam("delay_time") && request->hasParam("scale")) {
      if (language == "pr") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("نام وای فای نمی تواند خالی باشد.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("حداکثر طول نام شبکه ۱۶ نویسه می باشد.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("حداکثر طول کلمه عبور ۱۶ نویسه می باشد.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("حداقل طول کلمه عبور ۸ نویسه می باشد.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("حداقل دما نمی تواند خالی باشد.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("حداکثر دما نمی تواند خالی باشد.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("حداقل دما نمی تواند از حداکثر دما بیشتر باشد.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("حداقل دما نمی تواند از ۳۰۰ درجه بیشتر باشد.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("حداکثر دما نمی تواند از ۳۰۰ درجه بیشتر باشد.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("حداقل دما نمی تواند از ۵۰- درجه کمتر باشد.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("حداکثر دما نمی تواند از ۵۰- درجه کمتر باشد.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("حداقل رطوبت نمی تواند خالی باشد.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("حداکثر رطوبت نمی تواند خالی باشد.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("حداقل طوبت نمی تواند از حداکثر رطوبت بیشتر باشد.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("حداقل رطوبت نمی تواند از ۱۰۰ درجه بیشتر باشد.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("حداکثر رطوبت نمی تواند از ۱۰۰ درجه بیشتر باشد.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("حداقل رطوبت نمی تواند از ۰ درجه کمتر باشد.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("حداکثر رطوبت نمی تواند از ۰ درجه کمتر باشد.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_humidity != request->getParam("min_humidity")->value() || set_max_humidity != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("تغییرات با موفقیت ذخیره شد.").c_str());
        }
      }
      if (language == "en") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("Wifi name cannot be empty.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("The maximum length of the network name is 16 characters.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("The maximum length of the password is 16 characters.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("The minimum length of the password is 8 characters.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Minimum temperature cannot be empty.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Maximum temperature cannot be empty.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("The minimum temperature cannot exceed the maximum temperature.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("The minimum temperature cannot be more than 300 degrees.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("The maximum temperature cannot exceed 300 degrees.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("Minimum temperature cannot be lower than -50 degrees.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("The maximum temperature cannot be lower than -50 degrees.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Minimum humidity cannot be empty.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Maximum humidity cannot be empty.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("The minimum temperature can be greater than the maximum humidity.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("The minimum humidity cannot be more than 100 degrees.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("The maximum humidity cannot exceed 100 degrees.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Minimum humidity cannot be less than 0 degree.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Maximum humidity cannot be lower than 0 degree.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("Changes saved successfully.").c_str());
        }
      }
      if (language == "ar") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("الاسم وای فای لا يمكن أن يكون فارغًا.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("الحد الأقصى لطول اسم الشبكة هو 16 حرفًا.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("الحد الأقصى لطول كلمة المرور هو 16 حرفًا.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("الحد الأدنى لطول كلمة المرور هو 8 أحرف.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("لا يمكن أن تكون درجة الحرارة الدنيا فارغة.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("لا يمكن أن تكون درجة الحرارة القصوى فارغة.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("لا يمكن أن تكون درجة الحرارة الدنيا أكبر من درجة الحرارة القصوى.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون درجة الحرارة الدنيا أكبر من 300 درجة.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون درجة الحرارة القصوى أكبر من 300 درجة.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون درجة الحرارة الدنيا أقل من -50 درجة.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون درجة الحرارة القصوى أقل من -50 درجة.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("لا يمكن أن تكون الرطوبة الدنيا فارغة.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("لا يمكن أن تكون الرطوبة القصوى فارغة.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("لا يمكن أن تكون الرطوبة الدنيا أكبر من الرطوبة القصوى.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون الرطوبة الدنيا أكبر من 100 درجة.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون الرطوبة القصوى أكبر من 100 درجة.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون الرطوبة الدنيا أقل من 0 درجة.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("لا يمكن أن تكون الرطوبة القصوى أقل من 0 درجة.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("تم حفظ التغييرات بنجاح.").c_str());
        }
      }
      if (language == "fr") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("Le nom du point d'accès ne peut pas être vide.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("La longueur maximale du nom du réseau est de 16 caractères.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("La longueur maximale du mot de passe est de 16 caractères.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("La longueur minimale du mot de passe est de 8 caractères.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("La température minimale ne peut pas être vide.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("La température maximale ne peut pas être vide.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("La température minimale ne peut pas être supérieure à la température maximale.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("La température minimale ne peut pas être supérieure à 300 degrés.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("La température maximale ne peut pas être supérieure à 300 degrés.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("La température minimale ne peut pas être inférieure à -50 degrés.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("La température maximale ne peut pas être inférieure à -50 degrés.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("L'humidité minimale ne peut pas être vide.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("L'humidité maximale ne peut pas être vide.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("L'humidité minimale ne peut pas être supérieure à l'humidité maximale.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("L'humidité minimale ne peut pas être supérieure à 100 %.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("L'humidité maximale ne peut pas être supérieure à 100 %.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("L'humidité minimale ne peut pas être inférieure à 0 %.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("L'humidité maximale ne peut pas être inférieure à 0 %.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("Modifications enregistrées avec succès.").c_str());
        }
      }
      if (language == "ch") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("无线接入点名称不能为空。").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("网络名称的最大长度为16个字符。").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("密码的最大长度为16个字符。").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("密码的最小长度为8个字符。").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("最低温度不能为空。").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("最高温度不能为空。").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("最低温度不能高于最高温度。").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("最低温度不能超过300度。").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("最高温度不能超过300度。").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("最低温度不能低于-50度。").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("最高温度不能低于-50度。").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("最低湿度不能为空。").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("最高湿度不能为空。").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("最低湿度不能高于最高湿度。").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("最低湿度不能超过100%。").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("最高湿度不能超过100%。").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("最低湿度不能低于0%。").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("最高湿度不能低于0%。").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("更改已成功保存。").c_str());
        }
      }
      if (language == "ge") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("Der WLAN-Name darf nicht leer sein.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("Die maximale Länge des Netzwerknamens beträgt 16 Zeichen.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("Die maximale Länge des Passworts beträgt 16 Zeichen.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("Die Mindestlänge des Passworts beträgt 8 Zeichen.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Die Mindesttemperatur darf nicht leer sein.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Die Höchsttemperatur darf nicht leer sein.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("Die Mindesttemperatur darf nicht höher als die Höchsttemperatur sein.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("Die Mindesttemperatur darf 300 Grad nicht überschreiten.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("Die Höchsttemperatur darf 300 Grad nicht überschreiten.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("Die Mindesttemperatur darf nicht unter -50 Grad liegen.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("Die Höchsttemperatur darf nicht unter -50 Grad liegen.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Die Mindestfeuchtigkeit darf nicht leer sein.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Die Höchstfeuchtigkeit darf nicht leer sein.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("Die Mindestfeuchtigkeit darf nicht höher als die Höchstfeuchtigkeit sein.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("Die Mindestfeuchtigkeit darf 100% nicht überschreiten.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("Die Höchstfeuchtigkeit darf 100% nicht überschreiten.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Die Mindestfeuchtigkeit darf nicht unter 0% liegen.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Die Höchstfeuchtigkeit darf nicht unter 0% liegen.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("Änderungen erfolgreich gespeichert.").c_str());
        }
      }
      if (language == "jp") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("ワイヤレス名が空です。").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("ネットワーク名の最大長は16文字です。").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("パスワードの最大長は16文字です。").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("パスワードの最小長は8文字です。").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("最小温度は空であってはなりません。").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("最大温度は空であってはなりません。").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("最小温度は最大温度より高くてはなりません。").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("最小温度は300度を超えてはいけません。").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("最大温度は300度を超えてはいけません。").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("最小温度は-50度未満であってはなりません。").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("最大温度は-50度未満であってはなりません。").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("最小湿度は空であってはなりません。").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("最大湿度は空であってはなりません。").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("最小湿度は最大湿度より高くてはなりません。").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("最小湿度は100%を超えてはいけません。").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("最大湿度は100%を超えてはいけません。").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("最小湿度は0%未満であってはなりません。").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("最大湿度は0%未満であってはなりません。").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("変更は正常に保存されました。").c_str());
        }
      }
      if (language == "ru") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("Имя Wi-Fi не может быть пустым.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("Максимальная длина имени сети составляет 16 символов.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("Максимальная длина пароля составляет 16 символов.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("Минимальная длина пароля составляет 8 символов.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Минимальная температура не может быть пустой.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Максимальная температура не может быть пустой.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("Минимальная температура не может быть больше максимальной температуры.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("Минимальная температура не может превышать 300 градусов.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("Максимальная температура не может превышать 300 градусов.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("Минимальная температура не может быть ниже -50 градусов.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("Максимальная температура не может быть ниже -50 градусов.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Минимальная влажность не может быть пустой.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Максимальная влажность не может быть пустой.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("Минимальная влажность не может быть выше максимальной влажности.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("Минимальная влажность не может превышать 100%.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("Максимальная влажность не может превышать 100%.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Минимальная влажность не может быть ниже 0%.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Максимальная влажность не может быть ниже 0%.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("Изменения успешно сохранены.").c_str());
        }
      }
      if (language == "sp") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("El nombre del Wi-Fi no puede estar vacío.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("La longitud máxima del nombre de la red es de 16 caracteres.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("La longitud máxima de la contraseña es de 16 caracteres.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("La longitud mínima de la contraseña es de 8 caracteres.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("La temperatura mínima no puede estar vacía.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("La temperatura máxima no puede estar vacía.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("La temperatura mínima no puede ser mayor que la temperatura máxima.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("La temperatura mínima no puede ser mayor de 300 grados.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("La temperatura máxima no puede ser mayor de 300 grados.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("La temperatura mínima no puede ser inferior a -50 grados.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("La temperatura máxima no puede ser inferior a -50 grados.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("La humedad mínima no puede estar vacía.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("La humedad máxima no puede estar vacía.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("La humedad mínima no puede ser mayor que la humedad máxima.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("La humedad mínima no puede ser mayor del 100%.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("La humedad máxima no puede ser mayor del 100%.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("La humedad mínima no puede ser inferior al 0%.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("La humedad máxima no puede ser inferior al 0%.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("Los cambios se guardaron correctamente.").c_str());
        }
      }
      if (language == "tr") {
        if (request->getParam("ap_name")->value() == "")
          request->send_P(200, "text/plain", String("Wi-Fi adı boş olamaz.").c_str());
        else if (request->getParam("ap_name")->value().length() > 16)
          request->send_P(200, "text/plain", String("Ağ adının maksimum uzunluğu 16 karakterdir.").c_str());
        else if (request->getParam("ap_pass")->value().length() > 16)
          request->send_P(200, "text/plain", String("Şifre için maksimum uzunluk 16 karakterdir.").c_str());
        else if (request->getParam("ap_pass")->value().length() < 8 && request->getParam("ap_pass")->value().length() != 0)
          request->send_P(200, "text/plain", String("Şifrenin minimum uzunluğu 8 karakterdir.").c_str());
        else if (request->getParam("min_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Minimum sıcaklık boş olamaz.").c_str());
        else if (request->getParam("max_temperature")->value() == "")
          request->send_P(200, "text/plain", String("Maksimum sıcaklık boş olamaz.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > request->getParam("max_temperature")->value().toInt())
          request->send_P(200, "text/plain", String("Minimum sıcaklık maksimum sıcaklıktan büyük olamaz.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("Minimum sıcaklık 300 dereceden fazla olamaz.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() > 300)
          request->send_P(200, "text/plain", String("Maksimum sıcaklık 300 dereceden fazla olamaz.").c_str());
        else if (request->getParam("min_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("Minimum sıcaklık -50 dereceden az olamaz.").c_str());
        else if (request->getParam("max_temperature")->value().toInt() < -50)
          request->send_P(200, "text/plain", String("Maksimum sıcaklık -50 dereceden az olamaz.").c_str());
        else if (request->getParam("min_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Minimum nem boş olamaz.").c_str());
        else if (request->getParam("max_humidity")->value() == "")
          request->send_P(200, "text/plain", String("Maksimum nem boş olamaz.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > request->getParam("max_humidity")->value().toInt())
          request->send_P(200, "text/plain", String("Minimum nem maksimum nemden büyük olamaz.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("Minimum nem %100'den fazla olamaz.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() > 100)
          request->send_P(200, "text/plain", String("Maksimum nem %100'den fazla olamaz.").c_str());
        else if (request->getParam("min_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Minimum nem %0'dan az olamaz.").c_str());
        else if (request->getParam("max_humidity")->value().toInt() < 0)
          request->send_P(200, "text/plain", String("Maksimum nem %0'dan az olamaz.").c_str());
        else {
          if (AP_name != request->getParam("ap_name")->value() || AP_pass != request->getParam("ap_pass")->value()) {
            AP_name = request->getParam("ap_name")->value();
            AP_pass = request->getParam("ap_pass")->value();
            Eeprom_write();
            ap_change = true;
          }
          if (set_min_temperature != request->getParam("min_temperature")->value() || set_max_temperature != request->getParam("max_temperature")->value()) {
            set_min_temperature = request->getParam("min_temperature")->value();
            set_max_temperature = request->getParam("max_temperature")->value();
            Eeprom_write();
          }
          if (set_min_temperature != request->getParam("min_humidity")->value() || set_max_temperature != request->getParam("max_humidity")->value()) {
            set_min_humidity = request->getParam("min_humidity")->value();
            set_max_humidity = request->getParam("max_humidity")->value();
            Eeprom_write();
          }
          if (delay_time != request->getParam("delay_time")->value()) {
            delay_time = request->getParam("delay_time")->value();
            Eeprom_write();
          }
          if (scale != request->getParam("scale")->value()) {
            scale = request->getParam("scale")->value();
            min_temperature = 300;
            max_temperature = -50;
            Eeprom_write();
          }
          request->send_P(200, "text/plain", String("Değişiklikler başarıyla kaydedildi.").c_str());
        }
      }
    }
    else
      if (language == "pr")
        request->send(SPIFFS, "/pr/settings.html", String(), false, processor);
      else if (language == "en")
        request->send(SPIFFS, "/en/settings.html", String(), false, processor);
      else if (language == "ar")
        request->send(SPIFFS, "/ar/settings.html", String(), false, processor);
      else if (language == "fr")
        request->send(SPIFFS, "/fr/settings.html", String(), false, processor);
      else if (language == "ge")
        request->send(SPIFFS, "/ge/settings.html", String(), false, processor);
      else if (language == "jp")
        request->send(SPIFFS, "/jp/settings.html", String(), false, processor);
      else if (language == "ru")
        request->send(SPIFFS, "/ru/settings.html", String(), false, processor);
      else if (language == "tr")
        request->send(SPIFFS, "/tr/settings.html", String(), false, processor);
      else if (language == "sp")
        request->send(SPIFFS, "/sp/settings.html", String(), false, processor);
      else if (language == "ch")
        request->send(SPIFFS, "/ch/settings.html", String(), false, processor);
      else
        request->send(SPIFFS, "/language.html", String(), false, processor);
  });

  server.on("/language", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/language.html", String(), false, processor);
  });

  server.on("/about", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (language == "pr")
      request->send(SPIFFS, "/pr/about.html", String(), false, processor);
    else if (language == "en")
      request->send(SPIFFS, "/en/about.html", String(), false, processor);
    else if (language == "ar")
      request->send(SPIFFS, "/ar/about.html", String(), false, processor);
    else if (language == "fr")
      request->send(SPIFFS, "/fr/about.html", String(), false, processor);
    else if (language == "ge")
      request->send(SPIFFS, "/ge/about.html", String(), false, processor);
    else if (language == "jp")
      request->send(SPIFFS, "/jp/about.html", String(), false, processor);
    else if (language == "ru")
      request->send(SPIFFS, "/ru/about.html", String(), false, processor);
    else if (language == "tr")
      request->send(SPIFFS, "/tr/about.html", String(), false, processor);
    else if (language == "sp")
      request->send(SPIFFS, "/sp/about.html", String(), false, processor);
    else if (language == "ch")
      request->send(SPIFFS, "/ch/about.html", String(), false, processor);
    else
      request->send(SPIFFS, "/language.html", String(), false, processor);
  });

  server.on("/assets/image/logo.png", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/assets/image/logo.png", "image/png");
  });

  server.on("/ap_name", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(AP_name).c_str());
  });

  server.on("/ap_pass", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(AP_pass).c_str());
  });

  server.on("/set_min_temperature", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(set_min_temperature).c_str());
  });

  server.on("/set_max_temperature", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(set_max_temperature).c_str());
  });

  server.on("/set_min_humidity", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(set_min_humidity).c_str());
  });

  server.on("/set_max_humidity", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(set_max_humidity).c_str());
  });

  server.on("/delay_time", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(delay_time).c_str());
  });

  server.on("/scale", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/plain", String(scale).c_str());
  });

  server.on("/heater", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (heater)
      request->send_P(200, "text/plain", String("on").c_str());
    else
      request->send_P(200, "text/plain", String("off").c_str());
  });

  server.on("/cooler", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (cooler)
      request->send_P(200, "text/plain", String("on").c_str());
    else
      request->send_P(200, "text/plain", String("off").c_str());
  });

  server.on("/fog_maker", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (fog_maker)
      request->send_P(200, "text/plain", String("on").c_str());
    else
      request->send_P(200, "text/plain", String("off").c_str());
  });

  server.on("/fan", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (fan)
      request->send_P(200, "text/plain", String("on").c_str());
    else
      request->send_P(200, "text/plain", String("off").c_str());
  });

  server.on("/bulb", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (request->hasParam("status")) {
      if (request->getParam("status")->value() == "on") {
        request->send_P(200, "text/plain", String("ok").c_str());
        digitalWrite(BULB, LOW);
        bulb = true;
        Serial.println("bulb => ON");
      }
      else if (request->getParam("status")->value() == "off") {
        request->send_P(200, "text/plain", String("ok").c_str());
        digitalWrite(BULB, HIGH);
        bulb = false;
        Serial.println("bulb => OFF");
      }
    }
    else {
      if (bulb)
        request->send_P(200, "text/plain", String("on").c_str());
      else
        request->send_P(200, "text/plain", String("off").c_str());
    }
  });

  server.on("/water_pump", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (request->hasParam("status")) {
      if (request->getParam("status")->value() == "on") {
        request->send_P(200, "text/plain", String("ok").c_str());
        digitalWrite(WATER_PUMP, LOW);
        water_pump = true;
        Serial.println("water_pump => ON");
      }
      else if (request->getParam("status")->value() == "off") {
        request->send_P(200, "text/plain", String("ok").c_str());
        digitalWrite(WATER_PUMP, HIGH);
        water_pump = false;
        Serial.println("water_pump => OFF");
      }
    }
    else {
      if (water_pump)
        request->send_P(200, "text/plain", String("on").c_str());
      else
        request->send_P(200, "text/plain", String("off").c_str());
    }
  });

  server.on("/dark_mode", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (request->hasParam("status")) {
      if (request->getParam("status")->value() == "on") {
        request->send_P(200, "text/plain", String("ok").c_str());
        dark_mode = true;
      }
      else if (request->getParam("status")->value() == "off") {
        request->send_P(200, "text/plain", String("ok").c_str());
        dark_mode = false;
      }
    }
    else {
      if (dark_mode)
        request->send_P(200, "text/plain", String("on").c_str());
      else
        request->send_P(200, "text/plain", String("off").c_str());
    }
  });

  server.on("/temperature", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (temperature > 300 || temperature < -50)
      request->send_P(200, "text/plain", String("--").c_str());
    else if (scale == "celsius")
      request->send_P(200, "text/plain", String(String(temperature) + ".C").c_str());
    else if (scale == "fahrenheit")
      request->send_P(200, "text/plain", String(String(temperature) + ".F").c_str());
  });

  server.on("/humidity", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (humidity > 100 || humidity < 0)
      request->send_P(200, "text/plain", String("--").c_str());
    else
      request->send_P(200, "text/plain", String(String(humidity) + "%").c_str());
  });

  server.on("/error", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (error_time.toInt() <= heater_error && temperature < set_min_temperature.toInt() - 3) {
      if (language == "pr")
        request->send_P(200, "text/plain", String("اختلال در عملکرد دستگاه بخاری.").c_str());
      else if (language == "en")
        request->send_P(200, "text/plain", String("Malfunction of the heater.").c_str());
      else if (language == "ar")
        request->send_P(200, "text/plain", String("عطل في السخان.").c_str());
      else if (language == "ch")
        request->send_P(200, "text/plain", String("加热器故障。").c_str());
      else if (language == "fr")
        request->send_P(200, "text/plain", String("Dysfonctionnement du chauffage.").c_str());
      else if (language == "ge")
        request->send_P(200, "text/plain", String("Fehlfunktion der Heizung.").c_str());
      else if (language == "jp")
        request->send_P(200, "text/plain", String("ヒーターの故障。").c_str());
      else if (language == "ru")
        request->send_P(200, "text/plain", String("Неисправность отопителя.").c_str());
      else if (language == "sp")
        request->send_P(200, "text/plain", String("Mal funcionamiento del calentador.").c_str());
      else if (language == "tr")
        request->send_P(200, "text/plain", String("Isıtıcının arızası.").c_str());
    }
    else if (error_time.toInt() <= cooler_error && temperature > set_max_temperature.toInt() + 3) {
      if (language == "pr")
        request->send_P(200, "text/plain", String("اختلال در عملکرد دستگاه کولر.").c_str());
      else if (language == "en")
        request->send_P(200, "text/plain", String("Malfunction of the cooler.").c_str());
      else if (language == "ar")
        request->send_P(200, "text/plain", String("عطل في المكيف.").c_str());
      else if (language == "ch")
        request->send_P(200, "text/plain", String("冷却器故障。").c_str());
      else if (language == "fr")
        request->send_P(200, "text/plain", String("Dysfonctionnement du climatiseur.").c_str());
      else if (language == "ge")
        request->send_P(200, "text/plain", String("Fehlfunktion des Kühlers.").c_str());
      else if (language == "jp")
        request->send_P(200, "text/plain", String("クーラーの故障。").c_str());
      else if (language == "ru")
        request->send_P(200, "text/plain", String("Неисправность охладителя.").c_str());
      else if (language == "sp")
        request->send_P(200, "text/plain", String("Mal funcionamiento del enfriador.").c_str());
      else if (language == "tr")
        request->send_P(200, "text/plain", String("Klimanın arızası.").c_str());
    }
    else if (error_time.toInt() <= fog_maker_error && humidity < set_min_humidity.toInt() - 5) {
      if (language == "pr")
        request->send_P(200, "text/plain", String("اختلال در عملکرد دستگاه مه ساز.").c_str());
      else if (language == "en")
        request->send_P(200, "text/plain", String("Malfunction of the fog maker.").c_str());
      else if (language == "ar")
        request->send_P(200, "text/plain", String("عطل في آلة الضباب.").c_str());
      else if (language == "ch")
        request->send_P(200, "text/plain", String("雾机故障。").c_str());
      else if (language == "fr")
        request->send_P(200, "text/plain", String("Dysfonctionnement de la machine à brouillard.").c_str());
      else if (language == "ge")
        request->send_P(200, "text/plain", String("Fehlfunktion der Nebelmaschine.").c_str());
      else if (language == "jp")
        request->send_P(200, "text/plain", String("フォグマシンの故障。").c_str());
      else if (language == "ru")
        request->send_P(200, "text/plain", String("Неисправность машины для создания тумана.").c_str());
      else if (language == "sp")
        request->send_P(200, "text/plain", String("Mal funcionamiento de la máquina de niebla.").c_str());
      else if (language == "tr")
        request->send_P(200, "text/plain", String("Buhar makinesinin arızası.").c_str());
    }
    else if (error_time.toInt() <= fan_error && humidity > set_max_humidity.toInt() + 5) {
      if (language == "pr")
        request->send_P(200, "text/plain", String("اختلال در عملکرد دستگاه فن.").c_str());
      else if (language == "en")
        request->send_P(200, "text/plain", String("Malfunction of the fan.").c_str());
      else if (language == "ar")
        request->send_P(200, "text/plain", String("عطل في المروحة.").c_str());
      else if (language == "ch")
        request->send_P(200, "text/plain", String("风扇故障。").c_str());
      else if (language == "fr")
        request->send_P(200, "text/plain", String("Dysfonctionnement du ventilateur.").c_str());
      else if (language == "ge")
        request->send_P(200, "text/plain", String("Fehlfunktion des Ventilators.").c_str());
      else if (language == "jp")
        request->send_P(200, "text/plain", String("ファンの故障。").c_str());
      else if (language == "ru")
        request->send_P(200, "text/plain", String("Неисправность вентилятора.").c_str());
      else if (language == "sp")
        request->send_P(200, "text/plain", String("Mal funcionamiento del ventilador.").c_str());
      else if (language == "tr")
        request->send_P(200, "text/plain", String("Fanın arızası.").c_str());
    }
    else
      request->send_P(200, "text/plain", String("").c_str());
  });

  server.on("/brightness", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (brightness > 100)
      request->send_P(200, "text/plain", String("--").c_str());
    else
      request->send_P(200, "text/plain", String(String(brightness) + "%").c_str());
  });

  server.on("/uptime", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (uptime < 0)
      request->send_P(200, "text/plain", String("--").c_str());
    else
      request->send_P(200, "text/plain", String(String(uptime) + "H").c_str());
  });

  server.on("/min_max_temperature", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (min_temperature == 300 || max_temperature == -50)
      request->send_P(200, "text/plain", String("-- &nbsp --").c_str());
    else if (scale == "celsius")
      request->send_P(200, "text/plain", String(String(String(min_temperature) + ".C &nbsp ") + String(String(max_temperature) + ".C")).c_str());
    else if (scale == "fahrenheit")
      request->send_P(200, "text/plain", String(String(String(min_temperature) + ".F &nbsp ") + String(String(max_temperature) + ".F")).c_str());
  });

  server.on("/min_max_humidity", HTTP_GET, [](AsyncWebServerRequest * request) {
    if (min_humidity == 100 || max_humidity == 0)
      request->send_P(200, "text/plain", String("-- &nbsp --").c_str());
    else
      request->send_P(200, "text/plain", String(String(String(min_humidity) + "% &nbsp ") + String(String(max_humidity) + "%")).c_str());
  });

  server.on("/assets/style/bootstrap.css", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/assets/style/bootstrap.css", "text/css");
  });

  server.on("/assets/style/font.css", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/assets/style/font.css", "text/css");
  });

  server.on("/assets/script/bootstrap.js", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/assets/script/bootstrap.js", "text/css");
  });

  server.on("/assets/font/B-Koodak.ttf", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/assets/font/B-Koodak.ttf", "application/x-font-ttf");
  });

  server.on("/assets/font/7-Segment.ttf", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/assets/font/7-Segment.ttf", "application/x-font-ttf");
  });

  server.on("/assets/font/Nunito.ttf", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send(SPIFFS, "/assets/font/Nunito.ttf", "application/x-font-ttf");
  });

  server.begin();
}

void loop() {
  if (scale == "celsius")
    temperature = (int)dht.readTemperature();
  else if (scale == "fahrenheit")
    temperature = (int)dht.readTemperature(true);
  humidity = (int)dht.readHumidity();
  brightness = map(analogRead(PHOTOCELL), 0, 1023, 0, 100);
  if (temperature > 300 && humidity > 100) {
    delay(3000);
    if (scale == "celsius")
      temperature = (int)dht.readTemperature();
    else if (scale == "fahrenheit")
      temperature = (int)dht.readTemperature(true);
    humidity = (int)dht.readHumidity();
    brightness = map(analogRead(PHOTOCELL), 0, 1023, 0, 100);
    if (temperature > 300 && humidity > 100) {
      Serial.println("Restart the module.");
      ESP.reset();
    }
  }
  DateTimeParts datetime = DateTime.getParts();
  if (old_hour != datetime.getHours()) {
    old_hour = datetime.getHours();
    uptime++;
  }
  if (uptime < 24) {
    if (temperature < min_temperature && temperature <= 300 && temperature >= -50)
      min_temperature = temperature;
    if (temperature > max_temperature && temperature <= 300 && temperature >= -50)
      max_temperature = temperature;
    if (humidity < min_humidity && humidity <= 100 && humidity >= 0)
      min_humidity = humidity;
    if (humidity > max_humidity && humidity <= 100 && humidity >= 0)
      max_humidity = humidity;
    old_min_temperature = min_temperature;
    old_max_temperature = max_temperature;
    old_min_humidity = min_humidity;
    old_max_humidity = max_humidity;
  }
  else if (uptime % 24 == 0 && period == false) {
    min_temperature = old_min_temperature;
    max_temperature = old_max_temperature;
    min_humidity = old_min_humidity;
    max_humidity = old_max_humidity;
    old_min_temperature = 300;
    old_max_temperature = -50;
    old_min_humidity = 100;
    old_max_humidity = 0;
    period = true;
  }
  else {
    if (temperature < old_min_temperature && temperature <= 300 && temperature >= -50)
      old_min_temperature = temperature;
    if (temperature > old_max_temperature && temperature <= 300 && temperature >= -50)
      old_max_temperature = temperature;
    if (humidity < old_min_humidity && humidity <= 100 && humidity >= 0)
      old_min_humidity = humidity;
    if (humidity > old_max_humidity && humidity <= 100 && humidity >= 0)
      old_max_humidity = humidity;
    if (uptime % 24 != 0 && period)
      period = false;
  }
  if (ap_change) {
    WiFi.softAP(AP_name, AP_pass);
    ap_change = false;
  }
  if (Serial.available()) {
    String STR = Serial.readString();
    STR.remove(STR.length() - 1, 1);
    String str = STR;
    str.toLowerCase();
    Serial.print("Golkhune> ");
    Serial.println(STR);
    if (str == "status") {
      Serial.print("Temperature: ");
      if (temperature > 300)
        Serial.println("--");
      else if (scale == "celsius") {
        Serial.print(temperature);
        Serial.println("°C");
      }
      else if (scale == "fahrenheit") {
        Serial.print(temperature);
        Serial.println("°F");
      }
      Serial.print("Humidity: ");
      if (humidity > 100)
        Serial.println("--");
      else {
        Serial.print(humidity);
        Serial.println("%");
      }
      Serial.print("Brightness: ");
      if (brightness > 100)
        Serial.println("--");
      else {
        Serial.print(brightness);
        Serial.println("%");
      }
      Serial.print("Uptime: ");
      if (uptime < 0)
        Serial.println("--");
      else {
        Serial.print(uptime);
        Serial.println("H");
      }
      Serial.print("Minimum temperature: ");
      if (min_temperature == 300)
        Serial.println("--");
      else if (scale == "celsius") {
        Serial.print(min_temperature);
        Serial.println("°C");
      }
      else if (scale == "fahrenheit") {
        Serial.print(min_temperature);
        Serial.println("°F");
      }
      Serial.print("Maximum temperature: ");
      if (max_temperature == -50)
        Serial.println("--");
      else if (scale == "celsius") {
        Serial.print(max_temperature);
        Serial.println("°C");
      }
      else if (scale == "fahrenheit") {
        Serial.print(max_temperature);
        Serial.println("°F");
      }
      Serial.print("Minimum humidity: ");
      if (min_humidity == 100)
        Serial.println("--");
      else {
        Serial.print(min_humidity);
        Serial.println("%");
      }
      Serial.print("Maximum humidity: ");
      if (max_humidity == 0)
        Serial.println("--");
      else {
        Serial.print(max_humidity);
        Serial.println("%");
      }
      Serial.println();
    }
    else if (str == "output") {
      Serial.print("Heater: ");
      if (heater)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.print("Cooler: ");
      if (cooler)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.print("Fog_maker: ");
      if (fog_maker)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.print("Fan: ");
      if (fan)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.print("Bulb: ");
      if (bulb)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.print("Water_pump: ");
      if (water_pump)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.println();
    }
    else if (str == "control") {
      Serial.print("bulb => ");
      if (bulb)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.print("water_pump => ");
      if (water_pump)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.println();
    }
    else if (str == "bulb") {
      digitalWrite(BULB, bulb);
      bulb = !bulb;
      Serial.print("bulb => ");
      if (bulb)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.println();
    }
    else if (str == "water_pump") {
      digitalWrite(WATER_PUMP, water_pump);
      water_pump = !water_pump;
      Serial.print("water_pump => ");
      if (water_pump)
        Serial.println("ON");
      else
        Serial.println("OFF");
      Serial.println();
    }
    else if (str == "settings") {
      Serial.print("access_point_name: ");
      Serial.println(AP_name);
      Serial.print("access_point_pass: ");
      Serial.println(AP_pass);
      Serial.print("set_min_temperature: ");
      Serial.println(set_min_temperature);
      Serial.print("set_max_temperature: ");
      Serial.println(set_max_temperature);
      Serial.print("set_min_humidity: ");
      Serial.println(set_min_humidity);
      Serial.print("set_max_humidity: ");
      Serial.println(set_max_humidity);
      Serial.print("delay_time: ");
      Serial.print(delay_time);
      Serial.println("s");
      Serial.print("temperature_scale: ");
      Serial.println(scale);
      Serial.println();
    }
    else if (str.startsWith("access_point_name=")) {
      STR = STR.substring(18);
      if (STR == "") {
        Serial.println("Access point name cannot be empty.");
        Serial.println();
      }
      else if (STR.length() > 16) {
        Serial.println("Access point name cannot be longer than 16 characters.");
        Serial.println();
      }
      else {
        AP_name = STR;
        Eeprom_write();
        Serial.println("Access point name saved successfully.");
        Serial.println();
        ap_change = true;
      }
    }
    else if (str.startsWith("access_point_pass=")) {
      STR = STR.substring(18);
      if (STR.length() < 8 && STR != "") {
        Serial.println("Access point password cannot be less than 8 characters.");
        Serial.println();
      }
      else if (STR.length() > 16) {
        Serial.println("Access point password cannot be longer than 16 characters.");
        Serial.println();
      }
      else {
        AP_pass = STR;
        Eeprom_write();
        Serial.println("Access point password saved successfully.");
        Serial.println();
        ap_change = true;
      }
    }
    else if (str.startsWith("set_min_temperature=")) {
      STR = STR.substring(20);
      if (!Number_check(STR, false)) {
        Serial.println("Please enter a numeric value.");
        Serial.println();
      }
      else if (STR.toInt() > 150) {
        Serial.println("The set minimum temperature should not be longer than 150 degrees.");
        Serial.println();
      }
      else if (STR.toInt() < -50) {
        Serial.println("The set minimum temperature should not be lower than -50 degrees.");
        Serial.println();
      }
      else {
        set_min_temperature = STR;
        Eeprom_write();
        Serial.println("Set minimum temperature saved successfully.");
        Serial.println();
      }
    }
    else if (str.startsWith("set_max_temperature=")) {
      STR = STR.substring(20);
      if (!Number_check(STR, false)) {
        Serial.println("Please enter a numeric value.");
        Serial.println();
      }
      else if (STR.toInt() > 150) {
        Serial.println("The set maximum temperature should not be longer than 150 degrees.");
        Serial.println();
      }
      else if (STR.toInt() < -50) {
        Serial.println("The set maximum temperature should not be lower than -50 degrees.");
        Serial.println();
      }
      else {
        set_max_temperature = STR;
        Eeprom_write();
        Serial.println("Set maximum temperature saved successfully.");
        Serial.println();
      }
    }
    else if (str.startsWith("set_min_humidity=")) {
      STR = STR.substring(17);
      if (!Number_check(STR, true)) {
        Serial.println("Please enter a numeric value.");
        Serial.println();
      }
      else if (STR.toInt() > 100) {
        Serial.println("The set minimum humidity cannot be longer than 100 percentage.");
        Serial.println();
      }
      else {
        set_min_humidity = STR;
        Eeprom_write();
        Serial.println("Set minimum humidity saved successfully.");
        Serial.println();
      }
    }
    else if (str.startsWith("set_max_humidity=")) {
      STR = STR.substring(17);
      if (!Number_check(STR, true)) {
        Serial.println("Please enter a numeric value.");
        Serial.println();
      }
      else if (STR.toInt() > 100) {
        Serial.println("The set maximum humidity cannot be longer than 100 percentage.");
        Serial.println();
      }
      else {
        set_max_humidity = STR;
        Eeprom_write();
        Serial.println("Set maximum humidity saved successfully.");
        Serial.println();
      }
    }
    else if (str.startsWith("delay_time=")) {
      STR = STR.substring(11);
      if (!Number_check(STR, true)) {
        Serial.println("Please enter a numeric value.");
        Serial.println();
      }
      else if (STR != "0" && STR != "5" && STR != "10" && STR != "15" && STR != "20") {
        Serial.println("The delay time can be 0, 5, 10, 15, or 20 seconds");
        Serial.println();
      }
      else {
        delay_time = STR;
        Eeprom_write();
        Serial.println("Delay time saved successfully.");
        Serial.println();
      }
    }
    else if (str.startsWith("temperature_scale=")) {
      str = str.substring(18);
      if (str != "celsius" && str != "fahrenheit") {
        Serial.println("The temperature scale can only be celsius or fahrenheit.");
        Serial.println();
      }
      else {
        scale = str;
        min_temperature = 300;
        max_temperature = -50;
        Eeprom_write();
        Serial.println("Temperature scale saved successfully.");
        Serial.println();
      }
    }
    else if (str == "about") {
      Serial.println("Program name: Golkhune");
      Serial.println("Version number: 1");
      Serial.println("Publication date: 09/15/2024");
      Serial.println("Developer: Alireza Moshfeghi");
      Serial.println("Email: moshfeghi79@gmail.com");
      Serial.println("Github: https://github.com/alireza-moshfeghi/Golkhune_ESP8266");
      Serial.println();
    }
    else if (str == "help") {
      Serial.println("status - Display temperature, humidity, brightness and other values.");
      Serial.println("output - Display the status of the outputs (on or off).");
      Serial.println("control - Display the status of the bulb and water pump (on or off).");
      Serial.println("bulb - Turn the bulb on or off.");
      Serial.println("water_pump - Turn the water pump on or off.");
      Serial.println("settings - Show applied settings.");
      Serial.println("access_point_name=... - Set new name for the access point.");
      Serial.println("access_point_pass=... - Set new password for the access point.");
      Serial.println("set_min_temperature=... - Set the minimum greenhouse temperature.");
      Serial.println("set_max_temperature=... - Set the maximum greenhouse temperature.");
      Serial.println("set_min_humidity=... - Set the minimum greenhouse humidity.");
      Serial.println("set_max_humidity=... - Set the maximum greenhouse humidity.");
      Serial.println("delay_time=... - Set the delay time for starting the outputs.");
      Serial.println("temperature_scale=... - Set the temperature measurement scale.");
      Serial.println("about - Description of the program.");
      Serial.println();
    }
    else {
      Serial.println("The entered command is not valid.");
      Serial.println("Enter the 'help' command.");
      Serial.println();
    }
  }
  if (temperature < set_min_temperature.toInt() && !heater) {
    if (set_min_temperature != "0" && set_max_temperature != "0" && temperature <= 300)
    {
      if (heater_timer == -1)
        heater_timer = delay_time.toInt();
      else if (heater_timer == 0) {
        digitalWrite(HEATER, LOW);
        heater_timer = -1;
        heater = true;
        Serial.println("heater => ON");
      }
      else
        heater_timer = heater_timer - 1;
    }
  }
  else if (temperature >= set_min_temperature.toInt() && heater) {
    if (temperature <= 300)
    {
      if (heater_timer == -1)
        heater_timer = delay_time.toInt();
      if (heater_timer == 0) {
        digitalWrite(HEATER, HIGH);
        heater_timer = -1;
        heater = false;
        Serial.println("heater => OFF");
      }
      else
        heater_timer = heater_timer - 1;
    }
  }
  else if (heater_timer != -1)
    heater_timer = -1;
  if (temperature > set_max_temperature.toInt() && !cooler) {
    if (set_min_temperature != "0" && set_max_temperature != "0" && temperature <= 300)
    {
      if (cooler_timer == -1)
        cooler_timer = delay_time.toInt();
      else if (cooler_timer == 0) {
        digitalWrite(COOLER, LOW);
        cooler_timer = -1;
        cooler = true;
        Serial.println("cooler => ON");
      }
      else
        cooler_timer = cooler_timer - 1;
    }
  }
  else if (temperature <= set_max_temperature.toInt() && cooler) {
    if (temperature <= 300)
    {
      if (cooler_timer == -1)
        cooler_timer = delay_time.toInt();
      else if (cooler_timer == 0) {
        digitalWrite(COOLER, HIGH);
        cooler_timer = -1;
        cooler = false;
        Serial.println("cooler => OFF");
      }
      else
        cooler_timer = cooler_timer - 1;
    }
  }
  else if (cooler_timer != -1)
    cooler_timer = -1;
  if (humidity < set_min_humidity.toInt() && !fog_maker) {
    if (set_min_humidity != "0" && set_max_humidity != "0" && humidity <= 100)
    {
      if (fog_maker_timer == -1)
        fog_maker_timer = delay_time.toInt();
      else if (fog_maker_timer == 0) {
        digitalWrite(FOG_MAKER, LOW);
        fog_maker_timer = -1;
        fog_maker = true;
        Serial.println("fog_maker => ON");
      }
      else
        fog_maker_timer = fog_maker_timer - 1;
    }
  }
  else if (humidity >= set_min_humidity.toInt() && fog_maker) {
    if (humidity <= 100)
    {
      if (fog_maker_timer == -1)
        fog_maker_timer = delay_time.toInt();
      else if (fog_maker_timer == 0) {
        digitalWrite(FOG_MAKER, HIGH);
        fog_maker_timer = -1;
        fog_maker = false;
        Serial.println("fog_maker => OFF");
      }
      else
        fog_maker_timer = fog_maker_timer - 1;
    }
  }
  else if (fog_maker_timer != -1)
    fog_maker_timer = -1;
  if (humidity > set_max_humidity.toInt() && !fan) {
    if (set_min_humidity != "0" && set_max_humidity != "0" && humidity <= 100)
    {
      if (fan_timer == -1)
        fan_timer = delay_time.toInt();
      else if (fan_timer == 0) {
        digitalWrite(FAN, LOW);
        fan_timer = -1;
        fan = true;
        Serial.println("fan => ON");
      }
      else
        fan_timer = fan_timer - 1;
    }
  }
  else if (humidity <= set_max_humidity.toInt() && fan) {
    if (humidity <= 100)
    {
      if (fan_timer == -1)
        fan_timer = delay_time.toInt();
      else if (fan_timer == 0) {
        digitalWrite(FAN, HIGH);
        fan_timer = -1;
        fan = false;
        Serial.println("fan => OFF");
      }
      else
        fan_timer = fan_timer - 1;
    }
  }
  else if (fan_timer != -1)
    fan_timer = -1;
  if (heater) {
    if (heater_error < error_time.toInt())
      heater_error++;
    else if (temperature < set_min_temperature.toInt() - 3){
      digitalWrite(BUZZER, buzzer);
      buzzer = !buzzer;
    }
  }
  else if (heater_error != 0) {
    heater_error = 0;
    digitalWrite(BUZZER, LOW);
    buzzer = true;
  }
  if (cooler) {
    if (cooler_error < error_time.toInt())
      cooler_error++;
    else if (temperature > set_max_temperature.toInt() + 3) {
      digitalWrite(BUZZER, buzzer);
      buzzer = !buzzer;
    }
  }
  else if (cooler_error != 0) {
    cooler_error = 0;
    digitalWrite(BUZZER, LOW);
    buzzer = true;
  }
  if (fog_maker) {
    if (fog_maker_error < error_time.toInt())
      fog_maker_error++;
    else if (humidity < set_min_humidity.toInt() - 5) {
      digitalWrite(BUZZER, buzzer);
      buzzer = !buzzer;
    }
  }
  else if (fog_maker_error != 0) {
    fog_maker_error = 0;
    digitalWrite(BUZZER, LOW);
    buzzer = true;
  }
  if (fan) {
    if (fan_error < error_time.toInt())
      fan_error++;
    else if (humidity > set_max_temperature.toInt() + 5) {
      digitalWrite(BUZZER, buzzer);
      buzzer = !buzzer;
    }
  }
  else if (fan_error != 0) {
    fan_error = 0;
    digitalWrite(BUZZER, LOW);
    buzzer = true;
  }
  delay(1000);
}

void Eeprom_read() {
  AP_name = "";
  AP_pass = "";
  set_min_temperature = "";
  set_max_temperature = "";
  set_min_humidity = "";
  set_max_humidity = "";
  delay_time = "";
  scale = "";
  language = "";
  if (EEPROM.read(0) == 1 && EEPROM.read(1) == 3 && EEPROM.read(2) == 7 && EEPROM.read(3) == 9 && EEPROM.read(4) == 1 && EEPROM.read(5) == 1 && EEPROM.read(6) == 1 && EEPROM.read(7) == 5) {
    short index = 8;
    short cursor = 0;
    while (index < 512) {
      if (EEPROM.read(index) == 0)
        cursor++;
      else if (cursor == 1)
        AP_name += (char)EEPROM.read(index);
      else if (cursor == 2)
        AP_pass += (char)EEPROM.read(index);
      else if (cursor == 3)
        set_min_temperature += (char)EEPROM.read(index);
      else if (cursor == 4)
        set_max_temperature += (char)EEPROM.read(index);
      else if (cursor == 5)
        set_min_humidity += (char)EEPROM.read(index);
      else if (cursor == 6)
        set_max_humidity += (char)EEPROM.read(index);
      else if (cursor == 7)
        delay_time += (char)EEPROM.read(index);
      else if (cursor == 8)
        scale += (char)EEPROM.read(index);
      else if (cursor == 9)
        language += (char)EEPROM.read(index);
      else
        break;
      index++;
    }
  }
  else {
    AP_name = "Golkhune";
    AP_pass = "";
    set_min_temperature = "0";
    set_max_temperature = "0";
    set_min_humidity = "0";
    set_max_humidity = "0";
    delay_time = "10";
    scale = "celsius";
    language = "";
    Eeprom_write();
  }
}

void Eeprom_write() {
  EEPROM.write(0, 1);
  EEPROM.write(1, 3);
  EEPROM.write(2, 7);
  EEPROM.write(3, 9);
  EEPROM.write(4, 1);
  EEPROM.write(5, 1);
  EEPROM.write(6, 1);
  EEPROM.write(7, 5);
  short index = 8;
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < AP_name.length(); i++) {
    EEPROM.write(index, (int)AP_name[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < AP_pass.length(); i++) {
    EEPROM.write(index, (int)AP_pass[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < String(set_min_temperature).length(); i++) {
    EEPROM.write(index, (int)String(set_min_temperature)[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < set_max_temperature.length(); i++) {
    EEPROM.write(index, (int)set_max_temperature[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < String(set_min_humidity).length(); i++) {
    EEPROM.write(index, (int)String(set_min_humidity)[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < set_max_humidity.length(); i++) {
    EEPROM.write(index, (int)set_max_humidity[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < delay_time.length(); i++) {
    EEPROM.write(index, (int)delay_time[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < scale.length(); i++) {
    EEPROM.write(index, (int)scale[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  for (int i = 0; i < language.length(); i++) {
    EEPROM.write(index, (int)language[i]);
    index++;
  }
  EEPROM.write(index, 0);
  index++;
  EEPROM.commit();
}

bool Number_check(String value, bool percentage) {
  bool num = true;
  if (value == "")
    num = false;
  else if (value[0] == '-' && percentage == false) {
    for (int i = 1; i < value.length(); i++) {
      if (value[i] != '0' && value[i] != '1' && value[i] != '2' && value[i] != '3' && value[i] != '4')
        if (value[i] != '5' && value[i] != '6' && value[i] != '7' && value[i] != '8' && value[i] != '9')
          num = false;
    }
  }
  else {
    for (int i = 0; i < value.length(); i++) {
      if (value[i] != '0' && value[i] != '1' && value[i] != '2' && value[i] != '3' && value[i] != '4')
        if (value[i] != '5' && value[i] != '6' && value[i] != '7' && value[i] != '8' && value[i] != '9')
          num = false;
    }
  }
  return num;
}
