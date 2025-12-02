
//Library imports
#include "HardwareController.h"

//Temperature Sensor control logic
void temp_sensor_loop(){
  float t;
  tempSensor.requestTemperaturesByIndex(0);
  t = tempSensor.getTempCByIndex(0);
  em->temperature=t;

}

//LED Strip control logic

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

//Heater control logic (LED as indicator)
void radiateur_loop(){
  if(em->temperature<em->lowThreshold){
    digitalWrite(RADIATEUR_PIN,HIGH);
    em->heaterState=true;
  }else{
    digitalWrite(RADIATEUR_PIN,LOW);
    em->heaterState=false;
  }
}

//Cli,atisation control logic (LED as indicator)
void clim_loop(){
  if(em->temperature>em->highThreshold){
    digitalWrite(CLIM_PIN,HIGH);
    em->coolerState=true;
    
  }else{
    digitalWrite(CLIM_PIN,LOW);
    em->coolerState=false;
  }
}

//Fan control logic (PWM)
void fan_loop(){
  
  if(em->temperature>em->highThreshold){
    float fan_speed_float= 50+(em->temperature-em->highThreshold)*10;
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

//Light sensor control logic
void light_sensor_loop(){
  int sensorValue;
  sensorValue=analogRead(LightSensor_PIN);
  em->luminosity=sensorValue;
}


//Occupancy control logic (updates em->isOccupied)
void occupancy_loop(){
  if (em->luminosity > light_threshold) {
    em->isOccupied = true;
  } else {
    em->isOccupied = false;
  }
}

void onboard_loop(){
  // 1. Update the fire detection status 
  if(em->temperature > em->highThreshold && em->luminosity < light_threshold){
    em->fireDetected = true;
  } else {
    em->fireDetected = false;
  }

  // 2. Control the LED based on the Hotspot status 
  if(em->isHotspot){
    digitalWrite(ONBOARD_PIN,HIGH);
  }else{
    digitalWrite(ONBOARD_PIN,LOW); 
  }
}

