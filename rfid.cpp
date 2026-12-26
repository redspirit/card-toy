#include "rfid.h"

#include <NimBLEDevice.h>
#include <string.h>

#include "config.h"

static MFRC522 rfid(SS_PIN, RST_PIN);
static volatile bool rfidDebounced = false;
static unsigned long lastRFIDReadTime = 0;

static constexpr char TAG_SERVICE_UUID[] = "28e28c01-48c1-49d7-b39e-68b258ad4f22";
static constexpr char TAG_CHARACTERISTIC_UUID[] = "28e28c02-48c1-49d7-b39e-68b258ad4f22";
static constexpr uint8_t TAG_PACKET_VERSION = 0x01;
static constexpr size_t TAG_PACKET_HEADER_SIZE = 4;
static constexpr size_t BLE_UID_QUEUE_CAPACITY = 8;
static constexpr size_t MAX_BLE_UID_SIZE = TAG_UID_BUFFER_SIZE;

struct QueuedUid {
    uint8_t bytes[MAX_BLE_UID_SIZE];
    size_t size;
};

static QueuedUid bleUidQueue[BLE_UID_QUEUE_CAPACITY];
static volatile size_t bleQueueHead = 0;
static volatile size_t bleQueueCount = 0;
static portMUX_TYPE bleQueueMux = portMUX_INITIALIZER_UNLOCKED;

static NimBLEAdvertisedDevice *foundDevice = nullptr;
static NimBLEClient *bleClient = nullptr;
static NimBLERemoteCharacteristic *tagCharacteristic = nullptr;
static volatile bool bleConnectRequested = false;
static volatile bool bleConnected = false;
static unsigned long nextBLEScanTime = 0;
static unsigned long lastBLEStatusLogTime = 0;
static uint32_t bleAdvertisementsSeen = 0;

static void onTagPacket(
    NimBLERemoteCharacteristic *characteristic,
    uint8_t *data,
    size_t length,
    bool isNotify
) {
    (void)characteristic;
    (void)isNotify;

    Serial.printf("BLE indication received: %u bytes\n", static_cast<unsigned>(length));

    if (data == nullptr || length < TAG_PACKET_HEADER_SIZE ||
        data[0] != TAG_PACKET_VERSION) {
        Serial.println("BLE tag packet: invalid version or header");
        return;
    }

    // data[1..2] — номер события LE; пока не требуется для обработки UID.
    const size_t uidSize = data[3];
    if (uidSize == 0 || uidSize > MAX_BLE_UID_SIZE ||
        length != TAG_PACKET_HEADER_SIZE + uidSize) {
        Serial.println("BLE tag packet: invalid UID length");
        return;
    }

    const uint16_t eventNumber = static_cast<uint16_t>(data[1]) |
                                 (static_cast<uint16_t>(data[2]) << 8);
    Serial.printf("BLE tag event #%u, UID length=%u, UID=",
                  static_cast<unsigned>(eventNumber),
                  static_cast<unsigned>(uidSize));
    for (size_t i = 0; i < uidSize; i++) {
        Serial.printf("%02X%s", data[TAG_PACKET_HEADER_SIZE + i],
                      i + 1 == uidSize ? "" : " ");
    }
    Serial.println();

    bool queueFull = false;
    portENTER_CRITICAL(&bleQueueMux);
    if (bleQueueCount < BLE_UID_QUEUE_CAPACITY) {
        const size_t tail = (bleQueueHead + bleQueueCount) % BLE_UID_QUEUE_CAPACITY;
        memcpy(bleUidQueue[tail].bytes, data + TAG_PACKET_HEADER_SIZE, uidSize);
        bleUidQueue[tail].size = uidSize;
        bleQueueCount++;
    } else {
        queueFull = true;
    }
    portEXIT_CRITICAL(&bleQueueMux);
    if (queueFull) {
        Serial.println("BLE UID queue full; dropping tag");
    }
}

class TagClientCallbacks : public NimBLEClientCallbacks {
    void onConnect(NimBLEClient *client) override {
        (void)client;
        Serial.println("BLE connected to tag provider");
    }

