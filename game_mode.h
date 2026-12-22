#pragma once

#include <stdint.h>

enum class GameMode : uint8_t {
    TRAINING,
    EXAM
};

extern GameMode gameMode;
