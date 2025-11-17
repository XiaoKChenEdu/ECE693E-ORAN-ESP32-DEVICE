# ESP32 Bandwidth Load Device

Simulates a bandwidth device with configurable traffic scenarios for testing network performance and fairness in O-RAN environments.

## Project Structure

```
├── include/
│   ├── config.h       # Configuration constants and defines
│   ├── scenario.h     # Traffic scenario profiles
│   ├── network.h      # WiFi and MQTT connection management
│   └── telemetry.h    # Telemetry publishing and metrics
├── src/
│   ├── config.cpp     # Configuration implementations
│   ├── scenario.cpp   # Scenario profile implementations
│   ├── network.cpp    # Network connection logic
│   ├── telemetry.cpp  # Telemetry and traffic simulation
│   └── main.cpp       # Main application entry point
└── platformio.ini     # PlatformIO configuration
```

## Setup

1. Copy environment file:
```bash
cp .env.example .env
```

2. Edit `.env` with your configuration:
```bash
WIFI_SSID = YourNetworkName
WIFI_PASSWORD = YourPassword
MQTT_BROKER = 192.168.1.100  # Your Raspberry Pi IP
TRAFFIC_SCENARIO = streaming  # texting | gaming | streaming
```

3. Build and upload:
```bash
pio run --target upload
```

4. Monitor serial output:
```bash
pio device monitor
```

## Behavior
- Publishes telemetry every 2/2.5/5 seconds (depending on scenario)
- Simulates scenario-specific bandwidth demand (texting, gaming, streaming)
- Sends requested resource share for fairness analysis
- Priority-based traffic management
- Reports: RSSI, latency, throughput, jitter, message count

## Code Architecture

The project uses a modular architecture for maintainability and scalability:

- **config.h/cpp**: Centralized configuration management (WiFi, MQTT, timing constants)
- **scenario.h/cpp**: Traffic scenario profiles with configurable parameters
- **network.h/cpp**: WiFi and MQTT connection handling with retry logic
- **telemetry.h/cpp**: Telemetry data collection, traffic simulation, and publishing
- **main.cpp**: Application orchestration and main loop

This structure allows easy extension of new scenarios, network protocols, or telemetry metrics without affecting other components.

### Traffic Scenarios

| Scenario   | Priority | Publish Interval | Target Request | Description |
|------------|----------|-----------------|----------------|-------------|
| `texting`  | low      | 5s              | ~50 Kbps       | Sporadic chat-style packets with low jitter |
| `gaming`   | medium   | 2.5s            | ~400 Kbps      | Near-real-time interactions with moderate jitter |
| `streaming`| high     | 2s              | ~1200 Kbps     | Continuous high-bitrate traffic mirroring video |

Set `TRAFFIC_SCENARIO` in `.env` to switch the device profile before flashing. The reported telemetry includes both the observed throughput and the requested share so the dashboard can compare equal-resource expectations versus actual consumption.

## Extending the Project

### Adding a New Traffic Scenario

Edit `src/scenario.cpp` and add a new profile in `resolveScenarioProfile()`:

```cpp
if (scenario == "voip") {
  return makeProfile(
    "voip",           // key
    "VoIP Call",      // label
    "high",           // priority
    256,              // chunkSizeBytes
    16,               // chunkCount
    800,              // chunkDelayMicros
    3,                // jitterMinMs
    10,               // jitterMaxMs
    1000,             // publishIntervalMs
    200,              // requestKbps
    40,               // latencyFloorMs
    100               // latencyCeilMs
  );
}
```

### Customizing Network Behavior

Modify connection parameters in `src/config.cpp`:
- `MQTT_RETRY_DELAY` - Time between MQTT reconnection attempts
- `WIFI_RETRY_WINDOW_MS` - WiFi connection timeout window
- `MQTT_CONNECT_ATTEMPTS` - Maximum MQTT connection retries
- `HEARTBEAT_INTERVAL_MS` - System status logging frequency

### Adding New Telemetry Metrics

Extend `publishTelemetry()` in `src/telemetry.cpp` to include additional data points in the JSON payload.