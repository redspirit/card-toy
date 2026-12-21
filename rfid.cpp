#include "rfid.h"
#include "audio.h"

// ============================================================
// MFRC522 instance (определяется здесь, заголовочный файл — extern)
// ============================================================

MFRC522 rfid(SS_PIN, RST_PIN);

// ============================================================
// RFID debounce
// ============================================================

static bool tagJustRead = false;
static unsigned long lastTagReadTime = 0;

// ============================================================
// Helpers
// ============================================================

void printHex(const uint8_t *buffer, size_t bufferSize) {
    char buf[3 * bufferSize + 1];
    size_t idx = 0;
    for (size_t i = 0; i < bufferSize; i++) {
        idx += sprintf(buf + idx, "%02X", buffer[i]);
        if (i + 1 < bufferSize) {
            buf[idx++] = ' ';
        }
    }
    buf[idx] = '\0';
    Serial.print(buf);
}

const TagMapping *findTagMapping(const MFRC522::Uid &cardUid) {
    for (size_t i = 0; i < TAG_MAPPINGS_COUNT; i++) {
        const TagMapping &mapping = TAG_MAPPINGS[i];

        if (cardUid.size == mapping.uidSize &&
            memcmp(cardUid.uidByte, mapping.uid, mapping.uidSize) == 0) {
            return &mapping;
        }
    }

    return nullptr;
}

// ============================================================
// Обработка RFID
// ============================================================

void handleRFID() {
    // Debounce: если карта только что прочитана — пропускаем.
    if (tagJustRead) {
        if ((millis() - lastTagReadTime) < RFID_DEBOUNCE_MS) {
            return;
        }
        tagJustRead = false;
    }

    if (!rfid.PICC_IsNewCardPresent()) {
        return;
    }

    if (!rfid.PICC_ReadCardSerial()) {
        return;
    }

    Serial.println();
    Serial.println("========== RFID CARD ==========");

    Serial.print("UID: ");
    printHex(rfid.uid.uidByte, rfid.uid.size);
    Serial.println();

    Serial.printf("UID size: %u bytes\n", rfid.uid.size);

    // Ищем UID в таблице сопоставлений.
    const TagMapping *mapping = findTagMapping(rfid.uid);

    // Завершаем обмен с картой до запуска аудио.
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();

    Serial.println("===============================");

    if (mapping != nullptr) {
        Serial.println("Known tag detected");

        size_t mappingIndex = mapping - TAG_MAPPINGS;
        Serial.printf("Mapping index: %u\n",
                      static_cast<unsigned>(mappingIndex));

        startPlaylist(
            mapping->playlist,
            mapping->playlistSize,
            "known tag"
        );
    } else {
        Serial.println("Unknown tag detected");

        startPlaylist(
            UNKNOWN_PLAYLIST,
            sizeof(UNKNOWN_PLAYLIST) / sizeof(UNKNOWN_PLAYLIST[0]),
            "unknown tag"
        );
    }

    // Ставим debounce-флаг, чтобы не прочитать ту же карту повторно.
    tagJustRead = true;
    lastTagReadTime = millis();
}
