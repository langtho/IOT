// HTTP Handler
// Sends JSON data to the reporting server via POST

#ifndef HTTP_UTILS
#define HTTP_UTILS
#include <HTTPClient.h>
#include <WiFi.h>

// Send ESP data as JSON to the report server
void sendHttpPostRequestWithJson(String payload, esp_model* em) {
  // Check wifi first
  if (WiFi.status() != WL_CONNECTED) {
    USE_SERIAL.println("WiFi is not connected.");
    return;
  }

  HTTPClient http;

  // Build the URL from config
  String serverPath = "http://" + em->report_ip + ":" + String(em->report_port) + "/esp";
  
  http.begin(serverPath);
  http.addHeader("Content-Type", "application/json");

  String jsonPayload = payload;

  // Debug output
  /*
  USE_SERIAL.println("\n***  POST ***");
  USE_SERIAL.print("URL: ");
  USE_SERIAL.println(serverPath);
  USE_SERIAL.print("Payload (JSON): ");
  USE_SERIAL.println(jsonPayload);
  */

  // Send the POST request
  int httpResponseCode = http.POST(jsonPayload);

  USE_SERIAL.print("HTTP Response Code: ");
  USE_SERIAL.println(httpResponseCode);

  if (httpResponseCode > 0) {
    USE_SERIAL.println("\n--- Server Response Body ---");
    String payload = http.getString();
    USE_SERIAL.println(payload);
    
  } else {
    // Error handling
    USE_SERIAL.print("HTTP Request Error: ");
    USE_SERIAL.println(http.errorToString(httpResponseCode));
  }

  http.end();
}

#endif