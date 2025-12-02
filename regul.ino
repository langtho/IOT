//Library imports
#include "Arduino.h"
#include "ArduinoJson.h"
#include "MakeJSON.h"
#include "HardwareController.h"
#include "WifiHandler.h"
#include "littleFS_functions.h"
#include "HttpHandler.h"
#include "ServerHandler.h"
#include "MqttHandler.h"
//PIN Setups
const int TEMPERATURE_PIN =23;
const int LED_STRIP_PIN= 13;
const int RADIATEUR_PIN =21;
const int CLIM_PIN =19;
const int FANPIN =27;
const int ONBOARD_PIN =2;
const int LightSensor_PIN =A5;

//Temperature Sensor initialisation
OneWire oneWire(TEMPERATURE_PIN);
DallasTemperature tempSensor(&oneWire);

//LED strip initialisation
Adafruit_NeoPixel strip(5,LED_STRIP_PIN,NEO_RGB + NEO_KHZ800);

//Definition Thresholds
const int light_threshold=100;
const float temperatureLowThreshold=24;
const float temperatureHighThreshold=26;

//Create the esp_model
esp_model* em=new esp_model;

ServerHandler* WebServer;

void setup() {
   Serial.begin(9600);

   //Initialise Thresholds
   setThresholds(em,temperatureLowThreshold,temperatureHighThreshold);

   em->ident ="P_22500855";
   //Initialise WIFI
   setup_Wifi();
   em->IP = WiFi.localIP().toString();
   em->WiFiSSID= WiFi.SSID();
   em->MAC = WiFi.macAddress();
   Serial.print("ESP32 Web Server IP: ");
   Serial.println(em->IP);
   //temperature sensor setup
   tempSensor.begin();

   //Setup littleFS
   initLittleFS();

   //Led strip setup
   strip.begin();
   delay(1);
   strip.show();

   //CLIM & Radiateur setup
   pinMode(RADIATEUR_PIN, OUTPUT);
   pinMode(CLIM_PIN, OUTPUT);

   //FAN setup
   ledcAttach(FANPIN, 25000, 8);
    ledcWrite(FANPIN, 0);

   //Light detector & onboard setup
    pinMode(ONBOARD_PIN, OUTPUT);
   
   WebServer = new ServerHandler(em);
   WebServer->begin();

   setup_MQTT(em);
}

void loop() {
  temp_sensor_loop();
  light_sensor_loop();
  led_strip_loop();
  radiateur_loop();
  clim_loop();
  fan_loop();
  onboard_loop();
  occupancy_loop();

   WebServer->handleClient();

  //Creating and sending Json
  char payload[1500];
  JsonDocument json = makeJSON_fromstatus(em);
  serializeJson(json, payload);
   sendHttpPostRequestWithJson(payload,em);
   //listDir(LittleFS, "/");
   //readFile(LittleFS,"/index.html");

   mqtt_loop(em);
}
