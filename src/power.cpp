#include "config.h"
#include "power.h"

void setupPower() {
  // Placeholder for enabling power domains, disabling unused peripherals, etc.
}

void enterDeepSleep() {
  #ifdef LOW_POWER_MODE
  esp_sleep_enable_timer_wakeup((uint64_t)DEEP_SLEEP_SECONDS * 1000000ULL);
  Serial.flush();
  esp_deep_sleep_start();
  #endif
}


