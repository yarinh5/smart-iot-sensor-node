## Smart IoT Sensor Node with RTOS & LoRa (ESP32 + FreeRTOS)

### Overview
ESP32-based IoT node demonstrating FreeRTOS tasking for sensors, LoRa telemetry, power management (deep sleep), and optional BLE configuration. Works with real hardware or mock mode.

### Hardware (example)
- ESP32-DevKitC or TTGO/Heltec LoRa board
- Soil moisture sensor → `GPIO34` (ADC)
- LDR (light) → `GPIO35` (ADC)
- Optional SX1276 LoRa (TTGO/Heltec usually built-in) → pins in `include/config.h`

### Features
- FreeRTOS tasks: sensors, LoRa, power, optional BLE
- Queue between sensor and LoRa tasks
- Deep sleep mode (optional)
- Mock sensors and mock LoRa when hardware is missing

### Getting Started
1) Install PlatformIO (VS Code extension)
2) Open this folder and build/upload
3) Configure flags in `platformio.ini`:
   - `-D MOCK_SENSORS` to simulate sensors
   - `-D HAS_LORA` to enable RadioLib + SPI pins
   - `-D ENABLE_BLE` to enable NimBLE config
   - `-D LOW_POWER_MODE` to enable periodic deep sleep

Edit pins and timings in `include/config.h`.

### Serial Monitor
Baud: 115200. Expect periodic sensor prints and LoRa send logs.

### BLE
- Service UUID `1234`, characteristic `2345` (read/write JSON string)

### LoRa
- Uses RadioLib SX1276 helper. Update frequency band and pins if needed.

### License
MIT


