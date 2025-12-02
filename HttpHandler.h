#ifndef HTTP_UTILS
#define HTTP_UTILS
#include <HTTPClient.h>
#include <WiFi.h>

void sendHttpPostRequestWithJson(String payload, esp_model* em) {
  if (WiFi.status() != WL_CONNECTED) {
    USE_SERIAL.println("WiFi is not connected.");
    return;
  }

  HTTPClient http;

  String serverPath = "http://" + em->report_ip + ":" + String(em->report_port) + "/esp";
  
  http.begin(serverPath);
 
  http.addHeader("Content-Type", "application/json");

  String jsonPayload = payload;

  USE_SERIAL.println("\n***  POST ***");
  USE_SERIAL.print("URL: ");
  USE_SERIAL.println(serverPath);
  USE_SERIAL.print("Payload (JSON): ");
  USE_SERIAL.println(jsonPayload);
  

  int httpResponseCode = http.POST(jsonPayload);

  USE_SERIAL.print("HTTP Response Code: ");
  USE_SERIAL.println(httpResponseCode);

  if (httpResponseCode > 0) {
    USE_SERIAL.println("\n--- Server Response Body ---");
    String payload = http.getString();
    USE_SERIAL.println(payload);
    
  } else {
    USE_SERIAL.print("Fehler bei HTTP-Anfrage: ");
    USE_SERIAL.println(http.errorToString(httpResponseCode));
  }


  http.end();
}
#endif