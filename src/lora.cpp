#include "lora.h"
#ifdef HAS_LORA
#include <RadioLib.h>

// SPI instance and LoRa driver
SPIClass loraSPI(VSPI);
SX1276 radio = SX1276(new Module(LORA_PIN_NSS, LORA_PIN_DIO0, LORA_PIN_RESET, RADIOLIB_NC),
                      868.0, 125.0, 7, 5, 17);

void setupLora() {
  loraSPI.begin(LORA_PIN_SCLK, LORA_PIN_MISO, LORA_PIN_MOSI, LORA_PIN_NSS);
  int state = radio.begin();
  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("LoRa init OK");
  } else {
    Serial.printf("LoRa init failed: %d\n", state);
  }
}

static size_t encodeReading(const SensorReading& r, uint8_t* buf, size_t maxLen) {
  if (maxLen < 12) return 0;
  // Simple packed payload: seq(4) ts(4) temp*100(2) soil(2) light(2)
  // Note: keep under usual LoRa payload limits
  uint16_t tempHund = (uint16_t)((r.temperatureC) * 100.0f);
  size_t idx = 0;
  auto put32 = [&](uint32_t v){ buf[idx++] = v>>24; buf[idx++] = v>>16; buf[idx++] = v>>8; buf[idx++] = v; };
  auto put16 = [&](uint16_t v){ buf[idx++] = v>>8; buf[idx++] = v; };
  put32(r.sequence);
  put32(r.timestampMs);
  put16(tempHund);
  put16(r.soilRaw);
  put16(r.lightRaw);
  return idx;
}

bool loraSend(const SensorReading& reading) {
  uint8_t payload[16];
  size_t len = encodeReading(reading, payload, sizeof(payload));
  if (!len) return false;
  int state = radio.transmit(payload, len);
  return state == RADIOLIB_ERR_NONE;
}

#else

void setupLora() { Serial.println("LoRa disabled (HAS_LORA not defined)"); }
bool loraSend(const SensorReading& reading) {
  // Mock send: print JSON-like line
  Serial.printf("[LoRaMock] seq=%lu ts=%lu temp=%.2f soil=%u light=%u\n",
                (unsigned long)reading.sequence,
                (unsigned long)reading.timestampMs,
                reading.temperatureC, reading.soilRaw, reading.lightRaw);
  return true;
}

#endif


