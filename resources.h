#pragma once

#include <stddef.h>
#include <stdint.h>

// ============================================================
// UID RFID-меток
// ============================================================

constexpr size_t RFID_UID_SIZE = 7;

const uint8_t UID_TAG_NUM_1[]  = {0x53, 0x0B, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_2[]  = {0x53, 0x0C, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_3[]  = {0x53, 0xFA, 0x3F, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_4[]  = {0x53, 0x13, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_5[]  = {0x53, 0x12, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_6[]  = {0x53, 0x04, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_7[]  = {0x53, 0x09, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_8[]  = {0x53, 0x0A, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_9[]  = {0x53, 0x11, 0x40, 0x9C, 0x24, 0x00, 0x01};
const uint8_t UID_TAG_NUM_10[] = {0x53, 0xF1, 0x3F, 0x9C, 0x24, 0x00, 0x01};

// Звуковые файлы
const char SOUND_NUM_0[] = "/voice/num_0.mp3";
const char SOUND_NUM_1[] = "/voice/num_1.mp3";
const char SOUND_NUM_2[] = "/voice/num_2.mp3";
const char SOUND_NUM_3[] = "/voice/num_3.mp3";
const char SOUND_NUM_4[] = "/voice/num_4.mp3";
const char SOUND_NUM_5[] = "/voice/num_5.mp3";
const char SOUND_NUM_6[] = "/voice/num_6.mp3";
const char SOUND_NUM_7[] = "/voice/num_7.mp3";
const char SOUND_NUM_8[] = "/voice/num_8.mp3";
const char SOUND_NUM_9[] = "/voice/num_9.mp3";
const char SOUND_NUM_10[] = "/voice/num_10.mp3";

const char SOUND_STARTUP[] = "/sounds/start.mp3";
const char SOUND_SHOW_ME[] = "/voice/show.mp3";
const char SOUND_START_MODE_1[] = "/voice/start_mode_1.mp3";
const char SOUND_START_MODE_2[] = "/voice/start_mode_2.mp3";
const char SOUND_RIGHT_ANSWER[] = "/voice/right_answer.mp3";
const char SOUND_WRONG_ANSWER[] = "/voice/wrong_answer.mp3";
const char UNKNOWN_SOUND[] = "/sounds/unknown.mp3";

