#include "config.h"
#ifdef ENABLE_BLE
#include <NimBLEDevice.h>
#endif
#include "ble.h"

#ifdef ENABLE_BLE
static NimBLEServer* g_server = nullptr;
static NimBLECharacteristic* g_cfgChar = nullptr;

static void onWriteCfg(NimBLECharacteristic* c) {
  std::string v = c->getValue();
  Serial.printf("BLE cfg update: %s\n", v.c_str());
}

void setupBle() {
  NimBLEDevice::init(BLE_DEVICE_NAME);
  g_server = NimBLEDevice::createServer();
  auto svc = g_server->createService("1234");
  g_cfgChar = svc->createCharacteristic("2345", NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::WRITE);
  g_cfgChar->setValue("{""lora_enabled"":true}");
  g_cfgChar->setCallbacks(new NimBLECharacteristicCallbacks{.onWrite = onWriteCfg});
  svc->start();
  g_server->getAdvertising()->start();
  Serial.println("BLE ready");
}
#else
void setupBle() { Serial.println("BLE disabled (ENABLE_BLE not defined)"); }
#endif


