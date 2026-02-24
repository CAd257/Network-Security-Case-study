// MAC Address Finder Sketch
#include "WiFi.h"

void setup(){
  // Initialize Serial Monitor
  Serial.begin(115200);
  
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_MODE_STA);

  // Print the MAC address
  Serial.println("MAC Address: " + WiFi.macAddress());
}

void loop(){
  // The loop is empty
}