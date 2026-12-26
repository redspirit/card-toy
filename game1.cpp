#include "game1.h"

#include <string.h>

#include "audio.h"
#include "config.h"
#include "leds.h"
#include "rfid.h"

static const TagMapping *findTagMapping(const uint8_t *uid, size_t uidSize) {
    if (uidSize != RFID_UID_SIZE) {
        return nullptr;
    }

    for (size_t i = 0; i < TAG_MAPPINGS_COUNT; i++) {
        const TagMapping &mapping = TAG_MAPPINGS[i];
        if (memcmp(uid, mapping.uid, RFID_UID_SIZE) == 0) {
            return &mapping;
        }
    }

    return nullptr;
}

void updateGame1() {
    // Не опрашиваем метку, пока воспроизводится звук.
    if (isSoundPlaying) {
        return;
    }

    TagUID uid;
    if (!readTagUID(uid)) {
        return;
    }

    flashOrangeLed();

    Serial.println();
    Serial.println("========== RFID CARD ==========");
    Serial.print("UID: ");
    printTagUID(uid);
    Serial.println();
    Serial.printf("UID size: %u bytes\n", uid.size);

    const TagMapping *mapping = findTagMapping(uid.uidByte, uid.size);

    if (mapping != nullptr) {
        Serial.println("Known tag detected");
        addPlayingFile(mapping->soundFile);
    } else {
        Serial.println("Unknown tag detected");
        addPlayingFile(UNKNOWN_SOUND);
    }

    Serial.println("===============================");
}
