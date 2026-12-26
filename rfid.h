#pragma once

#include <MFRC522.h>
#include <stddef.h>
#include <stdint.h>

constexpr size_t TAG_UID_BUFFER_SIZE = 10;

struct TagUID {
    uint8_t uidByte[TAG_UID_BUFFER_SIZE];
    uint8_t size;
};

// Инициализация общего RFID-ридера (SPI.begin() вызывается отдельно).
void initRFID();

// Неблокирующее чтение новой метки из RFID или BLE.
bool readTagUID(TagUID &uid);

// Запуск BLE-клиента, который ищет Flipper-сервис и подписывается на indications.
void initTagBluetooth();

// Обслуживание повторного поиска/подключения BLE; вызывать регулярно из loop().
void updateTagBluetooth();

// Печать UID в шестнадцатеричном формате.
void printTagUID(const TagUID &uid);
