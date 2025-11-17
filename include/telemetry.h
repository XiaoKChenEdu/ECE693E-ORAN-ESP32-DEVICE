#ifndef TELEMETRY_H
#define TELEMETRY_H

#include <Arduino.h>
#include "scenario.h"

// ========================== GLOBAL VARIABLES ==========================
extern unsigned long lastPublish;
extern unsigned long messageCount;
extern unsigned long lastHeartbeat;

// ========================== FUNCTION DECLARATIONS ==========================
long measureLatency();
long simulateScenarioTraffic(const ScenarioProfile& profile);
void publishTelemetry(const ScenarioProfile& activeScenario, unsigned long publishIntervalMs);
void logHeartbeat();

#endif // TELEMETRY_H
