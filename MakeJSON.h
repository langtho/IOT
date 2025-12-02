#ifndef MAKEJSONH  
#define MAKEJSONH 
#include <ArduinoJson.h>

// This struct holds all the data for the ESP
// Used to build JSON and share state between modules
typedef struct { 
 
 // Sensor readings
 int luminosity;
 float temperature;

 // Regulation thresholds and states
 float highThreshold;
 float lowThreshold;
 bool coolerState; 
 bool heaterState; 
 bool regulationState; 
 bool fireDetected;
 int fanSpeed;

 // GPS coordinates (hardcoded for now)
 const double latitude = 43.56581; 
 const double longitude= 7.06994;
 
 char room[50]="312";
 char address[200]= "Les lucioles";

 // --- TP Geolocation & Edge Computing ---
 String ident;      
 bool isOccupied;    
 bool isHotspot;     

 // Network info
 String WiFiSSID;
 String MAC;
 String IP;

 // MQTT broker config
 String target_ip = "mqtt.claveille.fr"; 
 int target_port = 1883;
 int target_sp = 5;        // send period in seconds

 // HTTP reporting config
 String report_ip = "127.0.0.1";         
 int report_port = 1880;             
 int report_sp = 5;

} esp_model;

// Build a JSON document from the current ESP state
JsonDocument makeJSON_fromstatus(esp_model *em);

// Set the temperature thresholds
void setThresholds(esp_model *em, float lt, float ht);

#endif