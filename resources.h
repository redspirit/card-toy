#pragma once

#include <stddef.h>
#include <stdint.h>

// ============================================================
// Ресурсы режима 1: UID RFID-меток и соответствующие файлы звуков
// ============================================================

const uint8_t UID_TAG_1[] = {0x00, 0x25, 0x71, 0x56};
const uint8_t UID_TAG_2[] = {0xB6, 0x71, 0x7F, 0xDC};
const uint8_t UID_TAG_3[] = {0x53, 0x14, 0x40, 0x9C, 0x24, 0x00, 0x01};

const char TAG_1_SOUND[] = "/sounds/o1.mp3";
const char TAG_2_SOUND[] = "/sounds/o2.mp3";
const char TAG_3_SOUND[] = "/sounds/o3.mp3";
const char UNKNOWN_SOUND[] = "/sounds/unknown.mp3";

