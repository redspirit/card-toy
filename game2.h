#pragma once

#include <stddef.h>
#include <stdint.h>

// Максимальное количество файлов и правильных UID в одном вопросе.
constexpr size_t GAME2_MAX_QUESTION_SOUNDS = 4;
constexpr size_t GAME2_MAX_CORRECT_ANSWERS = 4;

struct Game2Question {
    // Списки завершаются nullptr, поэтому их можно задавать прямо в таблице.
    const char *soundFiles[GAME2_MAX_QUESTION_SOUNDS];
    const uint8_t *correctAnswers[GAME2_MAX_CORRECT_ANSWERS];
};

// Сбрасывает состояние экзаменационного режима по числам.
void startGame2();

// Выполняет один шаг игрового цикла экзаменации по числам.
void updateGame2();
