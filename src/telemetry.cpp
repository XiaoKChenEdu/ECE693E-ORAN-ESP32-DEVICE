#include "telemetry.h"
#include "config.h"
#include "network.h"
#include <WiFi.h>
#include <ArduinoJson.h>

unsigned long lastPublish = 0;
unsigned long messageCount = 0;
unsigned long lastHeartbeat = 0;

// Portable 32-bit random helper: prefer ESP hardware RNG on ESP32, otherwise use Arduino random()
static uint32_t getRandom32() {
#ifdef ESP32
    return esp_random();
#else
    uint32_t r = ((uint32_t)random() << 16) ^ (uint32_t)random();
    return r;
#endif
}

// ========================== LATENCY MEASUREMENT ==========================
long measureLatency() {
  unsigned long start = millis();
  IPAddress ip;
  int result = WiFi.hostByName("google.com", ip);
  if (result == 1) {
    return millis() - start;
  }
  return -1;
}

// ========================== SIMULATE TRAFFIC ==========================
long simulateScenarioTraffic(const ScenarioProfile& profile) {
    static uint8_t dummyData[1024];
    uint16_t chunkSize = profile.chunkSizeBytes;
    if (chunkSize == 0) return profile.requestKbps * 1000L;
    if (chunkSize > sizeof(dummyData)) chunkSize = sizeof(dummyData);

    unsigned long start = millis();
    uint32_t totalBytes = 0;

    for (uint16_t i = 0; i < profile.chunkCount; i++) {
        for (uint16_t j = 0; j < chunkSize; j += 4) {
            uint32_t randVal = getRandom32();
            dummyData[j] = randVal & 0xFF;
            dummyData[j + 1] = (randVal >> 8) & 0xFF;
            dummyData[j + 2] = (randVal >> 16) & 0xFF;
            dummyData[j + 3] = (randVal >> 24) & 0xFF;
        }
        totalBytes += chunkSize;
        if (profile.chunkDelayMicros > 0) delayMicroseconds(profile.chunkDelayMicros);
    }

    unsigned long duration = millis() - start;
    if (duration == 0) duration = 1;

    long throughput = (totalBytes * 8UL * 1000UL) / duration;
    long fallback = static_cast<long>(profile.requestKbps) * 1000L;
    if (throughput <= 0) throughput = fallback;

    // Blend measured and requested
    throughput = (throughput + fallback) / 2;

    // Apply jitter ±15%
    long variance = (fallback * 20L) / 100L;
    long jitter = random(-variance, variance + 1);
    throughput += jitter - (variance / 10); // slight negative bias keeps dips frequent

    if (random(0, 100) < 35) { // occasional burst of under-request traffic
      long dipPercent = random(5, 16); // 5-15% drop
      throughput -= (fallback * dipPercent) / 100L;
    }

    // HARD CAP: cannot exceed request and never go negative
    if (throughput > fallback) throughput = fallback;
    if (throughput < 0) throughput = fallback / 2;

    return throughput < 0 ? fallback : throughput;
}

// ========================== PUBLISH TELEMETRY ==========================
void publishTelemetry(const ScenarioProfile& activeScenario, unsigned long publishIntervalMs) {
    int rssi = WiFi.RSSI();
    long latency = measureLatency();
    if (latency < 0) latency = random(activeScenario.latencyFloorMs, activeScenario.latencyCeilMs + 1);

    long throughput = simulateScenarioTraffic(activeScenario);
    int jitter = random(activeScenario.jitterMinMs, activeScenario.jitterMaxMs + 1);

    // Ensure jitter does not push throughput above request
    if (throughput + jitter * 1000L / activeScenario.publishIntervalMs > activeScenario.requestKbps * 1000L) {
        jitter = 0;
    }

    StaticJsonDocument<400> doc;
    doc["device_id"] = DEVICE_ID;
    doc["device_type"] = DEVICE_TYPE;
    doc["scenario"] = activeScenario.key;
    doc["scenario_label"] = activeScenario.label;
    doc["rssi"] = rssi;
    doc["latency"] = latency;
    doc["throughput"] = throughput;
    doc["data_sent"] = activeScenario.dataSentBytes;
    doc["jitter"] = jitter;
    doc["priority"] = activeScenario.priority;
    doc["resource_request_kbps"] = activeScenario.requestKbps;
    doc["publish_interval_ms"] = publishIntervalMs;
    doc["timestamp"] = millis() / 1000;
    doc["message_count"] = messageCount++;

    char buffer[400];
    serializeJson(doc, buffer);

    if (mqtt.publish(MQTT_TOPIC, buffer)) {
        char _log[200];
        snprintf(_log, sizeof(_log), "📊 [%lu][%s] RSSI:%ddBm | Lat:%ldms | Tput:%.1fKbps | Request:%uKbps\n",
                 messageCount,
                 activeScenario.label,
                 rssi,
                 latency,
                 throughput / 1000.0,
                 activeScenario.requestKbps);
        Serial.print(_log);
    } else {
        Serial.println("✗ Publish failed");
    }
}

// ========================== HEARTBEAT ==========================
void logHeartbeat() {
    unsigned long now = millis();
    if (now - lastHeartbeat < HEARTBEAT_INTERVAL_MS) return;
    lastHeartbeat = now;

    bool wifiUp = WiFi.status() == WL_CONNECTED;
    int rssi = wifiUp ? WiFi.RSSI() : 0;
    bool mqttUp = mqtt.connected();
    unsigned long freeHeap = 0;
#ifdef ESP32
    freeHeap = ESP.getFreeHeap();
#endif

        char _hb[160];
        snprintf(_hb, sizeof(_hb), "ℹ️ Heartbeat [%lus] WiFi:%s", now / 1000, wifiUp ? "OK" : "LOST");
        Serial.print(_hb);
        if (wifiUp) {
            snprintf(_hb, sizeof(_hb), " (%ddBm)", rssi);
            Serial.print(_hb);
        }
        snprintf(_hb, sizeof(_hb), " | MQTT:%s | Heap:%luB | Msg:%lu\n",
                                    mqttUp ? "OK" : "DOWN",
                                    static_cast<unsigned long>(freeHeap),
                                    messageCount);
        Serial.print(_hb);
}
