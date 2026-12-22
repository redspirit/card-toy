#pragma once

#include <stddef.h>
#include <stdint.h>

#include "resources.h"

// Соответствие RFID-метки звуку в контексте игры 1 (обучение).
struct TagMapping {
    const uint8_t *uid;
    size_t uidSize;
    const char *soundFile;
};

static const TagMapping TAG_MAPPINGS[] = {
    {UID_TAG_1, sizeof(UID_TAG_1), TAG_1_SOUND},
    {UID_TAG_2, sizeof(UID_TAG_2), TAG_2_SOUND},
    {UID_TAG_3, sizeof(UID_TAG_3), TAG_3_SOUND}
};

static const size_t TAG_MAPPINGS_COUNT =
    sizeof(TAG_MAPPINGS) / sizeof(TAG_MAPPINGS[0]);

// Обработка режима 1 (обучение).
void updateGame1();
