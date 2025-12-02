// MakeJSON.cpp
// Functions to build JSON from ESP state

#include "MakeJSON.h"

// Creates a JSON document with all ESP data
// This is sent via HTTP and MQTT
JsonDocument makeJSON_fromstatus(esp_model *em){
  JsonDocument parentDoc;
  
  // Status section: sensors and actuators state
  JsonDocument jdocStat;
  jdocStat["temperature"] = em->temperature;
  jdocStat["light"] = em->luminosity;
  jdocStat["regul"] = (em->coolerState || em->heaterState) ? "RUNNING" : "HALT";
  jdocStat["fire"] = em->fireDetected;
  jdocStat["heat"] = em->coolerState ? "ON" : "OFF";
  jdocStat["cold"] = em->heaterState ? "ON" : "OFF";
  jdocStat["fanspeed"] = em->fanSpeed;
  parentDoc["status"] = jdocStat;

  // --- Location Section ---
  JsonDocument jdocLoc;
  jdocLoc["room"] = em->room;
  JsonDocument lonlat;
  lonlat["lat"] = em->latitude;
  lonlat["lon"] = em->longitude;
  jdocLoc["gps"] = lonlat;
  jdocLoc["address"] = em->address;
  parentDoc["location"] = jdocLoc;

  // --- Piscine / Edge Section  ---
  JsonDocument jdocPiscine;
  jdocPiscine["occuped"] = em->isOccupied;
  jdocPiscine["hotspot"] = em->isHotspot;
  parentDoc["piscine"] = jdocPiscine;

  // --- Info Section  ---
  JsonDocument jdocInfo;
  jdocInfo["ident"] = em->ident;
  jdocInfo["user"] = "TL"; 
  parentDoc["info"] = jdocInfo;

  // --- Network & Reporting ---
  JsonDocument jdocNet;
  jdocNet["ip"] = em->IP;
  jdocNet["mac"] = em->MAC;
  jdocNet["ssid"] = em->WiFiSSID;
  parentDoc["net"] = jdocNet;


  // --- REPORT HOST SECTION ---
  JsonDocument jdocRep;
  jdocRep["target_ip"] = em->target_ip;  
  jdocRep["target_port"] = em->target_port; 
  jdocRep["sp"] = em->target_sp;         
  
  parentDoc["reporthost"] = jdocRep;

  return parentDoc;
}

// Setter for temperature thresholds
void setThresholds(esp_model *em, float lt, float ht){
  em->lowThreshold=lt;
  em->highThreshold=ht;
}