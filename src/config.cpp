#include "config.h"

// ========================== MQTT TOPICS ==========================
const char* MQTT_TOPIC = "iot/telemetry";

// ========================== TIMING CONSTANTS ==========================
const unsigned long MQTT_RETRY_DELAY = 5000;
const unsigned long HEARTBEAT_INTERVAL_MS = 3000;
const unsigned long WIFI_RETRY_WINDOW_MS = 15000;
const uint8_t MQTT_CONNECT_ATTEMPTS = 5;
