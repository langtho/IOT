// Hardware Controller Header
// Declarations for all sensor and actuator functions

#ifndef HardControllerH  
#define HardControllerH

#include "DallasTemperature.h"
#include "OneWire.h"
#include "Adafruit_NeoPixel.h"
#include <Arduino.h>
#include "MakeJSON.h"

// External variables defined in regul.ino
extern const int TEMPERATURE_PIN;
extern const int RADIATEUR_PIN;
extern const int CLIM_PIN;
extern const int FANPIN;
extern const int LightSensor_PIN;
extern const int ONBOARD_PIN;
extern const int LED_STRIP_PIN;
extern const int light_threshold;
extern Adafruit_NeoPixel strip;
extern DallasTemperature tempSensor;
extern esp_model* em;

// Loop functions for each sensor/actuator
void temp_sensor_loop();
void led_strip_loop();
void radiateur_loop();
void clim_loop();   
void fan_loop();
void light_sensor_loop();
void onboard_loop();
void occupancy_loop();

#endif