#include "sensors.h"

#ifndef MOCK_SENSORS
#include <driver/adc.h>
#endif

static uint16_t readAdcPin(gpio_num_t pin) {
  #ifdef MOCK_SENSORS
  static uint16_t v = 1000;
  v = (v + 73) % 4096;
  return v;
  #else
  // Use Arduino analogRead on ESP32 which maps to ADC1/ADC2 based on pin
  return static_cast<uint16_t>(analogRead(static_cast<uint8_t>(pin)) & 0x0FFF);
  #endif
}

void setupSensors() {
  #ifndef MOCK_SENSORS
  analogReadResolution(12);
  pinMode(static_cast<uint8_t>(PIN_SOIL_MOISTURE), INPUT);
  pinMode(static_cast<uint8_t>(PIN_LDR), INPUT);
  #endif
}

bool readSensors(SensorReading& outReading) {
  outReading.soilRaw = readAdcPin(PIN_SOIL_MOISTURE);
  outReading.lightRaw = readAdcPin(PIN_LDR);
  // Simple mock temperature: map from millis
  outReading.temperatureC = 20.0f + (sin(millis() / 60000.0f) * 5.0f);
  return true;
}


