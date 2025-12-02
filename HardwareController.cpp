// Hardware Controller
// Contains all the loop functions for sensors and actuators

#include "HardwareController.h"

// Read temperature from Dallas DS18B20 sensor
void temp_sensor_loop(){
  float t;
  tempSensor.requestTemperaturesByIndex(0);
  t = tempSensor.getTempCByIndex(0);
  em->temperature=t;
}

// LED strip shows the temperature status
// Blue = cold, Green = ok, Red = hot
void led_strip_loop(){
  if( em->temperature<em->lowThreshold){
    uint32_t blue = strip.Color(0, 0, 255);
    strip.fill(blue);

  }else if( em->temperature>em->highThreshold){
    uint32_t red = strip.Color(0, 255, 0);
    strip.fill(red);

  }else{
    uint32_t green = strip.Color(255, 0, 0);
    strip.fill(green);
  }  
  strip.show();
}

// Turn on heater if temperature is below threshold
void radiateur_loop(){
  if(em->temperature<em->lowThreshold){
    digitalWrite(RADIATEUR_PIN,HIGH);
    em->heaterState=true;
  }else{
    digitalWrite(RADIATEUR_PIN,LOW);
    em->heaterState=false;
  }
}

// Turn on AC if temperature is above threshold
void clim_loop(){
  if(em->temperature>em->highThreshold){
    digitalWrite(CLIM_PIN,HIGH);
    em->coolerState=true;
    
  }else{
    digitalWrite(CLIM_PIN,LOW);
    em->coolerState=false;
  }
}

// Fan speed is proportional to how hot it is
// Starts at 50, increases by 10 for each degree above threshold
void fan_loop(){
  
  if(em->temperature>em->highThreshold){
    float fan_speed_float= 50+(em->temperature-em->highThreshold)*10;
    // Cap at 255 (max PWM value)
    if (fan_speed_float > 255.0) {
            fan_speed_float = 255.0;
    }
    int fan_speed = (int)fan_speed_float;

    ledcWrite(FANPIN,fan_speed); 
    em->fanSpeed=fan_speed;
  }else{
    ledcWrite(FANPIN,0);
    em->fanSpeed=0; 
  } 
}

// Read light sensor value (analog)
void light_sensor_loop(){
  int sensorValue;
  sensorValue=analogRead(LightSensor_PIN);
  em->luminosity=sensorValue;
}

// Room is considered occupied if light is above threshold
void occupancy_loop(){
  if (em->luminosity > light_threshold) {
    em->isOccupied = true;
  } else {
    em->isOccupied = false;
  }
}

// Handles fire detection and hotspot LED indicator
void onboard_loop(){
  // Fire detection: high temp + dark room = possible fire
  if(em->temperature > em->highThreshold && em->luminosity < light_threshold){
    em->fireDetected = true;
  } else {
    em->fireDetected = false;
  }

  // Onboard LED shows if we are the hotspot in the area
  if(em->isHotspot){
    digitalWrite(ONBOARD_PIN,HIGH);
  }else{
    digitalWrite(ONBOARD_PIN,LOW); 
  }
}

