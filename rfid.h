#pragma once

#include <MFRC522.h>
#include "config.h"
#include "sounds.h"

extern MFRC522 rfid;

// Обработка RFID: если новая карта найдена — запускает плейлист.
void handleRFID();
