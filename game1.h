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
    {UID_TAG_NUM_1, sizeof(UID_TAG_NUM_1), SOUND_NUM_1},
    {UID_TAG_NUM_2, sizeof(UID_TAG_NUM_2), SOUND_NUM_2},
    {UID_TAG_NUM_3, sizeof(UID_TAG_NUM_3), SOUND_NUM_3},
    {UID_TAG_NUM_4, sizeof(UID_TAG_NUM_4), SOUND_NUM_4},
    {UID_TAG_NUM_5, sizeof(UID_TAG_NUM_5), SOUND_NUM_5},
    {UID_TAG_NUM_6, sizeof(UID_TAG_NUM_6), SOUND_NUM_6},
    {UID_TAG_NUM_7, sizeof(UID_TAG_NUM_7), SOUND_NUM_7},
    {UID_TAG_NUM_8, sizeof(UID_TAG_NUM_8), SOUND_NUM_8},
    {UID_TAG_NUM_9, sizeof(UID_TAG_NUM_9), SOUND_NUM_9},
    {UID_TAG_NUM_10, sizeof(UID_TAG_NUM_10), SOUND_NUM_10}
};

static const size_t TAG_MAPPINGS_COUNT =
    sizeof(TAG_MAPPINGS) / sizeof(TAG_MAPPINGS[0]);

// Обработка режима 1 (обучение).
void updateGame1();
