#include <Arduino.h>
#include "config.h"
#include "scenario.h"
#include "network.h"
#include "telemetry.h"

// ========================== GLOBAL STATE ==========================
ScenarioProfile activeScenario = resolveScenarioProfile(String(TRAFFIC_SCENARIO));
unsigned long publishIntervalMs = activeScenario.publishIntervalMs;

// ========================== HELPER FUNCTIONS ==========================
void printConfig() {
    String separator = "";
    for (int i = 0; i < 60; i++) separator += "=";
    Serial.println(separator);
    Serial.println("LOAD DEVICE CONFIGURATION");
    Serial.println(separator);
    Serial.println("WiFi SSID:      " + String(WIFI_SSID));
    Serial.println("MQTT Broker:    " + String(MQTT_BROKER) + ":" + String(MQTT_PORT));
    Serial.println("Device ID:      " + String(DEVICE_ID));
    Serial.println("Device Type:    " + String(DEVICE_TYPE));
    Serial.printf("Target Request: %u Kbps\n", activeScenario.requestKbps);
    Serial.printf("Publish Every:  %lu ms\n", publishIntervalMs);
    Serial.println(separator);
}

// ========================== SETUP & LOOP ==========================
void setup() {
    Serial.begin(115200);
    delay(1000);

    // Seed PRNG and add a small randomized startup delay so multiple devices
    // don't all hit the broker at the exact same time after flashing.
    randomSeed(esp_random());
    delay(random(0, 2000));

    printConfig();
    connectWiFi();
    
    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    mqtt.setBufferSize(512);
    connectMQTT();
    
    Serial.println("✓ System Ready\n");
}

void loop() {
    if (!mqtt.connected()) {
        unsigned long now = millis();
        if (now - lastReconnect > MQTT_RETRY_DELAY) {
            lastReconnect = now;
            connectMQTT();
        }
    }
    mqtt.loop();
    logHeartbeat();

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("✗ WiFi lost - reconnecting...");
        connectWiFi();
        connectMQTT();
    }

    unsigned long now = millis();
    if (now - lastPublish >= publishIntervalMs) {
        lastPublish = now;
        publishTelemetry(activeScenario, publishIntervalMs);
    }
}
