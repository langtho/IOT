// WiFi Handler
// Handles connection to WiFi using WiFiMulti (tries multiple networks)

#ifndef WIFI_UTILS_H
#define WIFI_UTILS_H

#include <WiFi.h>
#include <WiFiMulti.h>

// Connection parameters
#define USE_SERIAL Serial
#define WiFiMaxTry 10
#define SaveDisconnectTime 1000

// Function declarations
void setup_Wifi();
void wificonnect_multi(String hostname);
String translateEncryptionType(wifi_auth_mode_t encryptionType);

// Main setup function for WiFi
void setup_Wifi() {
  while (!Serial);

  String hostname = "ESP32 Thomas Lang";

  wificonnect_multi(hostname);

  if (WiFi.status() == WL_CONNECTED) {
    USE_SERIAL.print("\nWiFi connected : yes ! \n");
  
  } else {
    USE_SERIAL.print("\n Wifi connected : no ! \n");
  }
}

// Try to connect to multiple networks
// Will restart ESP if all attempts fail
void wificonnect_multi(String hostname) {
  int nbtry = 0;

  WiFiMulti wm;

  // Add all available networks here
  wm.addAP("IOT", "iotmiage"); 
  wm.addAP("Pixel_7119", "0649855899");
  wm.addAP("SFR_08A0","yfwh3yms74zmxy3vwt98");
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true);

  WiFi.setHostname(hostname.c_str());

  // Try to connect, max WiFiMaxTry attempts
  while (wm.run() != WL_CONNECTED && (nbtry < WiFiMaxTry)) {
    USE_SERIAL.printf("\nAttempting %d to connect AP", nbtry);
    delay(SaveDisconnectTime);
    USE_SERIAL.print(".");
    nbtry++;
  }

  if (wm.run()== WL_CONNECTED) {
    USE_SERIAL.printf("\nWifi Multi connected on %s !", WiFi.SSID().c_str());
   
  } else {
    // If we cant connect, restart the ESP
    USE_SERIAL.println("\nFailed to connect to WiFi after max retries. Restarting...");
    ESP.restart();
  }
}

// Helper function to get encryption type as string
String translateEncryptionType(wifi_auth_mode_t encryptionType) {
  switch (encryptionType) {
    case (WIFI_AUTH_OPEN):
      return "Open";
    case (WIFI_AUTH_WEP):
      return "WEP";
    case (WIFI_AUTH_WPA_PSK):
      return "WPA_PSK";
    case (WIFI_AUTH_WPA2_PSK):
      return "WPA2_PSK";
    case (WIFI_AUTH_WPA_WPA2_PSK):
      return "WPA_WPA2_PSK";
    case (WIFI_AUTH_WPA2_ENTERPRISE):
      return "WPA2_ENTERPRISE";
    default:
      return "UNKNOWN";
  }
}



#endif // WIFI_UTILS_H