    void onDisconnect(NimBLEClient *client, int reason) override {
        (void)client;
        Serial.printf("BLE disconnected (reason %d)\n", reason);
        bleConnected = false;
        tagCharacteristic = nullptr;
        nextBLEScanTime = 0;
    }
};

static TagClientCallbacks tagClientCallbacks;

class TagScanCallbacks : public NimBLEScanCallbacks {
    void onResult(const NimBLEAdvertisedDevice *device) override {
        const bool advertisesTagService =
            device->isAdvertisingService(NimBLEUUID(TAG_SERVICE_UUID));
        Serial.printf("BLE advertisement #%lu: name='%s', address=%s, RSSI=%d, services=%u, target-service=%s\n",
                      static_cast<unsigned long>(++bleAdvertisementsSeen),
                      device->haveName() ? device->getName().c_str() : "<no name>",
                      device->getAddress().toString().c_str(),
                      device->getRSSI(),
                      static_cast<unsigned>(device->getServiceUUIDCount()),
                      advertisesTagService ? "yes" : "no");
        for (uint8_t i = 0; i < device->getServiceUUIDCount(); i++) {
            Serial.printf("  advertised service[%u]=%s\n",
                          static_cast<unsigned>(i),
                          device->getServiceUUID(i).toString().c_str());
        }

        if (!advertisesTagService) {
            return;
        }

        Serial.printf("Found Flipper tag service at %s\n",
                      device->getAddress().toString().c_str());
        NimBLEDevice::getScan()->stop();
        delete foundDevice;
        foundDevice = new NimBLEAdvertisedDevice(*device);
        bleConnectRequested = true;
    }

    void onScanEnd(const NimBLEScanResults &results, int reason) override {
        Serial.printf("BLE scan ended: reason=%d, unique devices=%d, total advertisements=%lu\n",
                      reason, results.getCount(),
                      static_cast<unsigned long>(bleAdvertisementsSeen));
        if (!bleConnected && !bleConnectRequested) {
            nextBLEScanTime = millis() + 500;
        }
    }
};

static TagScanCallbacks tagScanCallbacks;

void initRFID() {
    rfid.PCD_Init();
    Serial.println("RC522 initialized");
}

static bool readRFIDTag(TagUID &uid) {
    if (rfidDebounced) {
        if (millis() - lastRFIDReadTime < RFID_DEBOUNCE_MS) {
            return false;
        }
        rfidDebounced = false;
    }

    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
        return false;
    }

    uid.size = rfid.uid.size;
    memcpy(uid.uidByte, rfid.uid.uidByte, uid.size);
    rfidDebounced = true;
    lastRFIDReadTime = millis();
    return true;
}

bool readTagUID(TagUID &uid) {
    portENTER_CRITICAL(&bleQueueMux);
    if (bleQueueCount > 0) {
        const QueuedUid &queuedUid = bleUidQueue[bleQueueHead];
        uid.size = queuedUid.size;
        memcpy(uid.uidByte, queuedUid.bytes, uid.size);
        bleQueueHead = (bleQueueHead + 1) % BLE_UID_QUEUE_CAPACITY;
        bleQueueCount--;
        portEXIT_CRITICAL(&bleQueueMux);
        return true;
    }
    portEXIT_CRITICAL(&bleQueueMux);

    if (!readRFIDTag(uid)) {
        return false;
    }

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    return true;
}

