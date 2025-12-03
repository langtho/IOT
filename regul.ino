// Main file for the ESP32 temperature regulation system
// Handles sensors, actuators, web server and MQTT communication

#include "Arduino.h"
#include "ArduinoJson.h"
#include "MakeJSON.h"
#include "HardwareController.h"
#include "WifiHandler.h"
#include "littleFS_functions.h"
#include "HttpHandler.h"
#include "ServerHandler.h"
#include "MqttHandler.h"

// Pin definitions for all sensors and actuators
const int TEMPERATURE_PIN =23;
const int LED_STRIP_PIN= 13;
const int RADIATEUR_PIN =21;   // heater LED
const int CLIM_PIN =19;        // cooler LED
const int FANPIN =27;
const int ONBOARD_PIN =2;
const int LightSensor_PIN =A5;

// Temperature sensor uses OneWire protocol (Dallas DS18B20)
OneWire oneWire(TEMPERATURE_PIN);
DallasTemperature tempSensor(&oneWire);

// LED strip with 5 LEDs, used to show temperature status
Adafruit_NeoPixel strip(5,LED_STRIP_PIN,NEO_RGB + NEO_KHZ800);

// Thresholds for regulation
const int light_threshold=100;           // above this = room is occupied
const float temperatureLowThreshold=24;  // below = too cold
const float temperatureHighThreshold=26; // above = too hot

// Main model that stores all ESP data
esp_model* em=new esp_model;

ServerHandler* WebServer;

void setup() {
   Serial.begin(9600);

   // Set temperature thresholds in the model
   setThresholds(em,temperatureLowThreshold,temperatureHighThreshold);

   em->ident ="P_22500855";
   
   // Connect to wifi (tries multiple networks)
   setup_Wifi();
   em->IP = WiFi.localIP().toString();
   em->WiFiSSID= WiFi.SSID();
   em->MAC = WiFi.macAddress();
   Serial.print("ESP32 Web Server IP: ");
   Serial.println(em->IP);
   
   // Start the Dallas temperature sensor
   tempSensor.begin();

   // Mount the filesystem (stores html/css files)
   initLittleFS();

   // Initialize the LED strip
   strip.begin();
   delay(1);
   strip.show();

   // Setup heater and cooler pins (just LEDs in our case)
   pinMode(RADIATEUR_PIN, OUTPUT);
   pinMode(CLIM_PIN, OUTPUT);

   // Fan uses PWM at 25kHz, 8 bit resolution
   ledcAttach(FANPIN, 25000, 8);
   ledcWrite(FANPIN, 0);

   pinMode(ONBOARD_PIN, OUTPUT);
   
   // Start the web server on port 80
   WebServer = new ServerHandler(em);
   WebServer->begin();

   // Setup MQTT for edge computing communication
   setup_MQTT(em);
}

void loop() {
  // Read all sensors and update actuators
  temp_sensor_loop();
  light_sensor_loop();
  led_strip_loop();
  radiateur_loop();
  clim_loop();
  fan_loop();
  onboard_loop();
  occupancy_loop();

  // Handle incoming web requests
  WebServer->handleClient();

  // Build JSON and send it via HTTP POST
  char payload[1500];
  JsonDocument json = makeJSON_fromstatus(em);
  serializeJson(json, payload);
  //sendHttpPostRequestWithJson(payload,em);

  // MQTT loop for edge computing (hotspot detection)
  mqtt_loop(em);
}
