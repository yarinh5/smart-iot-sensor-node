#pragma once

#include <Arduino.h>

// Sensor pins (adjust for your hardware)
// Soil moisture on ADC pin
static const gpio_num_t PIN_SOIL_MOISTURE = GPIO_NUM_34; // input only
// LDR (light sensor) on ADC pin
static const gpio_num_t PIN_LDR = GPIO_NUM_35; // input only

// LoRa SX1276/78 default pins for common Heltec/TTGO modules (adjust as needed)
static const int LORA_PIN_NSS = 18;  // CS
static const int LORA_PIN_DIO0 = 26; // DIO0/IRQ
static const int LORA_PIN_RESET = 14; // RST
static const int LORA_PIN_SCLK = 5;  // SCK
static const int LORA_PIN_MISO = 19; // MISO
static const int LORA_PIN_MOSI = 27; // MOSI

// Application tunables
static const TickType_t SENSOR_SAMPLE_PERIOD_TICKS = pdMS_TO_TICKS(5000); // 5s
static const TickType_t LORA_SEND_PERIOD_TICKS = pdMS_TO_TICKS(10000);    // 10s
static const uint32_t DEEP_SLEEP_SECONDS = 60; // 1 minute between wakeups when LOW_POWER_MODE

// BLE settings
static const char* BLE_DEVICE_NAME = "SmartSensorNode";

// Queue sizing
static const size_t SENSOR_QUEUE_LENGTH = 8;

struct SensorReading {
  uint32_t sequence;
  uint32_t timestampMs;
  float temperatureC;
  uint16_t soilRaw;
  uint16_t lightRaw;
};


