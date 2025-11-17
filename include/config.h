#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ========================== WIFI CONFIGURATION ==========================
#ifndef WIFI_SSID
#error "WIFI_SSID not defined. Check .env file"
#endif

#ifndef WIFI_PASSWORD
#error "WIFI_PASSWORD not defined. Check .env file"
#endif

// ========================== MQTT CONFIGURATION ==========================
#ifndef MQTT_BROKER
#error "MQTT_BROKER not defined. Check .env file"
#endif
  
#ifndef MQTT_PORT
#define MQTT_PORT 1883
#endif

#ifndef DEVICE_ID
#define DEVICE_ID "esp32_heavy"
#endif

#ifndef DEVICE_TYPE
#define DEVICE_TYPE "streaming"
#endif

#ifndef TRAFFIC_SCENARIO
#define TRAFFIC_SCENARIO "streaming"
#endif

// ========================== MQTT TOPICS ==========================
extern const char* MQTT_TOPIC;

// ========================== TIMING CONSTANTS ==========================
extern const unsigned long MQTT_RETRY_DELAY;
extern const unsigned long HEARTBEAT_INTERVAL_MS;
extern const unsigned long WIFI_RETRY_WINDOW_MS;
extern const uint8_t MQTT_CONNECT_ATTEMPTS;

#endif // CONFIG_H
