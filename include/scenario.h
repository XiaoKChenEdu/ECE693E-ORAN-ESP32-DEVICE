#ifndef SCENARIO_H
#define SCENARIO_H

#include <Arduino.h>

// ========================== SCENARIO PROFILE ==========================
struct ScenarioProfile {
  const char* key;
  const char* label;
  const char* priority;
  uint16_t chunkSizeBytes;
  uint16_t chunkCount;
  uint16_t chunkDelayMicros;
  uint32_t dataSentBytes;
  uint16_t jitterMinMs;
  uint16_t jitterMaxMs;
  uint16_t publishIntervalMs;
  uint16_t requestKbps;
  uint16_t latencyFloorMs;
  uint16_t latencyCeilMs;
};

// ========================== FUNCTION DECLARATIONS ==========================
ScenarioProfile makeProfile(const char* key,
                           const char* label,
                           const char* priority,
                           uint16_t chunkSize,
                           uint16_t chunkCount,
                           uint16_t chunkDelay,
                           uint16_t jitterMin,
                           uint16_t jitterMax,
                           uint16_t intervalMs,
                           uint16_t requestKbps,
                           uint16_t latencyFloor,
                           uint16_t latencyCeil);

ScenarioProfile resolveScenarioProfile(String scenario);

#endif // SCENARIO_H
