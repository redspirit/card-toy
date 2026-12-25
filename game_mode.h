#pragma once

#include <stdint.h>

enum class GameMode : uint8_t {
    TRAINING,
    EXAM_NUMBERS,
    EXAM_THINGS
};

extern GameMode gameMode;
