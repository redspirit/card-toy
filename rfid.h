#pragma once

#include <MFRC522.h>

// Инициализация общего RFID-ридера (SPI.begin() вызывается отдельно).
void initRFID();

// Неблокирующее чтение UID. Возвращает true для новой карты после debounce.
bool readRFIDTag(MFRC522::Uid &uid);

// Завершает обмен с текущей картой после обработки UID.
void finishRFIDTag();

// Печать UID в шестнадцатеричном формате.
void printRFIDUid(const MFRC522::Uid &uid);
