#pragma once

#include <stdint.h>
#include <cstddef>

// ============================================================
// UID → файл звука
// ============================================================

const uint8_t UID_TAG_1[] = {0x00, 0x25, 0x71, 0x56};  // 00 25 71 56
const uint8_t UID_TAG_2[] = {0xB6, 0x71, 0x7F, 0xDC};  // B6 71 7F DC
const uint8_t UID_TAG_3[] = {0x53, 0x14, 0x40, 0x9C, 0x24, 0x00, 0x01}; // 53 14 40 9C 24 00 01

const char *const TAG_1_SOUND = "/sounds/o1.mp3";
const char *const TAG_2_SOUND = "/sounds/o2.mp3";
const char *const TAG_3_SOUND = "/sounds/o3.mp3";

// Файл, который воспроизводится для неизвестной метки.
const char *const UNKNOWN_SOUND = "/sounds/unknown.mp3";

struct TagMapping {
    const uint8_t *uid;
    size_t uidSize;
    const char *soundFile;
};

extern const TagMapping TAG_MAPPINGS[];
extern const size_t TAG_MAPPINGS_COUNT;
