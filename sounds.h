#pragma once

#include <stdint.h>
#include <cstddef>

// ============================================================
// UID → плейлист
// ============================================================

const uint8_t UID_TAG_1[] = {0x00, 0x25, 0x71, 0x56};  // 00 25 71 56
const uint8_t UID_TAG_2[] = {0xB6, 0x71, 0x7F, 0xDC};  // B6 71 7F DC
const uint8_t UID_TAG_3[] = {0x53, 0x14, 0x40, 0x9C, 0x24, 0x00, 0x01}; // 53 14 40 9C 24 00 01

// Для одной метки можно указать один или несколько файлов.
// Файлы будут воспроизводиться последовательно в порядке массива.
const char *const TAG_1_PLAYLIST[] = {
    "/sounds/o1.mp3"
    // Для последовательного воспроизведения добавь следующие файлы:
    // , "/sounds/o1_part2.mp3"
    // , "/sounds/o1_part3.mp3"
};

const char *const TAG_2_PLAYLIST[] = {
    "/sounds/o2.mp3"
};

const char *const TAG_3_PLAYLIST[] = {
    "/sounds/o3.mp3"
};

// Файл, который воспроизводится для неизвестной метки.
const char *const UNKNOWN_PLAYLIST[] = {
    "/sounds/unknown.mp3"
};

struct TagMapping {
    const uint8_t *uid;
    size_t uidSize;
    const char *const *playlist;
    size_t playlistSize;
};

extern const TagMapping TAG_MAPPINGS[];
extern const size_t TAG_MAPPINGS_COUNT;
