#ifndef SERVERHANDLER_H
#define SERVERHANDLER_H

#include <WebServer.h> 
#include <LittleFS.h>
#include "MakeJSON.h" 

class ServerHandler {
  private:
    WebServer server; 
    esp_model* em; 

  public:
    // Constructor
    ServerHandler(esp_model* model) : server(80) {
      this->em = model;
    }

    void begin() {
      // Route: Home
      server.on("/", [this]() {
        handleRoot();
      });

      server.on("/mqtt", HTTP_POST, [this]() {
        handleMqttPost();
      });

      server.on("/report", HTTP_POST, [this]() {
        handleReportPost();
      });

      // Route: API Temperature
      server.on("/temperature", [this]() {
        server.send(200, "text/plain", String(em->temperature));
      });

      // Route: API Light
      server.on("/light", [this]() {
        server.send(200, "text/plain", String(em->luminosity));
      });

      // Route: CSS
      server.on("/esp.css", [this]() {
        if (LittleFS.exists("/esp.css")) {
          File file = LittleFS.open("/esp.css", "r");
          server.streamFile(file, "text/css");
          file.close();
        } else {
          server.send(404, "text/plain", "CSS introuvable");
        }
      });

      // Route: 404
      server.onNotFound([this]() {
        server.send(404, "text/plain", "404: Introuvable");
      });

      server.begin();
      Serial.println("Web Server started on port 80");
    }

    void handleClient() {
      server.handleClient();
    }

  private:
    void handleRoot() {
      if (!LittleFS.exists("/index.html")) {
        server.send(404, "text/plain", "Error: index.html missing");
        return;
      }

      File file = LittleFS.open("/index.html", "r");
      String html = "";
      while (file.available()) {
        html += (char)file.read();
      }
      file.close();

      // Replace Placeholders
      html.replace("%TEMPERATURE%", String(em->temperature));
      html.replace("%LIGHT%", String(em->luminosity));
      html.replace("%UPTIME%", String(millis() / 1000));
      html.replace("%WHERE%", String(em->room));
      html.replace("%SSID%", String(em->WiFiSSID));
      html.replace("%MAC%", String(em->MAC));
      html.replace("%IP%", String(em->IP));
      html.replace("%COOLER%", em->coolerState ? "ON" : "OFF");
      html.replace("%HEATER%", em->heaterState ? "ON" : "OFF");
      html.replace("%LT%", String(em->lowThreshold));
      html.replace("%HT%", String(em->highThreshold));
      html.replace("%PRT_IP%", em->target_ip);
      html.replace("%PRT_PORT%", String(em->target_port));
      html.replace("%PRT_T%", String(em->target_sp));
      html.replace("%REPORT_IP%", em->report_ip);
      html.replace("%REPORT_PORT%", String(em->report_port));
      html.replace("%REPORT_T%", String(em->report_sp));
      server.send(200, "text/html", html);
    }

    void handleMqttPost() {
      // Prüfen, ob die Parameter vorhanden sind
      if (server.hasArg("ip") && server.hasArg("port") && server.hasArg("sp")) {
        // Aktualisiert die MQTT-Variablen
        em->target_ip = server.arg("ip");
        em->target_port = server.arg("port").toInt();
        em->target_sp = server.arg("sp").toInt();

        Serial.println("\n--- MQTT Broker Updated ---");
        Serial.printf("New Broker IP/Host: %s\n", em->target_ip.c_str());
        
        server.sendHeader("Location", "/");
        server.send(303); 
        
      } else {
        server.send(400, "text/plain", "Missing MQTT Parameters");
      }
    }

    void handleReportPost() {
      // Prüfen, ob die Parameter vorhanden sind
      if (server.hasArg("ip") && server.hasArg("port") && server.hasArg("sp")) {
        // Aktualisiert die HTTP-Report-Variablen
        em->report_ip = server.arg("ip");
        em->report_port = server.arg("port").toInt();
        em->report_sp = server.arg("sp").toInt();

        Serial.println("\n--- HTTP Report Host Updated ---");
        Serial.printf("New Report IP: %s\n", em->report_ip.c_str());
      
        
        server.sendHeader("Location", "/");
        server.send(303); 
        
      } else {
        server.send(400, "text/plain", "Missing HTTP Report Parameters");
      }
    }
};

#endif