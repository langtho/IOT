#ifndef MQTTHANDLER_H
#define MQTTHANDLER_H

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "MakeJSON.h" 
#include "EdgeComputing.h" 


const char* mqtt_topic_pub = "uca/iot/master";

WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastMsg = 0;
esp_model* global_em_ptr;
int mqtt_reconnect_tries = 0; 
const int MAX_RECONNECT_TRIES = 5;

// --- Callback: Handle Incoming Messages ---
void mqtt_callback(char* topic, byte* payload, unsigned int length) {
  // Debug: Print raw message
  Serial.print("\n[Rx Msg] ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();

  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, payload, length);

  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return;
  }

  // Safety Checks
  if (!doc.containsKey("info") || !doc["info"].containsKey("ident")) return;
  
  const char* sender_ident = doc["info"]["ident"];
  const char* my_ident = global_em_ptr->ident.c_str();

  // Ignore own messages
  if (strcmp(sender_ident, my_ident) == 0) return;

  // Process Neighbors
  if (doc.containsKey("location") && doc["location"].containsKey("gps")) {
      double nLat = doc["location"]["gps"]["lat"];
      double nLon = doc["location"]["gps"]["lon"];
      float nTemp = doc["status"]["temperature"];

      // Edge Computing Logic
      if (checkNeighbor(global_em_ptr, nLat, nLon, nTemp)) {
          global_em_ptr->isHotspot = false; 
          Serial.printf(">>> HOTSPOT LOST to %s (Temp: %.2f)\n", sender_ident, nTemp);
      }
  }
}

void setup_MQTT(esp_model *em) {
  global_em_ptr = em;
  client.setCallback(mqtt_callback);
  client.setBufferSize(2048); // Large buffer for JSON
}

void reconnect() {
    // Return immediately if already connected
    if (client.connected()) {
        mqtt_reconnect_tries = 0;
        return; 
    }
    
    // Check if max tries reached
    if (mqtt_reconnect_tries >= MAX_RECONNECT_TRIES) {
        Serial.println("Max reconnection attempts reached. Waiting for next interval.");
        return; 
    }

    Serial.print("Connecting to target broker (Attempt ");
    Serial.print(mqtt_reconnect_tries + 1);
    Serial.print("/5)... ");
    
    client.setServer(global_em_ptr->target_ip.c_str(), global_em_ptr->target_port);

    String clientId = global_em_ptr->ident + "-" + String(random(0xffff), HEX);
    
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      client.subscribe(mqtt_topic_pub); 
      mqtt_reconnect_tries = 0; // Reset counter
    } else {
      // Increment counter on failure
      mqtt_reconnect_tries++; 
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" -> Trying again in next cycle.");
    }
}

void mqtt_loop(esp_model *em) {
  unsigned long now = millis();
  if (!client.connected()) {
    if (now - lastMsg > (em->target_sp * 1000) ) { 
        lastMsg=now;
        reconnect();
    }
    return;
  }
  client.loop(); 

 
  if (now - lastMsg > (em->target_sp * 1000)) { 
    lastMsg = now;
    
    // Optimistic Reset
    em->isHotspot = true; 

    char payload[2048];
    JsonDocument json = makeJSON_fromstatus(em);
    serializeJson(json, payload);

    Serial.print("Publishing to uca/iot/master: ");
    Serial.println(payload);

    client.publish(mqtt_topic_pub, payload);
  }
}

#endif