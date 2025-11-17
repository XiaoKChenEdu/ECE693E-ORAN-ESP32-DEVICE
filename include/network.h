#ifndef NETWORK_H
#define NETWORK_H

#include <WiFi.h>
#include <PubSubClient.h>

// ========================== GLOBAL NETWORK OBJECTS ==========================
extern WiFiClient espClient;
extern PubSubClient mqtt;

// ========================== TIMING VARIABLES ==========================
extern unsigned long lastReconnect;

// ========================== FUNCTION DECLARATIONS ==========================
const char* wifiStatusToString(wl_status_t status);
bool probeBroker(uint8_t attempts = 3, uint16_t timeoutSeconds = 2);
void connectWiFi();
void connectMQTT();

#endif // NETWORK_H
