// SENDER CODE
#include <esp_now.h>
#include <WiFi.h>

// <<<< REPLACE WITH YOUR RECEIVER'S MAC ADDRESS >>>>
uint8_t broadcastAddress[] = {0x3C, 0x71, 0xBF, 0x8A, 0x2D, 0x1A};

// Define a data structure to send data. Must be the same on both sender and receiver.
typedef struct struct_message {
  char command = 'T'; // 'T' stands for Toggle
} struct_message;

// Create a variable of the structure
struct_message myData;

// Peer info
esp_now_peer_info_t peerInfo;

void setup() {
  Serial.begin(115200);
  
  // Set device as a Wi-Fi Station
  WiFi.mode(WIFI_STA);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register the receiver as a peer
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  
  // Add peer        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
}

void loop() {
  // Send the message via ESP-NOW
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  } else {
    Serial.println("Error sending the data");
  }
  
  // Wait 2 seconds before sending again
  delay(2000);
}