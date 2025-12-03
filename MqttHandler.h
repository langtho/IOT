// MQTT Handler
// Handles MQTT communication for edge computing (hotspot detection)
// All ESPs publish to the same topic and compare temperatures

#ifndef MQTTHANDLER_H
#define MQTTHANDLER_H

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "MakeJSON.h" 
#include "EdgeComputing.h" 

// Topic where all ESPs publish their data
const char* mqtt_topic_pub = "uca/iot/master";

WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastMsg = 0;
esp_model* global_em_ptr;
int mqtt_reconnect_tries = 0; 
const int MAX_RECONNECT_TRIES = 5;


bool updated=false;
unsigned long last_update=0;

// Called when we receive a message from another ESP
void mqtt_callback(char* topic, byte* payload, unsigned int length) {
  // Print raw message for debug
  Serial.print("\n[Rx Msg] ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();

  // Parse JSON
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, payload, length);

  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return;
  }

  // Check if message has required fields
  if (!doc.containsKey("info") || !doc["info"].containsKey("ident")) return;
  
  const char* sender_ident = doc["info"]["ident"];
  const char* my_ident = global_em_ptr->ident.c_str();

  // Skip our own messages
  if (strcmp(sender_ident, my_ident) == 0) return;

  // Edge computing: check if neighbor is hotter
  if (doc.containsKey("location") && doc["location"].containsKey("gps")) {
      double nLat = doc["location"]["gps"]["lat"];
      double nLon = doc["location"]["gps"]["lon"];
      float nTemp = doc["status"]["temperature"];

      // If neighbor within 10km has higher temp, we lose hotspot status
      if (checkNeighbor(global_em_ptr, nLat, nLon, nTemp)) {
          global_em_ptr->isHotspot = false; 
          Serial.printf(">>> HOTSPOT LOST to %s (Temp: %.2f)\n", sender_ident, nTemp);
          updated=true;
      }
  }
}

// Initialize MQTT client
void setup_MQTT(esp_model *em) {
  global_em_ptr = em;
  client.setCallback(mqtt_callback);
  client.setBufferSize(2048); // Need big buffer for JSON
}

// Try to reconnect to broker
void reconnect() {
    // Already connected
    if (client.connected()) {
        mqtt_reconnect_tries = 0;
        return; 
    }
    
    // Dont spam reconnect attempts
    if (mqtt_reconnect_tries >= MAX_RECONNECT_TRIES) {
        Serial.println("Max reconnection attempts reached. Waiting for next interval.");
        return; 
    }

    Serial.print("Connecting to target broker (Attempt ");
    Serial.print(mqtt_reconnect_tries + 1);
    Serial.print("/5)... ");
    
    client.setServer(global_em_ptr->target_ip.c_str(), global_em_ptr->target_port);

    // Generate unique client ID
    String clientId = global_em_ptr->ident + "-" + String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      client.subscribe(mqtt_topic_pub); 
      mqtt_reconnect_tries = 0;
    } else {
      mqtt_reconnect_tries++; 
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" -> Trying again in next cycle.");
    }
}

// Main MQTT loop, called in loop()
void mqtt_loop(esp_model *em) {
  unsigned long now = millis();
  
  // Handle reconnection if needed
  if (!client.connected()) {
    if (now - lastMsg > (em->target_sp * 1000) ) { 
        lastMsg=now;
        reconnect();
    }
    return;
  }
  client.loop(); 

  // Publish data every target seconds
  if (now - lastMsg > (em->target_sp * 1000)) { 
    lastMsg = now;

    char payload[2048];
    JsonDocument json = makeJSON_fromstatus(em);
    serializeJson(json, payload);

    Serial.print("Publishing to uca/iot/master: ");
    Serial.println(payload);

    client.publish(mqtt_topic_pub, payload);
   
  }

  // If in 1,5x messagecyle we haven't been in the if clause that says we have a hotter neighbor = we are the hotter neighbor
  if (now - last_update > ((em->target_sp * 1000)*1.5 )){
      if(updated){
      }else{
        global_em_ptr->isHotspot = true;
        
      }
      last_update = now;
      updated=false;
  }
}

#endif