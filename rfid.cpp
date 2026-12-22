#include "rfid.h"

#include "config.h"

static MFRC522 rfid(SS_PIN, RST_PIN);
static bool tagJustRead = false;
static unsigned long lastTagReadTime = 0;

void initRFID() {
    rfid.PCD_Init();
    Serial.println("RC522 initialized");
}

bool readRFIDTag(MFRC522::Uid &uid) {
    if (tagJustRead) {
        if (millis() - lastTagReadTime < RFID_DEBOUNCE_MS) {
            return false;
        }
        tagJustRead = false;
    }

    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
        return false;
    }

    uid = rfid.uid;
    tagJustRead = true;
    lastTagReadTime = millis();
    return true;
}

void finishRFIDTag() {
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
}

void printRFIDUid(const MFRC522::Uid &uid) {
    for (byte i = 0; i < uid.size; i++) {
        if (i > 0) {
            Serial.print(' ');
        }
        Serial.printf("%02X", uid.uidByte[i]);
    }
}
