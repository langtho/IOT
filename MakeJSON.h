#ifndef MAKEJSONH  
#define MAKEJSONH 
#include <ArduinoJson.h>

// Definition of json model
typedef struct { 
 
 int luminosity;
 float temperature;

 float highThreshold;
 float lowThreshold;
 bool coolerState; 
 bool heaterState; 
 bool regulationState; 
 bool fireDetected;
 int fanSpeed;

 // --- Geolocation ---
 const double latitude = 43.56581; 
 const double longitude= 7.06994;
 
 char room[50]="312";
 char address[200]= "Les lucioles";

 // --- TP Geolocation & Edge Computing ---
 String ident;      
 bool isOccupied;    
 bool isHotspot;     

 // Network
 String WiFiSSID;
 String MAC;
 String IP;


 String target_ip = "mqtt.claveille.fr"; 
 int target_port = 1883;
 int target_sp = 5;       

 String report_ip = "127.0.0.1";         
 int report_port = 1880;             
 int report_sp = 5;

} esp_model;

/* Make a JSON Doc of the esp status */
JsonDocument makeJSON_fromstatus(esp_model *em);
void setThresholds(esp_model *em, float lt, float ht);
#endif