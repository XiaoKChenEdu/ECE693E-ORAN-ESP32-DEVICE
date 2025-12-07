#include "network.h"
#include "config.h"

WiFiClient espClient;
PubSubClient mqtt(espClient);
unsigned long lastReconnect = 0;

const char* wifiStatusToString(wl_status_t status) {
  switch (status) {
    case WL_NO_SHIELD: return "NO_SHIELD";
    case WL_IDLE_STATUS: return "IDLE";
    case WL_NO_SSID_AVAIL: return "NO_SSID";
    case WL_SCAN_COMPLETED: return "SCAN_DONE";
    case WL_CONNECTED: return "CONNECTED";
    case WL_CONNECT_FAILED: return "CONNECT_FAILED";
    case WL_CONNECTION_LOST: return "CONNECTION_LOST";
    case WL_DISCONNECTED: return "DISCONNECTED";
    default: return "UNKNOWN";
  }
}

bool probeBroker(uint8_t attempts, uint16_t timeoutSeconds) {
  for (uint8_t i = 0; i < attempts; i++) {
    WiFiClient probe;
    probe.setTimeout(timeoutSeconds);
    Serial.printf("Probing MQTT broker %s:%d (%d/%d)...", MQTT_BROKER, MQTT_PORT, i + 1, attempts);
    if (probe.connect(MQTT_BROKER, MQTT_PORT)) {
      Serial.println(" reachable");
      probe.stop();
      return true;
    }
    Serial.println(" unreachable");
    probe.stop();
    delay(1000);
  }
  Serial.println("MQTT broker still unreachable after probes.");
  return false;
}

void connectWiFi() {
  Serial.printf("Connecting to WiFi SSID '%s'", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < WIFI_RETRY_WINDOW_MS) {
    delay(500);
    attempts++;
    if (attempts % 6 == 0) {
      Serial.printf("\n  status=%s (attempt %d)", wifiStatusToString(WiFi.status()), attempts);
    } else {
      Serial.print(".");
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi Connected");
    Serial.print("  IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("  Signal: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm");
  } else {
    unsigned long elapsed = millis() - start;
    Serial.printf("\n✗ WiFi Failed after %lu ms (%s). Will retry soon.\n",
                  elapsed,
                  wifiStatusToString(WiFi.status()));
  }
}

void connectMQTT() {
  if (!probeBroker()) {
    Serial.println("Will retry broker probe before reconnecting.");
    return;
  }

  // Small randomized jitter to avoid thundering herd when many devices boot at once
  delay(random(0, 1200));

  uint8_t attempts = 0;
  // Build a semi-unique client id: configured DEVICE_ID + last 3 bytes of MAC
  uint64_t mac = ESP.getEfuseMac();
  char clientId[40];
  snprintf(clientId, sizeof(clientId), "%s_%06X", DEVICE_ID, (unsigned int)(mac & 0xFFFFFF));

  while (!mqtt.connected() && attempts < MQTT_CONNECT_ATTEMPTS) {
    Serial.print("Connecting to MQTT as '");
    Serial.print(clientId);
    Serial.print("'...");

    if (mqtt.connect(clientId)) {
      Serial.println(" ✓");
      return;
    }

    int8_t rc = mqtt.state();
    Serial.printf(" ✗ (rc=%d)\n", rc);
    attempts++;

    // Exponential-ish backoff (capped)
    unsigned long backoff = 2000UL * attempts;
    if (backoff > 15000UL) backoff = 15000UL;
    delay(backoff);
  }

  if (!mqtt.connected()) {
    Serial.printf("MQTT connection failed after %d attempts. Will retry in %lus.\n",
                  MQTT_CONNECT_ATTEMPTS,
                  MQTT_RETRY_DELAY / 1000);
  }
}
