#include "scenario.h"
#include "config.h"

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
                           uint16_t latencyCeil) {
  ScenarioProfile profile = {
    key,
    label,
    priority,
    chunkSize,
    chunkCount,
    chunkDelay,
    static_cast<uint32_t>(chunkSize) * chunkCount,
    jitterMin,
    jitterMax,
    intervalMs,
    requestKbps,
    latencyFloor,
    latencyCeil
  };
  return profile;
}

ScenarioProfile resolveScenarioProfile(String scenario) {
  scenario.toLowerCase();

  if (scenario == "texting") {
    return makeProfile(
      "texting",
      "Texting",
      "low",
      64,
      8,
      1500,
      2,
      8,
      5000,
      50,
      120,
      250
    );
  }

  if (scenario == "gaming") {
    return makeProfile(
      "gaming",
      "Gaming",
      "medium",
      512,
      24,
      600,
      5,
      15,
      2500,
      400,
      60,
      140
    );
  }

  // Default to streaming
  return makeProfile(
    "streaming",
    "Streaming",
    "high",
    1024,
    48,
    120,
    5,
    20,
    2000,
    1200,
    50,
    120
  );
}