static bool connectToTagProvider() {
    if (foundDevice == nullptr) {
        return false;
    }

    if (bleClient == nullptr) {
        bleClient = NimBLEDevice::createClient();
        bleClient->setClientCallbacks(&tagClientCallbacks, false);
        bleClient->setConnectTimeout(5000);
    }

    Serial.printf("BLE: connecting to %s\n",
                  foundDevice->getAddress().toString().c_str());
    if (!bleClient->connect(foundDevice)) {
        Serial.printf("BLE connection failed, NimBLE error=%d\n", bleClient->getLastError());
        return false;
    }
    Serial.println("BLE: link connected, discovering GATT service");

    NimBLERemoteService *service = bleClient->getService(TAG_SERVICE_UUID);
    if (service == nullptr) {
        Serial.printf("BLE service %s not found; discovered services:\n", TAG_SERVICE_UUID);
        for (NimBLERemoteService *discoveredService : *bleClient) {
            Serial.printf("  %s\n", discoveredService->getUUID().toString().c_str());
        }
        bleClient->disconnect();
        return false;
    }
    Serial.printf("BLE: found service %s\n", TAG_SERVICE_UUID);

    tagCharacteristic = service->getCharacteristic(TAG_CHARACTERISTIC_UUID);
    if (tagCharacteristic == nullptr) {
        Serial.printf("BLE characteristic %s not found\n", TAG_CHARACTERISTIC_UUID);
        bleClient->disconnect();
        tagCharacteristic = nullptr;
        return false;
    }

    Serial.printf("BLE: characteristic %s, indicate=%s, notify=%s\n",
                  TAG_CHARACTERISTIC_UUID,
                  tagCharacteristic->canIndicate() ? "yes" : "no",
                  tagCharacteristic->canNotify() ? "yes" : "no");
    if (!tagCharacteristic->canIndicate()) {
        Serial.println("BLE characteristic does not support indications");
        bleClient->disconnect();
        tagCharacteristic = nullptr;
        return false;
    }

    Serial.println("BLE: subscribing to indications");
    if (!tagCharacteristic->subscribe(false, onTagPacket)) {
        Serial.println("BLE indication subscription failed");
        bleClient->disconnect();
        tagCharacteristic = nullptr;
        return false;
    }

    bleConnected = true;
    Serial.println("Subscribed to Flipper tag indications");
    return true;
}

void initTagBluetooth() {
    NimBLEDevice::init("ESP32-S3 Card Toy");
    NimBLEScan *scan = NimBLEDevice::getScan();
    scan->setScanCallbacks(&tagScanCallbacks, false);
    scan->setActiveScan(true);
    scan->setInterval(100);
    scan->setWindow(100);
    nextBLEScanTime = 0;
    lastBLEStatusLogTime = millis();
    bleAdvertisementsSeen = 0;
    Serial.printf("NimBLE-Arduino version: %s\n", NimBLEDevice::getVersion());
    Serial.printf("BLE tag client initialized; service=%s, characteristic=%s\n",
                  TAG_SERVICE_UUID, TAG_CHARACTERISTIC_UUID);
}

void updateTagBluetooth() {
    if (bleConnectRequested) {
        bleConnectRequested = false;
        if (connectToTagProvider()) {
            delete foundDevice;
            foundDevice = nullptr;
        } else {
            if (foundDevice != nullptr) {
                delete foundDevice;
                foundDevice = nullptr;
            }
            nextBLEScanTime = millis() + 1000;
        }
    }

    if (!bleConnected && !bleConnectRequested &&
        !NimBLEDevice::getScan()->isScanning() &&
        static_cast<long>(millis() - nextBLEScanTime) >= 0) {
        Serial.println("Scanning for Flipper tag service...");
        // Finite scans also work with NimBLE builds using extended advertising;
        // scan end is handled above and another scan starts after a short pause.
        const bool scanStarted = NimBLEDevice::getScan()->start(5000, false, true);
        Serial.printf("BLE scan start: %s\n", scanStarted ? "OK" : "FAILED");
        nextBLEScanTime = millis() + 5500;
    }

    if (millis() - lastBLEStatusLogTime >= 10000) {
        lastBLEStatusLogTime = millis();
        Serial.printf("BLE status: scanning=%s, connected=%s, connect-pending=%s, queued-UIDs=%u\n",
                      NimBLEDevice::getScan()->isScanning() ? "yes" : "no",
                      bleConnected ? "yes" : "no",
                      bleConnectRequested ? "yes" : "no",
                      static_cast<unsigned>(bleQueueCount));
    }
}

void printTagUID(const TagUID &uid) {
    for (uint8_t i = 0; i < uid.size; i++) {
        if (i > 0) {
            Serial.print(' ');
        }
        Serial.printf("%02X", uid.uidByte[i]);
    }
}
