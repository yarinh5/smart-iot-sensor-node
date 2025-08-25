#include <Arduino.h>
#include "config.h"

// Forward declarations for task entry points
void sensorTask(void* pvParameters);
void loraTask(void* pvParameters);
void powerTask(void* pvParameters);
void bleTask(void* pvParameters);

// Global handles
QueueHandle_t g_sensorQueue = nullptr;
TaskHandle_t g_sensorTaskHandle = nullptr;
TaskHandle_t g_loraTaskHandle = nullptr;
TaskHandle_t g_powerTaskHandle = nullptr;
TaskHandle_t g_bleTaskHandle = nullptr;

extern void setupSensors();
extern bool readSensors(SensorReading& outReading);
extern void setupLora();
extern bool loraSend(const SensorReading& reading);
extern void setupPower();
extern void enterDeepSleep();
extern void setupBle();

static void printReading(const SensorReading& r) {
  Serial.printf("#%lu t=%lu ms temp=%.2fC soil=%u light=%u\n",
                static_cast<unsigned long>(r.sequence),
                static_cast<unsigned long>(r.timestampMs),
                r.temperatureC, r.soilRaw, r.lightRaw);
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("Smart IoT Sensor Node starting...");

  // Initialize modules
  setupSensors();
  setupLora();
  setupPower();
  #ifdef ENABLE_BLE
  setupBle();
  #endif

  // Create queue for sensor readings
  g_sensorQueue = xQueueCreate(SENSOR_QUEUE_LENGTH, sizeof(SensorReading));
  if (!g_sensorQueue) {
    Serial.println("Failed to create sensor queue");
    while (true) { delay(1000); }
  }

  // Create tasks
  BaseType_t ok;
  ok = xTaskCreatePinnedToCore(sensorTask, "sensor", 4096, nullptr, 2, &g_sensorTaskHandle, APP_CPU_NUM);
  if (ok != pdPASS) Serial.println("Failed to create sensorTask");
  ok = xTaskCreatePinnedToCore(loraTask, "lora", 6144, nullptr, 2, &g_loraTaskHandle, APP_CPU_NUM);
  if (ok != pdPASS) Serial.println("Failed to create loraTask");
  ok = xTaskCreatePinnedToCore(powerTask, "power", 4096, nullptr, 1, &g_powerTaskHandle, APP_CPU_NUM);
  if (ok != pdPASS) Serial.println("Failed to create powerTask");
  #ifdef ENABLE_BLE
  ok = xTaskCreatePinnedToCore(bleTask, "ble", 6144, nullptr, 1, &g_bleTaskHandle, APP_CPU_NUM);
  if (ok != pdPASS) Serial.println("Failed to create bleTask");
  #endif
}

void loop() {
  // Nothing here; work is done by FreeRTOS tasks
  vTaskDelay(pdMS_TO_TICKS(1000));
}

void sensorTask(void* pvParameters) {
  (void)pvParameters;
  SensorReading reading{};
  uint32_t sequence = 0;
  TickType_t lastWake = xTaskGetTickCount();

  for (;;) {
    vTaskDelayUntil(&lastWake, SENSOR_SAMPLE_PERIOD_TICKS);
    reading.sequence = sequence++;
    reading.timestampMs = millis();
    if (readSensors(reading)) {
      printReading(reading);
      xQueueSend(g_sensorQueue, &reading, 0);
    }
  }
}

void loraTask(void* pvParameters) {
  (void)pvParameters;
  SensorReading reading{};
  TickType_t lastWake = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&lastWake, LORA_SEND_PERIOD_TICKS);
    // Pull the latest reading if available
    while (uxQueueMessagesWaiting(g_sensorQueue) > 1) {
      xQueueReceive(g_sensorQueue, &reading, 0);
    }
    if (xQueueReceive(g_sensorQueue, &reading, 0) == pdTRUE) {
      bool sent = loraSend(reading);
      Serial.printf("LoRa send %s\n", sent ? "OK" : "FAIL");
    }
  }
}

void powerTask(void* pvParameters) {
  (void)pvParameters;
  for (;;) {
    #ifdef LOW_POWER_MODE
    // Enter deep sleep periodically. Device will reboot after wake.
    Serial.printf("Entering deep sleep for %lus...\n", (unsigned long)DEEP_SLEEP_SECONDS);
    delay(100);
    enterDeepSleep();
    #else
    vTaskDelay(pdMS_TO_TICKS(30000));
    #endif
  }
}

void bleTask(void* pvParameters) {
  (void)pvParameters;
  #ifdef ENABLE_BLE
  // BLE handled internally in callbacks; keep task alive
  for (;;) { vTaskDelay(pdMS_TO_TICKS(1000)); }
  #else
  vTaskDelete(nullptr);
  #endif
}


